#!/usr/bin/env bash
# M2 Increment 2 verification on Arch Linux x86-64.
# No sudo, package installation, driver mutation, or system configuration writes.
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ARCHIVE_ROOT="$ROOT/artifacts/m2/archlinux"
RUN_ID="$(date -u +%Y%m%dT%H%M%SZ)-$$"
HOST_ARCH="$(uname -m)"
OUT="$ARCHIVE_ROOT/$RUN_ID"
mkdir -p "$OUT"

passed=0
failed=0
pending=0
LAST_COMMAND=""
LAST_EXIT_CODE=""
LAST_LOG=""
printf 'status\tname\tdetail\tcommand\texit_code\tlog\n' > "$OUT/results.tsv"

record() {
    local status="$1" name="$2" detail="$3"
    local command="$LAST_COMMAND" exit_code="$LAST_EXIT_CODE" log="$LAST_LOG"
    if (($# >= 4)); then command="$4"; exit_code="${5-}"; log="${6-}"; fi
    printf '%s\t%s\t%s\t%s\t%s\t%s\n' \
        "$status" "$name" "$detail" "$command" "$exit_code" "$log" >> "$OUT/results.tsv"
    case "$status" in
        PASS) passed=$((passed + 1)) ;;
        FAIL) failed=$((failed + 1)) ;;
        SKIPPED|PENDING|BLOCKED) pending=$((pending + 1)) ;;
    esac
    LAST_COMMAND=""; LAST_EXIT_CODE=""; LAST_LOG=""
}

run_logged() {
    local log="$1"; shift
    LAST_COMMAND=""
    printf -v LAST_COMMAND '%q ' "$@"
    LAST_COMMAND="${LAST_COMMAND% }"
    LAST_EXIT_CODE="RUNNING"
    LAST_LOG="${log#"$OUT"/}"
    {
        printf '$'
        printf ' %q' "$@"
        printf '\n'
    } > "$log"
    "$@" >> "$log" 2>&1
    local rc=$?
    LAST_EXIT_CODE="$rc"
    printf '\nEXIT_CODE=%s\n' "$rc" >> "$log"
    return "$rc"
}

capture_environment() {
    {
        echo "Run ID: $RUN_ID"
        echo "UTC: $(date -u --iso-8601=seconds)"
        echo "OS: $(. /etc/os-release 2>/dev/null; echo "${PRETTY_NAME:-unknown}")"
        echo "Architecture: $(uname -m)"
        echo "Kernel: $(uname -sr)"
        for tool in gcc g++ clang clang++ cmake ninja python3 pkg-config vulkaninfo glslc glslangValidator spirv-val; do
            if command -v "$tool" >/dev/null 2>&1; then
                case "$tool" in
                    gcc|g++|clang|clang++|cmake|vulkaninfo|glslc|glslangValidator|spirv-val)
                        echo "$tool: $($tool --version 2>&1 | head -n1)" ;;
                    *) echo "$tool: $(command -v "$tool")" ;;
                esac
            else echo "$tool: unavailable"; fi
        done
        echo "SDL3 pkg-config: $(pkg-config --modversion sdl3 2>&1 || true)"
        echo "Vulkan pkg-config: $(pkg-config --modversion vulkan 2>&1 || true)"
        echo "Vulkan pkg-config libdir: $(pkg-config --variable=libdir vulkan 2>&1 || true)"
        echo "WAYLAND_DISPLAY: ${WAYLAND_DISPLAY:-unset}"
        echo "DISPLAY: ${DISPLAY:-unset}"
        echo "SDL_VIDEODRIVER: ${SDL_VIDEODRIVER:-unset}"
        echo "XDG_SESSION_TYPE: ${XDG_SESSION_TYPE:-unset}"
        echo "DRM nodes: $(ls /dev/dri 2>/dev/null | tr '\n' ' ' || true)"
        echo "ICD manifests:"
        find /usr/share/vulkan/icd.d -maxdepth 1 -type f -name '*.json' -print 2>/dev/null | sort || true
        echo "Explicit layer manifests:"
        find /usr/share/vulkan/explicit_layer.d -maxdepth 1 -type f -name '*.json' -print 2>/dev/null | sort || true
        echo "Package records (informational; no package manager mutation):"
        if command -v pacman >/dev/null 2>&1; then
            pacman -Q gcc clang cmake ninja sdl3 vulkan-headers vulkan-icd-loader vulkan-tools vulkan-validation-layers glslang shaderc 2>&1 || true
        fi
    } > "$OUT/environment.txt"
}

