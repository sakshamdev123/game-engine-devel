#!/usr/bin/env bash
# Reproducible, non-privileged MEngine M1 graphics verification for Arch Linux.
# This script only inspects the host and writes build/log outputs under artifacts/m1/archlinux.
set -uo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
ROOT="$(cd -- "${SCRIPT_DIR}/.." && pwd -P)"
ARTIFACT_ROOT="${ROOT}/artifacts/m1/archlinux"
RUN_ID="$(date -u +%Y%m%dT%H%M%SZ)-$$"
RUN_DIR="${ARTIFACT_ROOT}/${RUN_ID}"
mkdir -p "${RUN_DIR}/logs" "${RUN_DIR}/build" "${RUN_DIR}/stage" "${RUN_DIR}/consumers"

RECORDS="${RUN_DIR}/operations.tsv"
HUMAN_REPORT="${RUN_DIR}/VERIFICATION_REPORT.md"
MACHINE_REPORT="${RUN_DIR}/verification-report.json"
: > "${RECORDS}"
printf 'operation\tclassification\tstatus\treason\tevidence\n' >> "${RECORDS}"

record() {
    local operation="$1" classification="$2" status="$3" reason="$4" evidence="$5"
    reason=${reason//$'\n'/ }
    printf '%s\t%s\t%s\t%s\t%s\n' "$operation" "$classification" "$status" "$reason" "$evidence" >> "${RECORDS}"
    printf '[%s] %s — %s%s\n' "$status" "$operation" "$classification" "${reason:+: ${reason}}"
}

run_logged() {
    local operation="$1" classification="$2"; shift 2
    local log="${RUN_DIR}/logs/${operation}.log"
    (
        printf 'COMMAND:'
        printf ' %q' "$@"
        printf '\nSTARTED_UTC: %s\n\n' "$(date -u +%FT%TZ)"
        "$@"
        rc=$?
        printf '\nEXIT_CODE: %s\nFINISHED_UTC: %s\n' "$rc" "$(date -u +%FT%TZ)"
        exit "$rc"
    ) >"${log}" 2>&1
    local rc=$?
    cat "${log}"
    if (( rc == 0 )) && grep -Eqi '(\*\*\*Skipped|\(Skipped\))' "$log"; then
        record "$operation" "$classification" "SKIPPED" "CTest marked the runtime test skipped because a compositor-dependent capability was not exercised; per-operation markers are retained" "${log#${ROOT}/}"
    elif (( rc == 0 )); then
        record "$operation" "$classification" "PASS" "command exited 0" "${log#${ROOT}/}"
    elif (( rc == 124 || rc == 137 )); then
        record "$operation" "$classification" "FAIL" "outer timeout expired or process required forced termination (exit ${rc}); partial output retained" "${log#${ROOT}/}"
    elif grep -Eqi '(\*\*\*Timeout|Test timeout)' "$log"; then
        record "$operation" "$classification" "FAIL" "CTest per-test TIMEOUT fired (command exit ${rc}); partial output retained" "${log#${ROOT}/}"
    else
        record "$operation" "$classification" "FAIL" "command exited ${rc}" "${log#${ROOT}/}"
    fi
    return "$rc"
}

run_shell_logged() {
    local operation="$1" classification="$2" command_text="$3"
    local log="${RUN_DIR}/logs/${operation}.log"
    printf 'COMMAND: %s\nSTARTED_UTC: %s\n\n' "$command_text" "$(date -u +%FT%TZ)" >"${log}"
    bash -lc "$command_text" >>"${log}" 2>&1
    local rc=$?
    printf '\nEXIT_CODE: %s\nFINISHED_UTC: %s\n' "$rc" "$(date -u +%FT%TZ)" >>"${log}"
    cat "${log}"
    if (( rc == 0 )); then record "$operation" "$classification" "PASS" "command exited 0" "${log#${ROOT}/}";
    else record "$operation" "$classification" "FAIL" "command exited ${rc}" "${log#${ROOT}/}"; fi
    return "$rc"
}

skip() { record "$1" "$2" "SKIPPED" "$3" ""; }

{
    echo "MEngine M1 Arch Linux verification"
    echo "Run ID: ${RUN_ID}"
    echo "UTC: $(date -u +%FT%TZ)"
    echo "Root: ${ROOT}"
    echo "Kernel: $(uname -a 2>&1)"
    echo "OS:"
    cat /etc/os-release 2>/dev/null || true
    echo "Architecture: $(uname -m 2>&1)"
    echo "User: $(id 2>&1)"
    echo "Session: ${XDG_SESSION_TYPE:-unset}"
    echo "WAYLAND_DISPLAY: ${WAYLAND_DISPLAY:-unset}"
    echo "DISPLAY: ${DISPLAY:-unset}"
    echo "VK_ICD_FILENAMES: ${VK_ICD_FILENAMES:-unset}"
    echo "VK_LAYER_PATH: ${VK_LAYER_PATH:-unset}"
    echo "MENGINE_GRAPHICS_TEST_OUTER_TIMEOUT_SECONDS: ${MENGINE_GRAPHICS_TEST_OUTER_TIMEOUT_SECONDS:-180}"
} > "${RUN_DIR}/environment.txt"

GRAPHICS_OUTER_TIMEOUT="${MENGINE_GRAPHICS_TEST_OUTER_TIMEOUT_SECONDS:-180}"
if [[ ! "$GRAPHICS_OUTER_TIMEOUT" =~ ^[0-9]+$ ]] || (( GRAPHICS_OUTER_TIMEOUT <= 150 )); then
    echo "Invalid MENGINE_GRAPHICS_TEST_OUTER_TIMEOUT_SECONDS; using 180s (must exceed the 150s CTest timeout)." >&2
    GRAPHICS_OUTER_TIMEOUT=180
fi
record "host environment captured" "Dependency checked" "PASS" "environment facts recorded, not inferred from user-supplied package list" "${RUN_DIR#${ROOT}/}/environment.txt"

OS_ID="$(. /etc/os-release 2>/dev/null; printf '%s' "${ID:-unknown}")"
ARCH="$(uname -m 2>/dev/null || true)"
if [[ "$OS_ID" != "arch" ]]; then
    record "Arch Linux host check" "Dependency checked" "BLOCKED" "actual execution host reports ID=${OS_ID}; this script must be run on the user's Arch Linux system for the requested graphics matrix" "${RUN_DIR#${ROOT}/}/environment.txt"
    skip "all Arch graphics builds and runtime tests" "Pending" "not executed because the host is not Arch Linux"
    cat > "${HUMAN_REPORT}" <<REPORT
# MEngine M1 Arch Linux Verification

- **Invocation status:** BLOCKED on this host; no Arch Linux test was attempted.
- **Recorded M1 baseline:** ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE (see `docs/adr/ADR-026-m1-acceptance-reconciliation.md`). This Debian host guard does not change or repeat the accepted Arch result.
- **Detected OS:** \`${OS_ID}\`
- **Detected architecture:** \`${ARCH}\`
- **Reason:** This script is deliberately restricted to Arch Linux and does not alter system packages or configuration.
- **Next step:** Run \`./scripts/archlinux_m1_verify.sh\` on the target Arch Linux machine.
- **No sudo, package installation, driver changes, or system configuration changes were performed.**

See \`operations.tsv\` and \`environment.txt\` for the recorded result.
REPORT
    python3 - "${RECORDS}" "${MACHINE_REPORT}" <<'PY'
import csv, json, pathlib, sys
source, destination = map(pathlib.Path, sys.argv[1:])
with source.open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
summary = {status: sum(row['status'] == status for row in rows) for status in ('PASS','FAIL','BLOCKED','PENDING','SKIPPED','CAPABILITY_LIMITED','TIMEOUT')}
destination.write_text(json.dumps({'milestone':'M1','recorded_baseline_decision':'ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE (see docs/adr/ADR-026-m1-acceptance-reconciliation.md)','this_invocation':'BLOCKED_NON_ARCH_HOST; no Arch checks executed','summary':summary,'operations':rows}, indent=2)+'\n', encoding='utf-8')
PY
    echo "Evidence: ${RUN_DIR}"
    exit 2
fi
if [[ "$ARCH" != "x86_64" ]]; then
    record "host architecture check" "Dependency checked" "BLOCKED" "x86_64 required; detected ${ARCH}" "${RUN_DIR#${ROOT}/}/environment.txt"
    exit 2
fi
record "Arch Linux x86_64 host check" "Dependency checked" "PASS" "Arch Linux x86_64 detected" "${RUN_DIR#${ROOT}/}/environment.txt"

# Capture tool identities and package database without invoking a package manager mutation.
for tool in gcc g++ clang clang++ llvm-config ld.lld cmake ninja python vulkaninfo vkcube glslangValidator glslc spirv-val; do
    if command -v "$tool" >/dev/null 2>&1; then
        path="$(command -v "$tool")"
        if [[ "$tool" != "vkcube" && "$tool" != "vulkaninfo" ]]; then
            run_logged "tool-${tool//+/p}-version" "Dependency checked" "$tool" --version || true
        fi
        printf '%s\t%s\n' "$tool" "$path" >> "${RUN_DIR}/tool-paths.tsv"
    else
        skip "tool ${tool}" "Dependency checked" "not found in PATH"
    fi
done
run_logged "gcc-full-version" "Dependency checked" gcc -dumpfullversion -dumpversion || true
run_logged "clang-full-version" "Dependency checked" clang --version || true
run_logged "cmake-version" "Dependency checked" cmake --version || true
run_logged "ninja-version" "Dependency checked" ninja --version || true
# Core toolchain and graphics development packages. Driver vendors are deliberately
# not fixed: the common renderer must work with any Vulkan 1.1-capable ICD.
for package in gcc clang llvm lld cmake ninja python sdl3 vulkan-headers vulkan-icd-loader vulkan-tools vulkan-validation-layers; do
    if pacman -Q "$package" >"${RUN_DIR}/logs/package-${package}.log" 2>&1; then
        record "package ${package}" "Dependency checked" "PASS" "installed package database entry found" "${RUN_DIR#${ROOT}/}/logs/package-${package}.log"
    else
        record "package ${package}" "Dependency checked" "FAIL" "required package database entry not found; no package operation attempted" "${RUN_DIR#${ROOT}/}/logs/package-${package}.log"
    fi
done
# glslc and glslangValidator are alternatives; CMake needs at least one.
if command -v glslc >/dev/null 2>&1 || command -v glslangValidator >/dev/null 2>&1; then
    selected_shader_tool="$(command -v glslc 2>/dev/null || command -v glslangValidator)"
    record "shader compiler alternative" "Dependency checked" "PASS" "available shader compiler: ${selected_shader_tool}" "${RUN_DIR#${ROOT}/}/tool-paths.tsv"
else
    record "shader compiler alternative" "Dependency checked" "FAIL" "neither glslc nor glslangValidator is available; graphics configure cannot compile GLSL" "${RUN_DIR#${ROOT}/}/tool-paths.tsv"
fi
# Optional validation/diagnostic tools do not gate the portable renderer build.
for package in spirv-tools mesa vulkan-intel; do
    if pacman -Q "$package" >"${RUN_DIR}/logs/package-${package}.log" 2>&1; then
        record "optional package ${package}" "Dependency checked" "PASS" "optional package is installed" "${RUN_DIR#${ROOT}/}/logs/package-${package}.log"
    else
        skip "optional package ${package}" "Dependency checked" "not installed; no dependency on this vendor or optional package is imposed by the common renderer"
    fi
done
if command -v spirv-val >/dev/null 2>&1; then
    record "optional SPIR-V validator" "Dependency checked" "PASS" "spirv-val is available for Vulkan 1.1 shader validation" "${RUN_DIR#${ROOT}/}/tool-paths.tsv"
else
    skip "optional SPIR-V validator" "Dependency checked" "spirv-val is unavailable; CMake will report validation skipped"
fi
# base-devel is an Arch package group, not a normal local package entry.
if pacman -Q base-devel >"${RUN_DIR}/logs/package-base-devel.log" 2>&1 ||
   pacman -Qg base-devel >>"${RUN_DIR}/logs/package-base-devel.log" 2>&1; then
    record "package group/package base-devel" "Dependency checked" "PASS" "base-devel package/group query succeeded" "${RUN_DIR#${ROOT}/}/logs/package-base-devel.log"
else
    record "package group/package base-devel" "Dependency checked" "FAIL" "base-devel package/group is not installed or cannot be queried" "${RUN_DIR#${ROOT}/}/logs/package-base-devel.log"
fi

# SDK package discovery probe for the exact CMake package names used by the engine.
mkdir -p "${RUN_DIR}/package-probe"
cat > "${RUN_DIR}/package-probe/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.25)
project(MEngineArchPackageProbe LANGUAGES C CXX)
find_package(SDL3 3.2 CONFIG REQUIRED)
find_package(Vulkan 1.1 REQUIRED)
message(STATUS "SDL3 package version: ${SDL3_VERSION}")
message(STATUS "Vulkan version: ${Vulkan_VERSION}")
message(STATUS "SDL3 imported target: SDL3::SDL3")
message(STATUS "Vulkan imported target: Vulkan::Vulkan")
CMAKE
CC="$(command -v gcc 2>/dev/null || true)"
CXX="$(command -v g++ 2>/dev/null || true)"
run_logged "cmake-sdl3-vulkan-package-probe" "Dependency checked" cmake -S "${RUN_DIR}/package-probe" -B "${RUN_DIR}/package-probe-build" -G Ninja -DCMAKE_C_COMPILER="${CC}" -DCMAKE_CXX_COMPILER="${CXX}" || true

# Runtime, loader, ICD, layer and display diagnostics. Never infer runtime success from package names.
if command -v vulkaninfo >/dev/null 2>&1; then
    if run_logged "vulkaninfo-summary" "Runtime-verified" vulkaninfo --summary; then
        if grep -q 'VK_LAYER_KHRONOS_validation' "${RUN_DIR}/logs/vulkaninfo-summary.log"; then
            record "Khronos validation layer discovered by Vulkan loader" "Runtime-verified" "PASS" "layer appears in successful vulkaninfo summary" "${RUN_DIR#${ROOT}/}/logs/vulkaninfo-summary.log"
        else
            record "Khronos validation layer discovery" "Runtime-verified" "FAIL" "vulkaninfo succeeded but did not list VK_LAYER_KHRONOS_validation" "${RUN_DIR#${ROOT}/}/logs/vulkaninfo-summary.log"
        fi
        if grep -Eq 'deviceName|GPU[0-9]+:' "${RUN_DIR}/logs/vulkaninfo-summary.log"; then
            record "Vulkan physical-device summary" "Runtime-verified" "PASS" "vulkaninfo returned device information; inspect log for exact device names" "${RUN_DIR#${ROOT}/}/logs/vulkaninfo-summary.log"
        else
            record "Vulkan physical-device summary" "Runtime-verified" "FAIL" "no recognizable device names found in vulkaninfo output" "${RUN_DIR#${ROOT}/}/logs/vulkaninfo-summary.log"
        fi
    else
        record "Vulkan loader and physical-device enumeration" "Runtime-verified" "FAIL" "vulkaninfo --summary exited non-zero; no runtime discovery claim made" "${RUN_DIR#${ROOT}/}/logs/vulkaninfo-summary.log"
        record "Khronos validation layer discovery" "Runtime-verified" "PENDING" "vulkaninfo failed before layer discovery could be established" "${RUN_DIR#${ROOT}/}/logs/vulkaninfo-summary.log"
    fi
else
    skip "vulkaninfo summary" "Runtime-verified" "vulkaninfo is not installed or not in PATH"
fi
if command -v vkcube >/dev/null 2>&1; then
    record "vkcube diagnostic availability" "Dependency checked" "PASS" "vkcube is present; run interactively using the README instructions, not from this non-interactive verifier" "${RUN_DIR#${ROOT}/}/environment.txt"
else
    skip "vkcube diagnostic availability" "Dependency checked" "vkcube is not installed or not in PATH"
fi
if command -v ldconfig >/dev/null 2>&1; then run_logged "vulkan-loader-library-cache" "Dependency checked" bash -c 'ldconfig -p | grep -E "libvulkan\.so"' || true; else skip "ldconfig Vulkan loader cache" "Dependency checked" "ldconfig unavailable"; fi
find /etc/vulkan /usr/local/share/vulkan /usr/share/vulkan "${XDG_DATA_HOME:-$HOME/.local/share}/vulkan" -type f -path '*/icd.d/*.json' -print 2>/dev/null | sort -u > "${RUN_DIR}/icd-manifest-paths.txt"
find /etc/vulkan /usr/local/share/vulkan /usr/share/vulkan "${XDG_DATA_HOME:-$HOME/.local/share}/vulkan" -type f \( -path '*/explicit_layer.d/*.json' -o -path '*/implicit_layer.d/*.json' \) -print 2>/dev/null | sort -u > "${RUN_DIR}/layer-manifest-paths.txt"
python3 - "${RUN_DIR}/icd-manifest-paths.txt" "${RUN_DIR}/layer-manifest-paths.txt" "${RUN_DIR}/icd-library-audit.json" "${RUN_DIR}/layer-library-audit.json" <<'PY'
import ctypes.util, json, os, pathlib, re, subprocess, sys
icd_file, layer_file, icd_out, layer_out = map(pathlib.Path, sys.argv[1:])
cache = {}
try:
    text = subprocess.run(['ldconfig', '-p'], check=True, text=True, capture_output=True).stdout
    for line in text.splitlines():
        match = re.match(r'\s*(\S+)\s+.*=>\s+(\S+)', line)
        if match: cache.setdefault(match.group(1), []).append(match.group(2))
except (OSError, subprocess.CalledProcessError):
    pass
search_dirs = [pathlib.Path(p) for p in os.environ.get('LD_LIBRARY_PATH','').split(':') if p]
search_dirs += [pathlib.Path(p) for p in ('/usr/lib','/usr/lib64','/lib','/lib64','/usr/local/lib')]
def resolve(value, manifest):
    p = pathlib.Path(value)
    candidates = []
    if p.is_absolute(): candidates.append(p)
    elif '/' in value: candidates.append(manifest.parent / p)
    else:
        candidates.extend(d / value for d in search_dirs)
        candidates.extend(pathlib.Path(x) for x in cache.get(value, []))
        found = ctypes.util.find_library(value.removeprefix('lib').split('.so')[0])
        if found: candidates.extend(pathlib.Path(x) for x in cache.get(found, []))
    for candidate in candidates:
        if candidate.exists(): return str(candidate.resolve())
    return None
def audit(paths_file, output):
    rows=[]
    for line in paths_file.read_text(encoding='utf-8').splitlines():
        manifest=pathlib.Path(line)
        try:
            doc=json.loads(manifest.read_text(encoding='utf-8'))
            item=doc.get('ICD') if isinstance(doc.get('ICD'),dict) else doc.get('layer') if isinstance(doc.get('layer'),dict) else doc
            library=item.get('library_path')
            resolved=resolve(library,manifest) if isinstance(library,str) else None
            rows.append({'manifest':str(manifest),'name':item.get('name'),'library_path':library,
                         'resolved_library':resolved,'status':'PASS' if resolved else 'UNRESOLVED'})
        except Exception as exc:
            rows.append({'manifest':str(manifest),'status':'INVALID_MANIFEST','error':str(exc)})
    output.write_text(json.dumps(rows,indent=2)+'\n',encoding='utf-8')
    return rows
a=audit(icd_file,icd_out); b=audit(layer_file,layer_out)
print(json.dumps({'icd_entries':len(a),'icd_resolved':sum(x['status']=='PASS' for x in a),
                  'layer_entries':len(b),'layer_resolved':sum(x['status']=='PASS' for x in b)},indent=2))
PY
if python3 - "${RUN_DIR}/icd-library-audit.json" <<'PY'
import json, pathlib, sys
rows=json.loads(pathlib.Path(sys.argv[1]).read_text())
raise SystemExit(0 if rows and all(x.get('status')=='PASS' for x in rows) else 1)
PY
then record "Vulkan ICD manifests and driver libraries" "Dependency checked" "PASS" "every discovered ICD manifest parses and its driver shared library resolves" "${RUN_DIR#${ROOT}/}/icd-library-audit.json"; else record "Vulkan ICD manifests and driver libraries" "Dependency checked" "FAIL" "no ICD or at least one manifest/library failed parsing or resolution" "${RUN_DIR#${ROOT}/}/icd-library-audit.json"; fi
if python3 - "${RUN_DIR}/layer-library-audit.json" <<'PY'
import json, pathlib, sys
rows=json.loads(pathlib.Path(sys.argv[1]).read_text())
raise SystemExit(0 if rows and any(x.get('name')=='VK_LAYER_KHRONOS_validation' and x.get('status')=='PASS' for x in rows) else 1)
PY
then record "Khronos validation layer manifest and library" "Dependency checked" "PASS" "the Khronos manifest parses and its declared shared library resolves" "${RUN_DIR#${ROOT}/}/layer-library-audit.json"; else record "Khronos validation layer manifest and library" "Dependency checked" "FAIL" "the expected layer manifest or declared library was not resolved" "${RUN_DIR#${ROOT}/}/layer-library-audit.json"; fi

if [[ -d /dev/dri ]]; then
    { ls -la /dev/dri; for node in /dev/dri/card* /dev/dri/renderD*; do [[ -e "$node" ]] || continue; stat -c '%A %U:%G %n' "$node"; [[ -r "$node" ]] && echo "readable: $node" || echo "NOT readable: $node"; [[ -w "$node" ]] && echo "writable: $node" || echo "NOT writable: $node"; done; } > "${RUN_DIR}/drm-devices.txt" 2>&1
    record "DRM device nodes" "Dependency checked" "PASS" "/dev/dri exists; device inventory recorded" "${RUN_DIR#${ROOT}/}/drm-devices.txt"
    render_access=0
    for node in /dev/dri/renderD*; do
      [[ -e "$node" ]] || continue
      if [[ -r "$node" && -w "$node" ]]; then render_access=1; fi
    done
    if (( render_access == 1 )); then record "DRM render-node permissions" "Dependency checked" "PASS" "current user can read and write at least one render node" "${RUN_DIR#${ROOT}/}/drm-devices.txt";
    else record "DRM render-node permissions" "Dependency checked" "FAIL" "no render node is both readable and writable by the current user" "${RUN_DIR#${ROOT}/}/drm-devices.txt"; fi
else
    record "DRM device nodes" "Dependency checked" "FAIL" "/dev/dri is absent" ""
fi
if [[ -n "${WAYLAND_DISPLAY:-}" && -n "${XDG_RUNTIME_DIR:-}" ]]; then record "Wayland session environment" "Dependency checked" "PASS" "WAYLAND_DISPLAY and XDG_RUNTIME_DIR are set; actual SDL display operation requires runtime test" "${RUN_DIR#${ROOT}/}/environment.txt"; else skip "Wayland session check" "Dependency checked" "Wayland environment variables are not both set"; fi
if [[ -n "${DISPLAY:-}" ]]; then record "X11/XWayland display environment" "Dependency checked" "PASS" "DISPLAY is set; actual SDL X11 fallback is tested separately when requested" "${RUN_DIR#${ROOT}/}/environment.txt"; else skip "X11/XWayland display check" "Dependency checked" "DISPLAY is unset"; fi

# Four clean, compiler-specific graphics builds. Every build gets a unique fresh directory.
declare -A BUILD_OK=()
declare -A CC_FOR=()
declare -A CXX_FOR=()
CC_FOR[gcc]="$(command -v gcc 2>/dev/null || true)"
CXX_FOR[gcc]="$(command -v g++ 2>/dev/null || true)"
CC_FOR[clang]="$(command -v clang 2>/dev/null || true)"
CXX_FOR[clang]="$(command -v clang++ 2>/dev/null || true)"

for compiler in gcc clang; do
  for mode in debug release; do
    config="${compiler}-${mode}-graphics"
    build_dir="${RUN_DIR}/build/${config}"
    stage_dir="${RUN_DIR}/stage/${config}"
    c_compiler="${CC_FOR[$compiler]}"
    cxx_compiler="${CXX_FOR[$compiler]}"
    build_type="Debug"
    [[ "$mode" == "release" ]] && build_type="Release"
    if [[ -z "$c_compiler" || -z "$cxx_compiler" ]]; then
      record "configure ${config}" "Configured" "SKIPPED" "required compiler executable is missing" ""
      BUILD_OK["$config"]=0
      continue
    fi
    run_logged "configure-${config}" "Configured" cmake -S "$ROOT" -B "$build_dir" -G Ninja \
      -DCMAKE_BUILD_TYPE="$build_type" \
      -DCMAKE_C_COMPILER="$c_compiler" -DCMAKE_CXX_COMPILER="$cxx_compiler" \
      -DMENGINE_BUILD_GRAPHICS=ON -DMENGINE_BUILD_TESTS=ON \
      -DMENGINE_BUILD_GRAPHICS_RUNTIME_TESTS=ON -DMENGINE_BUILD_SHARED=ON
    config_rc=$?
    if (( config_rc != 0 )); then BUILD_OK["$config"]=0; continue; fi

    identity_log="${RUN_DIR}/logs/compiler-identity-${config}.txt"
    cache_file="${build_dir}/CMakeCache.txt"
    {
      echo "Expected C compiler: ${c_compiler}"
      echo "Expected C++ compiler: ${cxx_compiler}"
      grep -E 'CMAKE_(C|CXX)_COMPILER(:FILEPATH|:STRING)?=' "$cache_file" || true
      grep -E 'The CXX compiler identification|The C compiler identification|CMAKE_CXX_COMPILER:' "${RUN_DIR}/logs/configure-${config}.log" || true
      echo "Verbose compile command evidence is in build-${config}.log"
    } > "$identity_log"
    expected_cxx_real="$(readlink -f "$cxx_compiler")"
    expected_c_real="$(readlink -f "$c_compiler")"
    cached_c="$(sed -nE 's/^CMAKE_C_COMPILER:(FILEPATH|STRING)=([^ ]+)$/\2/p' "$cache_file" | head -n1)"
    cached_cxx="$(sed -nE 's/^CMAKE_CXX_COMPILER:(FILEPATH|STRING)=([^ ]+)$/\2/p' "$cache_file" | head -n1)"
    cached_c_real="$(readlink -f "$cached_c" 2>/dev/null || true)"
    cached_cxx_real="$(readlink -f "$cached_cxx" 2>/dev/null || true)"
    if [[ -z "$cached_c_real" || "$cached_c_real" != "$expected_c_real" || -z "$cached_cxx_real" || "$cached_cxx_real" != "$expected_cxx_real" ]]; then
      record "compiler identity ${config}" "Dependency checked" "FAIL" "CMakeCache C/C++ compiler paths do not resolve to expected ${expected_c_real} and ${expected_cxx_real}; build withheld" "${identity_log#${ROOT}/}"
      BUILD_OK["$config"]=0
      continue
    fi
    if [[ "$compiler" == gcc ]] && ! grep -Eqi 'GNU' "${RUN_DIR}/logs/configure-${config}.log"; then
      record "compiler identity ${config}" "Dependency checked" "FAIL" "configure output did not identify GNU compiler" "${identity_log#${ROOT}/}"
      BUILD_OK["$config"]=0; continue
    fi
    if [[ "$compiler" == clang ]] && ! grep -Eqi 'Clang' "${RUN_DIR}/logs/configure-${config}.log"; then
      record "compiler identity ${config}" "Dependency checked" "FAIL" "configure output did not identify Clang compiler" "${identity_log#${ROOT}/}"
      BUILD_OK["$config"]=0; continue
    fi
    record "compiler identity ${config}" "Dependency checked" "PASS" "CMake cache and configure output agree with explicit compiler path" "${identity_log#${ROOT}/}"

    run_logged "build-${config}" "Compiled" cmake --build "$build_dir" --verbose --parallel "${MENGINE_BUILD_JOBS:-2}"
    build_rc=$?
    if (( build_rc != 0 )); then BUILD_OK["$config"]=0; continue; fi
    verbose_log="${RUN_DIR}/logs/build-${config}.log"
    c_invocation=0; cxx_invocation=0
    if grep -Fq "$expected_c_real" "$verbose_log" || grep -Fq "$c_compiler" "$verbose_log"; then c_invocation=1; fi
    if grep -Fq "$expected_cxx_real" "$verbose_log" || grep -Fq "$cxx_compiler" "$verbose_log"; then cxx_invocation=1; fi
    if (( c_invocation == 0 || cxx_invocation == 0 )); then
      record "verbose compiler invocation ${config}" "Compiled" "FAIL" "verbose log does not prove both selected C and C++ compiler executables" "${verbose_log#${ROOT}/}"
      BUILD_OK["$config"]=0; continue
    fi
    record "verbose compiler invocation ${config}" "Compiled" "PASS" "verbose build commands contain the selected C and C++ compiler executables" "${verbose_log#${ROOT}/}"

    ctest_log="${RUN_DIR}/logs/ctest-${config}.log"
    run_logged "ctest-${config}" "Smoke-tested" ctest --test-dir "$build_dir" --output-on-failure --output-junit "${RUN_DIR}/logs/ctest-${config}.xml" -E 'mengine\.graphics-(runtime-core|window-manager)'
    ctest_rc=$?
    if (( ctest_rc != 0 )); then BUILD_OK["$config"]=0; else BUILD_OK["$config"]=1; fi

    run_logged "install-${config}" "Installed" cmake --install "$build_dir" --prefix "$stage_dir" || BUILD_OK["$config"]=0
    if [[ "$mode" == "debug" ]]; then
      for variant in static shared; do
        consumer_source="${ROOT}/examples/consumer-${variant}"
        consumer_build="${RUN_DIR}/consumers/${compiler}-${mode}-${variant}"
        run_logged "consumer-configure-${compiler}-${variant}" "Configured" cmake -S "$consumer_source" -B "$consumer_build" -G Ninja \
          -DCMAKE_C_COMPILER="${CC_FOR[$compiler]}" -DCMAKE_CXX_COMPILER="${CXX_FOR[$compiler]}" \
          -DCMAKE_PREFIX_PATH="$stage_dir" || { BUILD_OK["$config"]=0; continue; }
        run_logged "consumer-build-${compiler}-${variant}" "Linked" cmake --build "$consumer_build" --verbose || { BUILD_OK["$config"]=0; continue; }
        run_logged "consumer-run-${compiler}-${variant}" "Smoke-tested" "${consumer_build}/consumer" || BUILD_OK["$config"]=0
      done
    fi

    if [[ -n "${WAYLAND_DISPLAY:-}" && -n "${XDG_RUNTIME_DIR:-}" ]]; then
      runtime_backend="wayland"
    elif [[ -n "${DISPLAY:-}" ]]; then
      runtime_backend="x11"
    else
      runtime_backend="unavailable"
    fi

    if [[ "$runtime_backend" != "unavailable" ]]; then
      # Core presentation/input/EngineHost test, isolated from compositor-controlled
      # window-manager subtests. CTest TIMEOUT=150s; timeout(1) is an outer guard.
      runtime_core_log="${RUN_DIR}/logs/graphics-runtime-core-${runtime_backend}-${config}.log"
      runtime_core_xml="${RUN_DIR}/logs/graphics-runtime-core-${runtime_backend}-${config}.xml"
      run_logged "graphics-runtime-core-${runtime_backend}-${config}" "Runtime-verified" \
        timeout --signal=TERM --kill-after=15s "${GRAPHICS_OUTER_TIMEOUT}s" \
        env SDL_VIDEODRIVER="$runtime_backend" ctest --test-dir "$build_dir" --verbose --output-on-failure \
        --output-junit "$runtime_core_xml" -R '^mengine\.graphics-runtime-core$'
      runtime_core_rc=$?
      if (( runtime_core_rc == 0 )) && grep -Eq 'validation warnings=[0-9]+, errors=0' "$runtime_core_log"; then
        warning_count="$(sed -nE 's/.*validation warnings=([0-9]+), errors=0.*/\1/p' "$runtime_core_log" | tail -n1)"
        record "Khronos validation core runtime summary ${config}" "Runtime-verified" "PASS" \
          "core presentation/input/EngineHost test completed with zero validation errors and ${warning_count:-unknown} warnings" "${runtime_core_log#${ROOT}/}"
      elif (( runtime_core_rc == 0 )); then
        record "Khronos validation core runtime summary ${config}" "Runtime-verified" "PENDING" \
          "CTest passed but a validation warning/error summary was not found in verbose output" "${runtime_core_log#${ROOT}/}"
      else
        record "Khronos validation core runtime summary ${config}" "Runtime-verified" "FAIL" \
          "core SDL3/Vulkan runtime test failed or timed out; inspect the retained partial log" "${runtime_core_log#${ROOT}/}"
      fi

      # The window-manager executable emits an independent result for each
      # operation. CAPABILITY_LIMITED/PENDING are never converted to PASS.
      runtime_wm_log="${RUN_DIR}/logs/graphics-window-manager-${runtime_backend}-${config}.log"
      runtime_wm_xml="${RUN_DIR}/logs/graphics-window-manager-${runtime_backend}-${config}.xml"
      run_logged "graphics-window-manager-${runtime_backend}-${config}" "Smoke-tested" \
        timeout --signal=TERM --kill-after=15s "${GRAPHICS_OUTER_TIMEOUT}s" \
        env SDL_VIDEODRIVER="$runtime_backend" ctest --test-dir "$build_dir" --verbose --output-on-failure \
        --output-junit "$runtime_wm_xml" -R '^mengine\.graphics-window-manager$'
      runtime_wm_rc=$?

      for wm_subtest in resize-window-size resize-drawable-size swapchain-recreation minimize restore; do
        marker_line="$(grep -E "MENGINE_WM_SUBTEST ${wm_subtest} (PASS|CAPABILITY_LIMITED|PENDING|FAIL):" "$runtime_wm_log" | tail -n1 || true)"
        if [[ -n "$marker_line" ]]; then
          wm_status="$(sed -nE "s/.*MENGINE_WM_SUBTEST ${wm_subtest} (PASS|CAPABILITY_LIMITED|PENDING|FAIL):.*/\1/p" <<<"$marker_line")"
          wm_detail="${marker_line##*: }"
          record "window-manager subtest ${wm_subtest} ${config}" "Runtime-verified" "$wm_status" "$wm_detail" "${runtime_wm_log#${ROOT}/}"
        else
          record "window-manager subtest ${wm_subtest} ${config}" "Runtime-verified" "PENDING" \
            "no completion marker was emitted (runtime failed, timed out, or ended before this subtest); no pass inferred" "${runtime_wm_log#${ROOT}/}"
        fi
      done
      if (( runtime_wm_rc == 0 )) && grep -Eq 'validation warnings=[0-9]+, errors=0' "$runtime_wm_log"; then
        wm_warning_count="$(sed -nE 's/.*validation warnings=([0-9]+), errors=0.*/\1/p' "$runtime_wm_log" | tail -n1)"
        record "Khronos validation window-manager teardown ${config}" "Runtime-verified" "PASS" \
          "renderer teardown reported zero validation errors and ${wm_warning_count:-unknown} warnings; compositor operation statuses are recorded independently" "${runtime_wm_log#${ROOT}/}"
      elif (( runtime_wm_rc == 0 )); then
        record "Khronos validation window-manager teardown ${config}" "Runtime-verified" "PENDING" \
          "CTest completed but a validation teardown summary was not found" "${runtime_wm_log#${ROOT}/}"
      else
        record "Khronos validation window-manager teardown ${config}" "Runtime-verified" "FAIL" \
          "window-manager test failed or timed out; partial log retained" "${runtime_wm_log#${ROOT}/}"
      fi

      capability_file="${build_dir}/mengine-vulkan-test-capabilities.json"
      wm_capability_file="${build_dir}/mengine-vulkan-wm-capabilities.json"
      if [[ -f "$capability_file" ]]; then cp "$capability_file" "${RUN_DIR}/mengine-vulkan-capabilities-${config}.json"; fi
      if [[ -f "$wm_capability_file" ]]; then cp "$wm_capability_file" "${RUN_DIR}/mengine-vulkan-wm-capabilities-${config}.json"; fi

      if (( runtime_core_rc == 0 )); then
        if [[ -f "$capability_file" ]] && python3 - "$capability_file" <<'PY'
import json, sys
with open(sys.argv[1], encoding='utf-8') as stream: report=json.load(stream)
kind=report.get('selected_device', {}).get('device_type')
raise SystemExit(0 if kind in (1,2) else 1)
PY
        then
          record "physical GPU core frame presentation ${config}" "Hardware-verified" "PASS" \
            "core runtime test presented frames using an integrated/discrete Vulkan GPU; see capability JSON" "${RUN_DIR#${ROOT}/}/mengine-vulkan-capabilities-${config}.json"
          if python3 - "$capability_file" <<'PY'
import json, sys
with open(sys.argv[1], encoding='utf-8') as stream: d=json.load(stream)['selected_device']
raise SystemExit(0 if d.get('vendor_id') == 0x8086 and d.get('device_id') == 0x9a78 else 1)
PY
          then
            record "Intel Tiger Lake-LP 8086:9a78 core Vulkan target" "Hardware-verified" "PASS" \
              "core runtime test completed on the exact requested Intel PCI device" "${RUN_DIR#${ROOT}/}/mengine-vulkan-capabilities-${config}.json"
          else
            record "Intel Tiger Lake-LP 8086:9a78 core Vulkan target" "Hardware-verified" "PENDING" \
              "a physical GPU was tested, but it was not the requested Intel 8086:9a78 device" "${RUN_DIR#${ROOT}/}/mengine-vulkan-capabilities-${config}.json"
          fi
        else
          if python3 - "$capability_file" <<'PY'
import json, sys
with open(sys.argv[1], encoding='utf-8') as stream: d=json.load(stream)['selected_device']
raise SystemExit(0 if d.get('device_type') == 4 else 1)
PY
          then
            record "SOFTWARE VULKAN core runtime ${config}" "Runtime-verified" "PASS" \
              "runtime test passed using a Vulkan CPU device; software rendering is not physical GPU acceptance" "${RUN_DIR#${ROOT}/}/mengine-vulkan-capabilities-${config}.json"
          else
            record "virtual/non-physical Vulkan core runtime ${config}" "Runtime-verified" "PASS" \
              "runtime test passed, but device is not classified as integrated/discrete physical GPU" "${RUN_DIR#${ROOT}/}/mengine-vulkan-capabilities-${config}.json"
          fi
          record "physical GPU frame presentation ${config}" "Hardware-verified" "SKIPPED" \
            "selected Vulkan device is not a physical integrated/discrete GPU" "${RUN_DIR#${ROOT}/}/mengine-vulkan-capabilities-${config}.json"
          record "Intel Tiger Lake-LP 8086:9a78 core Vulkan target" "Hardware-verified" "PENDING" \
            "requested Intel physical GPU was not the selected device" "${RUN_DIR#${ROOT}/}/mengine-vulkan-capabilities-${config}.json"
        fi
      else
        record "physical GPU core frame presentation ${config}" "Hardware-verified" "PENDING" \
          "core graphics runtime did not complete successfully; no presentation claim made" "${runtime_core_log#${ROOT}/}"
      fi
    else
      skip "graphics runtime core ${config}" "Runtime-verified" "neither WAYLAND_DISPLAY nor DISPLAY is set"
      skip "graphics runtime window-manager ${config}" "Runtime-verified" "neither WAYLAND_DISPLAY nor DISPLAY is set"
      for wm_subtest in resize-window-size resize-drawable-size swapchain-recreation minimize restore; do
        record "window-manager subtest ${wm_subtest} ${config}" "Runtime-verified" "PENDING" \
          "no display session; operation was not attempted" ""
      done
    fi
  done
done

# Optional separate X11/XWayland diagnostic; never merged into the Wayland result.
if [[ "${MENGINE_TEST_X11:-0}" == "1" && -n "${DISPLAY:-}" && -f "${RUN_DIR}/build/gcc-debug-graphics/CTestTestfile.cmake" ]]; then
    run_logged "graphics-runtime-x11-xwayland" "Smoke-tested" \
      timeout --signal=TERM --kill-after=15s "${GRAPHICS_OUTER_TIMEOUT}s" \
      env SDL_VIDEODRIVER=x11 ctest --test-dir "${RUN_DIR}/build/gcc-debug-graphics" --verbose --output-on-failure \
      --output-junit "${RUN_DIR}/logs/graphics-runtime-x11-xwayland.xml" -R '^mengine\.graphics-(runtime-core|window-manager)$'
else
    skip "X11/XWayland SDL runtime diagnostic" "Runtime-verified" "set MENGINE_TEST_X11=1 with a working DISPLAY to run this separately"
fi

# Hardware evidence that cannot be inferred from a successful build or software device.
if ! awk -F '\t' '$1 == "Intel Tiger Lake-LP 8086:9a78 hardware target" || $1 == "Intel Tiger Lake-LP 8086:9a78 core Vulkan target" { found=1 } END { exit found ? 0 : 1 }' "${RECORDS}"; then
    record "Intel Tiger Lake-LP 8086:9a78 hardware target" "Hardware-verified" "PENDING" "no successful runtime result proved that the requested Intel device was selected and presented frames" ""
fi
if ! awk -F '\t' '$1 == "physical GPU frame submission" || $1 ~ /^physical GPU frame submission / || $1 ~ /^physical GPU core frame presentation / { found=1 } END { exit found ? 0 : 1 }' "${RECORDS}"; then
    record "physical GPU frame submission" "Hardware-verified" "PENDING" "no physical GPU frame submission was verified in this run" ""
fi
record "optional Intel desktop triangle screenshot" "Hardware-verified" "PENDING" "optional visual archive item; screenshot is not a formal ADR-020 acceptance gate and none was supplied" ""
record "AMD RADV physical GPU acceptance" "Hardware-verified" "PENDING" "no AMD physical device was available to this run; source policy is vendor-neutral but RADV hardware is not verified" ""
record "NVIDIA proprietary/NVK physical GPU acceptance" "Hardware-verified" "PENDING" "no NVIDIA physical device was available to this run; proprietary and NVK hardware remain unverified" ""
# Record the previously accepted baseline; this run records new operations and does not automatically revoke or extend that decision.
record "M1 baseline decision (ADR-026)" "Acceptance baseline" "ACCEPTED_BASELINE" "M1 accepted for the Intel Linux Vulkan vertical slice; review this run for regressions if source/dependencies changed" "docs/adr/ADR-026-m1-acceptance-reconciliation.md"

# Build the machine-readable report exclusively from recorded command outcomes.
python3 - "${RECORDS}" "${MACHINE_REPORT}" "${HUMAN_REPORT}" "${RUN_ID}" <<'PY'
import csv, json, pathlib, sys
records_path, json_path, md_path = map(pathlib.Path, sys.argv[1:4])
run_id = sys.argv[4]
with records_path.open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
summary = {status: sum(row['status'] == status for row in rows) for status in ('PASS','FAIL','BLOCKED','PENDING','SKIPPED','CAPABILITY_LIMITED','TIMEOUT')}
json_path.write_text(json.dumps({
    'milestone': 'M1', 'recorded_baseline_decision': 'ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE (ADR-026)', 'run_id': run_id,
    'this_run_is_supplemental': True,
    'host': 'Arch Linux x86_64', 'summary': summary, 'operations': rows,
    'notes': [
        'A skipped runtime test is not a pass.',
        'A Vulkan CPU/virtual implementation is SOFTWARE VULKAN, not physical GPU acceptance.',
        'This report only describes commands executed by this script on the host where it ran.'
    ]
}, indent=2) + '\n', encoding='utf-8')
lines = [
    '# MEngine M1 Arch Linux Verification', '',
    f'- Run ID: `{run_id}`', '- Host classification: Arch Linux x86_64 (script precondition passed)',
    '- **Recorded M1 baseline: ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE (ADR-026).** This invocation is supplemental evidence; it does not automatically revoke or reassert the original run.', '',
    '## Operation summary', '', '| Result | Count |', '|---|---:|'
]
for key, value in summary.items(): lines.append(f'| {key} | {value} |')
lines += ['', '## Executed operations', '', '| Operation | Classification | Status | Reason | Evidence |', '|---|---|---|---|---|']
for row in rows:
    def clean(value): return str(value).replace('|','\\|').replace('`','\\`')
    lines.append('| ' + ' | '.join(clean(row[k]) for k in ('operation','classification','status','reason','evidence')) + ' |')
lines += ['', '## Interpretation', '',
    '- `PASS` means the recorded command exited successfully; it does not automatically imply hardware acceptance.',
    '- `SKIPPED`, `BLOCKED`, `PENDING` and `CAPABILITY_LIMITED` are not passes. Compositor limitation affects only that subtest, not core presentation results.',
    '- Both graphics CTests have a 150-second CTest TIMEOUT and an outer `timeout` guard; a timeout is always recorded as FAIL with partial logs retained.',
    '- Check the `mengine-vulkan-capabilities-*.json` reports to distinguish Intel/AMD/NVIDIA physical GPUs from CPU/virtual Vulkan implementations.',
    '- Wayland and optional X11/XWayland runs are recorded separately.',
    '- This script never uses sudo or changes packages, drivers, or system configuration.', '']
md_path.write_text('\n'.join(lines), encoding='utf-8')
print(f'Wrote {json_path} and {md_path}; summary={summary}')
PY

# Optional vendor/screenshot qualifications are recorded separately; ADR-026 retains the accepted Intel M1 baseline.
echo "Human report: ${HUMAN_REPORT}"
echo "Machine report: ${MACHINE_REPORT}"
echo "All evidence: ${RUN_DIR}"
if awk -F '\t' 'NR > 1 && $3 == "FAIL" { failed = 1 } END { exit failed ? 0 : 1 }' "${RECORDS}"; then
    echo "Verification completed with one or more failed operations; inspect ${HUMAN_REPORT}" >&2
    exit 1
fi
echo "No executed operation failed. Skipped/pending items remain explicitly pending; the recorded ADR-026 M1 baseline remains accepted for the Intel Linux Vulkan vertical slice. Review any failures against this baseline if source/dependencies changed."
exit 0