write_report() {
    python3 - "$OUT" "$RUN_ID" <<'PY'
import json, pathlib, platform, sys
out = pathlib.Path(sys.argv[1])
run_id = sys.argv[2]
os_release = {}
try:
    for line in pathlib.Path('/etc/os-release').read_text(encoding='utf-8').splitlines():
        if '=' in line:
            key, value = line.split('=', 1)
            os_release[key] = value.strip().strip('"')
except OSError:
    pass
operations = []
for line in (out / 'results.tsv').read_text(encoding='utf-8').splitlines()[1:]:
    parts = line.split('\t', 5)
    if len(parts) != 6:
        continue
    status, name, detail, command, exit_code, log = parts
    try:
        parsed_exit = int(exit_code) if exit_code not in ('', 'RUNNING', 'NOT_RUN') else None
    except ValueError:
        parsed_exit = None
    operations.append({
        'status': status, 'name': name, 'detail': detail,
        'command': command or None, 'exit_code': parsed_exit, 'log': log or None
    })
passed = sum(op['status'] == 'PASS' for op in operations)
failed = sum(op['status'] == 'FAIL' for op in operations)
pending = sum(op['status'] in ('SKIPPED', 'PENDING', 'BLOCKED') for op in operations)
arch_guard_passed = (os_release.get('ID') == 'arch' and platform.system() == 'Linux' and platform.machine() == 'x86_64')
exit_code = 2 if not arch_guard_passed else (1 if failed else (3 if pending else 0))
overall = 'FAIL' if failed else ('INCOMPLETE_SKIPPED_OR_PENDING' if pending else 'PASS')
files = sorted(p.name for p in out.iterdir() if p.is_file())
report = {
    'schema_version': 2,
    'run_id': run_id,
    'host_os_id': os_release.get('ID', 'unknown'),
    'host_os_name': os_release.get('PRETTY_NAME', platform.system()),
    'host_architecture': platform.machine(),
    'arch_guard_passed': arch_guard_passed,
    'scope': 'M2 Increment 2 Vulkan backend and capability report',
    'passed_operations': passed,
    'failed_operations': failed,
    'skipped_or_pending': pending,
    'overall': overall,
    'exit_code': exit_code,
    'operations': operations,
    'evidence_files': files,
    'results_file': 'results.tsv',
}
(out / 'REPORT.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
md = [
    '# MEngine M2 Increment 2 — Verification Report', '',
    f'- Run ID: {run_id}',
    f"- Host: {report['host_os_name']} ({report['host_architecture']})",
    f"- Arch host guard: {'PASS' if arch_guard_passed else 'FAIL'}",
    f'- PASS operations: {passed}', f'- FAIL operations: {failed}',
    f'- SKIPPED/PENDING operations: {pending}', f'- Overall: {overall}',
    f'- Script exit code: {exit_code}', '',
    '| Status | Operation | Exit | Command | Log | Detail |',
    '|---|---|---:|---|---|---|'
]
for op in operations:
    esc = lambda value: str(value or '').replace('|', '\\|').replace('\n', ' ')
    command = f"`{esc(op['command'])}`" if op['command'] else ''
    md.append(f"| {op['status']} | {esc(op['name'])} | {'' if op['exit_code'] is None else op['exit_code']} | {command} | {esc(op['log'])} | {esc(op['detail'])} |")
md += [
    '',
    'Commands and exit codes are recorded per operation in REPORT.json and results.tsv.',
    'A PENDING operation was blocked by a prerequisite and was not executed. A SKIPPED operation was intentionally or capability-limited; neither is a pass.',
    'CTest XML is written only for configurations that build and reach CTest. Missing XML is not reported as passed.',
    'A headless report does not establish presentation support. Surface support requires the SDL-backed surface operation and a live device/ICD.',
]
(out / 'REPORT.md').write_text('\n'.join(md) + '\n', encoding='utf-8')
PY
}

capture_environment
if [[ "$(uname -s)" != "Linux" || "$HOST_ARCH" != "x86_64" ]]; then
    record FAIL host "Requires Linux x86_64; found $(uname -s) $HOST_ARCH" "uname -s; uname -m" "$(uname -s) $(uname -m)" "environment.txt"
    write_report
    exit 2
fi
if [[ ! -r /etc/os-release ]] || ! grep -q '^ID=arch$' /etc/os-release; then
    record FAIL host "Requires Arch Linux; detected non-Arch OS" "grep -q '^ID=arch$' /etc/os-release" "1" "environment.txt"
    write_report
    exit 2
fi
record PASS host "Arch Linux x86_64 detected" "uname -s; uname -m; grep '^ID=' /etc/os-release" "0" "environment.txt"

required=(cmake ninja gcc g++ clang clang++ python3 timeout pkg-config)
missing=()
for item in "${required[@]}"; do command -v "$item" >/dev/null 2>&1 || missing+=("$item"); done
if ((${#missing[@]})); then
    record FAIL toolchain "Missing required tools: ${missing[*]}" "command -v ${required[*]}" "1" "environment.txt"
    write_report
    exit 1
fi
record PASS toolchain "GCC, Clang, CMake, Ninja, Python, timeout and pkg-config are available" "command -v ${required[*]}" "0" "environment.txt"

if pkg-config --exists sdl3; then record PASS sdl3 "SDL3 $(pkg-config --modversion sdl3)" "pkg-config --exists sdl3 && pkg-config --modversion sdl3" "0" "environment.txt"; else record FAIL sdl3 "SDL3 pkg-config metadata missing" "pkg-config --exists sdl3" "1" "environment.txt"; fi
if pkg-config --exists vulkan; then record PASS vulkan "Vulkan $(pkg-config --modversion vulkan)" "pkg-config --exists vulkan && pkg-config --modversion vulkan" "0" "environment.txt"; else record FAIL vulkan "Vulkan pkg-config metadata missing" "pkg-config --exists vulkan" "1" "environment.txt"; fi
if [[ -r /usr/include/vulkan/vulkan.h ]]; then record PASS vulkan-headers "Vulkan headers present" "test -r /usr/include/vulkan/vulkan.h" "0" "environment.txt"; else record FAIL vulkan-headers "Vulkan development header missing" "test -r /usr/include/vulkan/vulkan.h" "1" "environment.txt"; fi

# Arch may provide libvulkan through pkg-config/CMake without relying on an
# ldconfig cache entry. Check the actual linker file first, then optional cache.
VULKAN_LIBDIR="$(pkg-config --variable=libdir vulkan 2>/dev/null || true)"
VULKAN_LOADER_PATH=""
for candidate in "$VULKAN_LIBDIR/libvulkan.so" "$VULKAN_LIBDIR/libvulkan.so.1" /usr/lib/libvulkan.so /usr/lib/libvulkan.so.1 /usr/lib64/libvulkan.so /usr/lib64/libvulkan.so.1; do
    if [[ -n "$candidate" && -e "$candidate" ]]; then VULKAN_LOADER_PATH="$candidate"; break; fi
done
if [[ -z "$VULKAN_LOADER_PATH" ]] && command -v ldconfig >/dev/null 2>&1; then
    VULKAN_LOADER_PATH="$(ldconfig -p 2>/dev/null | awk '/libvulkan\.so/{print $NF; exit}')"
fi
if [[ -n "$VULKAN_LOADER_PATH" && -e "$VULKAN_LOADER_PATH" ]]; then
    record PASS vulkan-loader "Vulkan loader library found at $VULKAN_LOADER_PATH" "pkg-config --variable=libdir vulkan; test -e <libvulkan.so|libvulkan.so.1>; optional ldconfig -p fallback" "0" "environment.txt"
else
    record FAIL vulkan-loader "Vulkan loader linker/runtime library not found in pkg-config libdir, standard library paths or ldconfig cache" "pkg-config --variable=libdir vulkan; test -e libvulkan.so; optional ldconfig -p" "1" "environment.txt"
fi

if command -v glslc >/dev/null 2>&1 || command -v glslangValidator >/dev/null 2>&1; then record PASS shader-tool "Shader compiler available" "command -v glslc || command -v glslangValidator" "0" "environment.txt"; else record FAIL shader-tool "Neither glslc nor glslangValidator found" "command -v glslc || command -v glslangValidator" "1" "environment.txt"; fi
if command -v spirv-val >/dev/null 2>&1; then record PASS spirv-val "SPIR-V validator available" "command -v spirv-val" "0" "environment.txt"; else record SKIPPED spirv-val "SPIR-V validator unavailable; shader validation cannot be executed" "command -v spirv-val" "1" "environment.txt"; fi
if command -v vulkaninfo >/dev/null 2>&1; then
    if run_logged "$OUT/vulkaninfo-summary.log" timeout 60s vulkaninfo --summary; then record PASS vulkaninfo "vulkaninfo --summary completed"; else rc=$?; record FAIL vulkaninfo "vulkaninfo failed or timed out (exit $rc)"; fi
else
    record SKIPPED vulkaninfo "vulkaninfo tool unavailable" "command -v vulkaninfo" "1" "environment.txt"
fi

find /usr/share/vulkan/icd.d -maxdepth 1 -type f -name '*.json' -print 2>/dev/null | sort > "$OUT/icd-manifests.txt"
find /usr/share/vulkan/explicit_layer.d -maxdepth 1 -type f -name '*.json' -print 2>/dev/null | sort > "$OUT/validation-layer-manifests.txt"
if [[ -s "$OUT/icd-manifests.txt" ]]; then record PASS icd-manifests "ICD manifests found; see icd-manifests.txt" "find /usr/share/vulkan/icd.d -maxdepth 1 -type f -name '*.json'" "0" "icd-manifests.txt"; else record FAIL icd-manifests "No standard Vulkan ICD manifest found" "find /usr/share/vulkan/icd.d -maxdepth 1 -type f -name '*.json'" "1" "icd-manifests.txt"; fi
if grep -R -q 'VK_LAYER_KHRONOS_validation' /usr/share/vulkan/explicit_layer.d 2>/dev/null; then record PASS validation-layer "Khronos validation layer manifest found" "grep -R VK_LAYER_KHRONOS_validation /usr/share/vulkan/explicit_layer.d" "0" "validation-layer-manifests.txt"; else record SKIPPED validation-layer "Khronos validation layer manifest not found; optional validation cannot be enabled" "grep -R VK_LAYER_KHRONOS_validation /usr/share/vulkan/explicit_layer.d" "1" "validation-layer-manifests.txt"; fi
if [[ -d /dev/dri ]]; then ls -l /dev/dri > "$OUT/drm-permissions.txt" 2>&1; record PASS drm "DRM nodes listed; see drm-permissions.txt" "ls -l /dev/dri" "0" "drm-permissions.txt"; else record SKIPPED drm "No /dev/dri; software Vulkan may still be available" "test -d /dev/dri" "1" "drm-permissions.txt"; fi

matrix=(
    "gcc-debug|gcc|g++|Debug"
    "gcc-release|gcc|g++|Release"
    "clang-debug|clang|clang++|Debug"
    "clang-release|clang|clang++|Release"
)
for spec in "${matrix[@]}"; do
    IFS='|' read -r name cc cxx config <<< "$spec"
    build="$OUT/build/$name"
    mkdir -p "$OUT/build"
    if run_logged "$OUT/$name-configure.log" cmake -S "$ROOT" -B "$build" -G Ninja \
        -DCMAKE_BUILD_TYPE="$config" -DCMAKE_C_COMPILER="$(command -v "$cc")" \
        -DCMAKE_CXX_COMPILER="$(command -v "$cxx")" \
        -DMENGINE_BUILD_GRAPHICS=ON -DMENGINE_BUILD_TESTS=ON \
        -DMENGINE_BUILD_GRAPHICS_RUNTIME_TESTS=ON -DMENGINE_BUILD_SHARED=ON; then
        grep -E '^CMAKE_(C|CXX)_COMPILER:' "$build/CMakeCache.txt" > "$OUT/$name-compiler-cache.txt" || true
        record PASS "$name-configure" "Fresh graphics-enabled CMake configuration; explicit compiler identity captured"
    else
        record FAIL "$name-configure" "CMake configure failed; see $name-configure.log"
        record PENDING "$name-build" "Blocked because configure failed; no build command executed" "" "NOT_RUN" "$name-build-verbose.log"
        record PENDING "$name-ctest" "Blocked because configure/build did not complete" "" "NOT_RUN" "$name-ctest.log"
        record PENDING "$name-install" "Blocked because build did not complete" "" "NOT_RUN" "$name-install.log"
        record PENDING "$name-consumer-static" "Blocked because install did not complete" "" "NOT_RUN" "$name-consumer-static-configure.log"
        record PENDING "$name-consumer-shared" "Blocked because install did not complete" "" "NOT_RUN" "$name-consumer-shared-configure.log"
        continue
    fi
    if run_logged "$OUT/$name-build-verbose.log" cmake --build "$build" --verbose -j2; then
        record PASS "$name-build" "Static/shared SDK and graphics targets compiled and linked"
    else
        rc=$?
        record FAIL "$name-build" "Build failed with exit $rc; see $name-build-verbose.log"
        record PENDING "$name-ctest" "Blocked because build failed; CTest was not run" "" "NOT_RUN" "$name-ctest.log"
        record PENDING "$name-install" "Blocked because build failed" "" "NOT_RUN" "$name-install.log"
        record PENDING "$name-consumer-static" "Blocked because install did not complete" "" "NOT_RUN" "$name-consumer-static-configure.log"
        record PENDING "$name-consumer-shared" "Blocked because install did not complete" "" "NOT_RUN" "$name-consumer-shared-configure.log"
        continue
    fi
    if run_logged "$OUT/$name-ctest.log" ctest --test-dir "$build" --output-on-failure --timeout 180 --output-junit "$OUT/$name-ctest.xml"; then
        if [[ -s "$OUT/$name-ctest.xml" ]] && run_logged "$OUT/$name-ctest-skip-count.log" python3 -c \
            'import sys,xml.etree.ElementTree as ET; root=ET.parse(sys.argv[1]).getroot(); cases=root.findall(".//testcase"); print(sum(1 for case in cases if case.find("skipped") is not None))' \
            "$OUT/$name-ctest.xml"; then
            skipped_count="$(python3 -c 'import sys,xml.etree.ElementTree as ET; r=ET.parse(sys.argv[1]).getroot(); print(sum(1 for t in r.findall(".//testcase") if t.find("skipped") is not None))' "$OUT/$name-ctest.xml")"
            record PASS "$name-ctest" "CTest completed; see XML for exact test outcomes"
            if ((skipped_count > 0)); then
                record SKIPPED "$name-ctest-skipped-tests" "$skipped_count CTest test(s) were skipped; they are not counted as passed" "python3 -c '<count skipped elements in JUnit XML>' $name-ctest.xml" "0" "$name-ctest.xml"
            fi
        else
            rc=$?
            record FAIL "$name-ctest-report" "CTest ran but JUnit XML was missing or could not be parsed (exit $rc)"
        fi
    else
        rc=$?
        record FAIL "$name-ctest" "CTest exit $rc; inspect $name-ctest.log and XML"
    fi

    prefix="$OUT/stage/$name"
    if run_logged "$OUT/$name-install.log" cmake --install "$build" --prefix "$prefix"; then
        record PASS "$name-install" "Graphics-enabled static/shared SDK installed to a clean prefix"
        for kind in static shared; do
            if [[ "$kind" == static ]]; then consumer_src="$ROOT/examples/consumer-static"; else consumer_src="$ROOT/examples/consumer-shared"; fi
            cb="$OUT/consumers/$name-$kind"
            if run_logged "$OUT/$name-consumer-$kind-configure.log" cmake -S "$consumer_src" -B "$cb" -G Ninja \
                -DCMAKE_BUILD_TYPE="$config" -DCMAKE_CXX_COMPILER="$(command -v "$cxx")" -DCMAKE_PREFIX_PATH="$prefix"; then
                record PASS "$name-consumer-$kind-configure" "Independent consumer configured against the installed package"
                if run_logged "$OUT/$name-consumer-$kind-build.log" cmake --build "$cb" --verbose -j2; then
                    record PASS "$name-consumer-$kind-build" "Independent installed consumer compiled and linked"
                    if run_logged "$OUT/$name-consumer-$kind-run.log" "$cb/consumer"; then
                        record PASS "$name-consumer-$kind-run" "Independent installed consumer executed"
                    else
                        rc=$?; record FAIL "$name-consumer-$kind-run" "Consumer execution failed with exit $rc"
                    fi
                else
                    rc=$?; record FAIL "$name-consumer-$kind-build" "Consumer build failed with exit $rc"
                    record PENDING "$name-consumer-$kind-run" "Blocked because consumer did not link" "" "NOT_RUN" "$name-consumer-$kind-run.log"
                fi
            else
                rc=$?; record FAIL "$name-consumer-$kind-configure" "Consumer configure failed with exit $rc"
                record PENDING "$name-consumer-$kind-build" "Blocked because consumer configure failed" "" "NOT_RUN" "$name-consumer-$kind-build.log"
                record PENDING "$name-consumer-$kind-run" "Blocked because consumer build did not complete" "" "NOT_RUN" "$name-consumer-$kind-run.log"
            fi
        done
    else
        rc=$?; record FAIL "$name-install" "Install failed with exit $rc"
        for kind in static shared; do
            record PENDING "$name-consumer-$kind" "Blocked because SDK installation failed" "" "NOT_RUN" "$name-consumer-$kind-configure.log"
        done
    fi
done

GPU_REPORT="$OUT/gpu-capabilities-headless.json"
GPU_TOOL="$OUT/build/gcc-debug/mengine_gpu_report"
if [[ -x "$GPU_TOOL" ]]; then
    if run_logged "$OUT/gpu-report-headless.log" timeout 120s "$GPU_TOOL" --headless --gpu integrated --output "$GPU_REPORT"; then
        if run_logged "$OUT/gpu-report-headless-validate.log" python3 "$ROOT/tests/validate_vulkan_capability_report.py" "$GPU_REPORT"; then
            record PASS gpu-report-headless "Actual headless Vulkan report generated and validated; presentation was not requested"
        else rc=$?; record FAIL gpu-report-headless-json "Generated JSON validation failed with exit $rc"; fi
    else
        rc=$?
        if [[ $rc -eq 77 ]]; then record SKIPPED gpu-report-headless "No physical Vulkan device was enumerated; tool log/report preserved"
        elif [[ $rc -eq 124 || $rc -eq 137 ]]; then record FAIL gpu-report-headless "Runtime timed out with exit $rc; partial log/report preserved"
        else record FAIL gpu-report-headless "Tool failed with exit $rc; see gpu-report-headless.log"; fi
    fi
else
    record PENDING gpu-report-headless "Blocked because GCC Debug did not produce mengine_gpu_report" "" "NOT_RUN" "build/gcc-debug/mengine_gpu_report"
fi

DISPLAY_CONFIGURED=0
[[ -n "${WAYLAND_DISPLAY:-}${DISPLAY:-}${SDL_VIDEODRIVER:-}" ]] && DISPLAY_CONFIGURED=1
if [[ ! -x "$GPU_TOOL" ]]; then
    if ((DISPLAY_CONFIGURED)); then
        record PENDING gpu-report-surface "Display variables are configured, but GPU report executable was not built" "" "NOT_RUN" "build/gcc-debug/mengine_gpu_report"
    else
        record PENDING gpu-report-surface "Surface report was not attempted because executable is unavailable; display environment is also unset" "" "NOT_RUN" "gpu-report-surface.log"
    fi
elif (( ! DISPLAY_CONFIGURED )); then
    record SKIPPED gpu-report-surface "No display/video driver environment configured; surface capability cannot be exercised on this session" "test -n WAYLAND_DISPLAY || test -n DISPLAY || test -n SDL_VIDEODRIVER" "1" "environment.txt"
else
    SURFACE_REPORT="$OUT/gpu-capabilities-surface.json"
    if run_logged "$OUT/gpu-report-surface.log" timeout 120s "$GPU_TOOL" --gpu integrated --output "$SURFACE_REPORT"; then
        if run_logged "$OUT/gpu-report-surface-validate.log" python3 "$ROOT/tests/validate_vulkan_capability_report.py" "$SURFACE_REPORT"; then
            smoke_status="$(python3 -c 'import json,sys; print(json.load(open(sys.argv[1], encoding="utf-8"))["presentation_swapchain_smoke"]["status"])' "$SURFACE_REPORT")"
            case "$smoke_status" in
                created_and_destroyed) record PASS gpu-report-surface "SDL3 surface, compatible queues and real swapchain create/query/destroy smoke succeeded" ;;
                capability_limited) record SKIPPED gpu-report-surface "Actual SDL drawable extent prevented swapchain smoke; report contains capability limitation" ;;
                failed) record FAIL gpu-report-surface "Vulkan swapchain smoke failed; inspect JSON error and console log" ;;
                *) record FAIL gpu-report-surface "Unexpected swapchain smoke status: $smoke_status" ;;
            esac
        else rc=$?; record FAIL gpu-report-surface-json "Surface report JSON validation failed with exit $rc"; fi
    else
        rc=$?
        if [[ $rc -eq 77 && -s "$SURFACE_REPORT" ]] && grep -q 'capability_limited' "$SURFACE_REPORT"; then
            record SKIPPED gpu-report-surface "Surface path reported a genuine drawable capability limitation; see JSON/log"
        elif [[ $rc -eq 124 || $rc -eq 137 ]]; then
            record FAIL gpu-report-surface "Surface report timed out with exit $rc; partial output preserved"
        else
            record FAIL gpu-report-surface "SDL/Vulkan surface or swapchain smoke failed with exit $rc"
        fi
    fi
fi

TRIANGLE="$OUT/build/gcc-debug/mengine_triangle"
if [[ "${MENGINE_RUN_M1_TRIANGLE:-0}" == "1" && -x "$TRIANGLE" && $DISPLAY_CONFIGURED -eq 1 ]]; then
    if run_logged "$OUT/m1-direct-triangle-interactive.log" timeout 600s "$TRIANGLE" --gpu integrated; then
        record PASS m1-direct-triangle "Interactive M1 direct triangle was closed normally"
    else rc=$?; record FAIL m1-direct-triangle "Interactive M1 triangle exited/timed out with code $rc"; fi
else
    record SKIPPED m1-direct-triangle "Interactive direct-renderer regression not run; set MENGINE_RUN_M1_TRIANGLE=1 in a graphical session" "MENGINE_RUN_M1_TRIANGLE=1 timeout 600s <mengine_triangle> --gpu integrated" "NOT_RUN" "m1-direct-triangle-interactive.log"
fi

write_report
printf 'Increment 2 evidence: %s\nPASS=%s FAIL=%s SKIPPED/PENDING=%s\n' "$OUT" "$passed" "$failed" "$pending"
if ((failed)); then exit 1; fi
if ((pending)); then exit 3; fi
exit 0
