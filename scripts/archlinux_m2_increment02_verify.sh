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
M1_TRIANGLE_REQUESTED="${MENGINE_RUN_M1_TRIANGLE:-0}"

passed=0
failed=0
pending=0
skipped=0
blocked=0
capability_limited=0
not_applicable=0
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
        SKIPPED) skipped=$((skipped + 1)); pending=$((pending + 1)) ;;
        BLOCKED|PENDING) blocked=$((blocked + 1)); pending=$((pending + 1)) ;;
        CAPABILITY_LIMITED) capability_limited=$((capability_limited + 1)); pending=$((pending + 1)) ;;
        NOT_APPLICABLE) not_applicable=$((not_applicable + 1)) ;;
    esac
    LAST_COMMAND=""; LAST_EXIT_CODE=""; LAST_LOG=""
}

record_not_launched() {
    local status="$1" name="$2" detail="$3" log_relative="$4"
    local log_path="$OUT/$log_relative"
    mkdir -p "$(dirname "$log_path")"
    {
        printf 'NOT_LAUNCHED\n'
        printf 'Operation: %s\n' "$name"
        printf 'Reason: %s\n' "$detail"
    } > "$log_path"
    record "$status" "$name" "$detail" "" "NOT_LAUNCHED" "$log_relative"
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
        echo "MENGINE_RUN_M1_TRIANGLE: $M1_TRIANGLE_REQUESTED"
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
    status, name, detail, command, exit_code_text, log = parts
    try:
        parsed_exit = int(exit_code_text) if exit_code_text not in ('', 'RUNNING', 'NOT_RUN', 'NOT_LAUNCHED') else None
    except ValueError:
        parsed_exit = None
    if exit_code_text == 'NOT_LAUNCHED' or not command:
        launch_status = 'NOT_LAUNCHED'
    elif exit_code_text == 'RUNNING':
        launch_status = 'RUNNING'
    elif parsed_exit is not None:
        launch_status = 'LAUNCHED'
    else:
        launch_status = 'NOT_RECORDED'
    operations.append({
        'status': status, 'name': name, 'detail': detail,
        'command': command or None, 'execution_status': launch_status,
        'exit_code': parsed_exit, 'log': log or None
    })
status_counts = {key: sum(op['status'] == key for op in operations)
                 for key in ('PASS', 'FAIL', 'BLOCKED', 'PENDING', 'SKIPPED', 'CAPABILITY_LIMITED', 'NOT_APPLICABLE')}
passed = status_counts['PASS']
failed = status_counts['FAIL']
pending = sum(status_counts[key] for key in ('BLOCKED', 'PENDING', 'SKIPPED', 'CAPABILITY_LIMITED'))
arch_guard_passed = (os_release.get('ID') == 'arch' and platform.system() == 'Linux' and platform.machine() == 'x86_64')
exit_code = 2 if not arch_guard_passed else (1 if failed else (3 if pending else 0))
overall = 'FAIL' if failed else ('INCOMPLETE_SKIPPED_OR_PENDING' if pending else 'PASS')
files = sorted(p.name for p in out.iterdir() if p.is_file())
report = {
    'schema_version': 3,
    'run_id': run_id,
    'host_os_id': os_release.get('ID', 'unknown'),
    'host_os_name': os_release.get('PRETTY_NAME', platform.system()),
    'host_architecture': platform.machine(),
    'arch_guard_passed': arch_guard_passed,
    'scope': 'M2 Increment 2 Vulkan backend and capability report',
    'passed_operations': passed,
    'failed_operations': failed,
    'blocked_operations': status_counts['BLOCKED'],
    'pending_operations': status_counts['PENDING'],
    'skipped_operations': status_counts['SKIPPED'],
    'capability_limited_operations': status_counts['CAPABILITY_LIMITED'],
    'not_applicable_operations': status_counts['NOT_APPLICABLE'],
    'skipped_or_pending': pending,
    'status_counts': status_counts,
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
    f"- BLOCKED: {status_counts['BLOCKED']}",
    f"- SKIPPED: {status_counts['SKIPPED']}",
    f"- CAPABILITY_LIMITED: {status_counts['CAPABILITY_LIMITED']}",
    f"- NOT_APPLICABLE: {status_counts['NOT_APPLICABLE']}", '',
    '| Status | Execution | Operation | Exit | Command | Log | Detail |',
    '|---|---|---|---:|---|---|---|'
]
for op in operations:
    esc = lambda value: str(value or '').replace('|', '\\|').replace('\n', ' ')
    command = f"`{esc(op['command'])}`" if op['command'] else ''
    md.append(f"| {op['status']} | {op['execution_status']} | {esc(op['name'])} | {'' if op['exit_code'] is None else op['exit_code']} | {command} | {esc(op['log'])} | {esc(op['detail'])} |")
md += [
    '',
    'Commands and child-process exit codes are recorded only when a child was launched.',
    'NOT_LAUNCHED rows have an empty command, a NOT_LAUNCHED execution status and a reason log; they are not passes.',
    'BLOCKED means a required prerequisite failed. SKIPPED means an optional operation was not requested. CAPABILITY_LIMITED requires observed platform/device evidence. NOT_APPLICABLE is outside this increment and does not count as pending.',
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
    printf 'Increment 2 evidence: %s\n' "$OUT"
    exit 2
fi
if [[ ! -r /etc/os-release ]] || ! grep -q '^ID=arch$' /etc/os-release; then
    record FAIL host "Requires Arch Linux; detected non-Arch OS" "grep -q '^ID=arch$' /etc/os-release" "1" "environment.txt"
    write_report
    printf 'Increment 2 evidence: %s\n' "$OUT"
    exit 2
fi
record PASS host "Arch Linux x86_64 detected" "uname -s; uname -m; grep '^ID=' /etc/os-release" "0" "environment.txt"

if [[ "$M1_TRIANGLE_REQUESTED" != "0" && "$M1_TRIANGLE_REQUESTED" != "1" ]]; then
    record FAIL m1-regression-option "MENGINE_RUN_M1_TRIANGLE must be 0 or 1; received '$M1_TRIANGLE_REQUESTED'" "test MENGINE_RUN_M1_TRIANGLE in {0,1}" "1" "environment.txt"
    M1_TRIANGLE_REQUESTED=0
fi
if run_logged "$OUT/m1-triangle-gate-tests.log" bash "$ROOT/tests/scripts/test_m1_triangle_gate.sh"; then
    record PASS m1-triangle-gate-tests "M1 interactive regression gate correctly distinguishes unrequested, blocked, capability-limited and runnable states"
else
    rc=$?; record FAIL m1-triangle-gate-tests "M1 regression gate tests failed with exit $rc"
fi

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
if command -v spirv-val >/dev/null 2>&1; then record PASS spirv-val "SPIR-V validator available (availability only; shader-tool work is not part of Increment 2)" "command -v spirv-val" "0" "environment.txt"; else record NOT_APPLICABLE spirv-val "Optional SPIR-V validation tool is unavailable; shader-tool validation belongs to a later increment" "command -v spirv-val" "1" "environment.txt"; fi
if command -v vulkaninfo >/dev/null 2>&1; then
    if run_logged "$OUT/vulkaninfo-summary.log" timeout 60s vulkaninfo --summary; then record PASS vulkaninfo "vulkaninfo --summary completed"; else rc=$?; record FAIL vulkaninfo "vulkaninfo failed or timed out (exit $rc)"; fi
else
    record_not_launched BLOCKED vulkaninfo "Required system Vulkan diagnostic tool is unavailable; vulkaninfo --summary was not launched" "vulkaninfo-summary.log"
fi

find /usr/share/vulkan/icd.d -maxdepth 1 -type f -name '*.json' -print 2>/dev/null | sort > "$OUT/icd-manifests.txt"
find /usr/share/vulkan/explicit_layer.d -maxdepth 1 -type f -name '*.json' -print 2>/dev/null | sort > "$OUT/validation-layer-manifests.txt"
if [[ -s "$OUT/icd-manifests.txt" ]]; then record PASS icd-manifests "ICD manifests found; see icd-manifests.txt" "find /usr/share/vulkan/icd.d -maxdepth 1 -type f -name '*.json'" "0" "icd-manifests.txt"; else record FAIL icd-manifests "No standard Vulkan ICD manifest found" "find /usr/share/vulkan/icd.d -maxdepth 1 -type f -name '*.json'" "1" "icd-manifests.txt"; fi
if grep -R -q 'VK_LAYER_KHRONOS_validation' /usr/share/vulkan/explicit_layer.d 2>/dev/null; then record PASS validation-layer "Khronos validation layer manifest found" "grep -R VK_LAYER_KHRONOS_validation /usr/share/vulkan/explicit_layer.d" "0" "validation-layer-manifests.txt"; else record CAPABILITY_LIMITED validation-layer "Khronos validation layer manifest is absent; validation cannot be exercised on this host" "grep -R VK_LAYER_KHRONOS_validation /usr/share/vulkan/explicit_layer.d" "1" "validation-layer-manifests.txt"; fi
if [[ -d /dev/dri ]]; then ls -l /dev/dri > "$OUT/drm-permissions.txt" 2>&1; record PASS drm "DRM nodes listed; see drm-permissions.txt" "ls -l /dev/dri" "0" "drm-permissions.txt"; else record CAPABILITY_LIMITED drm "No /dev/dri nodes are present; physical DRM-device verification is unavailable (software Vulkan may still be available)" "test -d /dev/dri" "1" "drm-permissions.txt"; fi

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
        record_not_launched BLOCKED "$name-build" "Configure failed; build command was not launched" "$name-build-verbose.log"
        record_not_launched BLOCKED "$name-ctest" "Configure failed; CTest was not launched" "$name-ctest.log"
        record_not_launched BLOCKED "$name-install" "Configure failed; install was not launched" "$name-install.log"
        record_not_launched BLOCKED "$name-consumer-static" "Configure failed; SDK install and static consumer were not reached" "$name-consumer-static-configure.log"
        record_not_launched BLOCKED "$name-consumer-shared" "Configure failed; SDK install and shared consumer were not reached" "$name-consumer-shared-configure.log"
        continue
    fi
    if run_logged "$OUT/$name-build-verbose.log" cmake --build "$build" --verbose -j2; then
        record PASS "$name-build" "Static/shared SDK and graphics targets compiled and linked"
    else
        rc=$?
        record FAIL "$name-build" "Build failed with exit $rc; see $name-build-verbose.log"
        record_not_launched BLOCKED "$name-ctest" "Build failed; CTest was not launched" "$name-ctest.log"
        record_not_launched BLOCKED "$name-install" "Build failed; SDK install was not launched" "$name-install.log"
        record_not_launched BLOCKED "$name-consumer-static" "Build failed; static consumer was not reached" "$name-consumer-static-configure.log"
        record_not_launched BLOCKED "$name-consumer-shared" "Build failed; shared consumer was not reached" "$name-consumer-shared-configure.log"
        continue
    fi
    if run_logged "$OUT/$name-ctest.log" ctest --test-dir "$build" --output-on-failure --timeout 180 --output-junit "$OUT/$name-ctest.xml"; then
        ctest_command="$LAST_COMMAND"
        ctest_exit="$LAST_EXIT_CODE"
        ctest_log="$LAST_LOG"
        record PASS "$name-ctest" "CTest process completed; per-test outcomes are recorded in JUnit XML"
        if [[ -s "$OUT/$name-ctest.xml" ]]; then
            if run_logged "$OUT/$name-ctest-skip-count.log" python3 -c \
                'import sys,xml.etree.ElementTree as ET; root=ET.parse(sys.argv[1]).getroot(); cases=root.findall(".//testcase"); print(sum(1 for case in cases if case.find("skipped") is not None))' \
                "$OUT/$name-ctest.xml"; then
                skipped_count="$(python3 -c 'import sys,xml.etree.ElementTree as ET; r=ET.parse(sys.argv[1]).getroot(); print(sum(1 for t in r.findall(".//testcase") if t.find("skipped") is not None))' "$OUT/$name-ctest.xml")"
                record PASS "$name-ctest-junit-parse" "Parsed JUnit XML; skipped test cases counted separately"
                if ((skipped_count > 0)); then
                    record SKIPPED "$name-ctest-skipped-tests" "$skipped_count CTest test(s) were skipped; they are not counted as passed" "$ctest_command" "$ctest_exit" "$name-ctest.xml"
                fi
            else
                rc=$?
                record FAIL "$name-ctest-report" "CTest ran but JUnit XML could not be parsed (exit $rc)"
            fi
        else
            record FAIL "$name-ctest-report" "CTest ran but did not produce the requested JUnit XML"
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
                    record_not_launched BLOCKED "$name-consumer-$kind-run" "Consumer build failed; run command was not launched" "$name-consumer-$kind-run.log"
                fi
            else
                rc=$?; record FAIL "$name-consumer-$kind-configure" "Consumer configure failed with exit $rc"
                record_not_launched BLOCKED "$name-consumer-$kind-build" "Consumer configure failed; build command was not launched" "$name-consumer-$kind-build.log"
                record_not_launched BLOCKED "$name-consumer-$kind-run" "Consumer configure failed; run command was not launched" "$name-consumer-$kind-run.log"
            fi
        done
    else
        rc=$?; record FAIL "$name-install" "Install failed with exit $rc"
        for kind in static shared; do
            record_not_launched BLOCKED "$name-consumer-$kind" "SDK installation failed; consumer configure was not launched" "$name-consumer-$kind-configure.log"
        done
    fi
done

GPU_REPORT="$OUT/gpu-capabilities-headless.json"
GPU_TOOL="$OUT/build/gcc-debug/mengine_gpu_report"
if [[ -x "$GPU_TOOL" ]]; then
    if run_logged "$OUT/gpu-report-headless.log" timeout 120s "$GPU_TOOL" --headless --gpu integrated --output "$GPU_REPORT"; then
        record PASS gpu-report-headless-run "Headless capability report command completed"
        if run_logged "$OUT/gpu-report-headless-validate.log" python3 "$ROOT/tests/validate_vulkan_capability_report.py" "$GPU_REPORT"; then
            record PASS gpu-report-headless-json "Headless capability JSON passed schema validation; no presentation support is inferred"
        else
            rc=$?; record FAIL gpu-report-headless-json "Generated JSON validation failed with exit $rc"
        fi
    else
        rc=$?
        if [[ $rc -eq 77 ]]; then record CAPABILITY_LIMITED gpu-report-headless-run "No physical Vulkan device was enumerated; tool log/report preserved"
        elif [[ $rc -eq 124 || $rc -eq 137 ]]; then record FAIL gpu-report-headless-run "Runtime timed out with exit $rc; partial log/report preserved"
        else record FAIL gpu-report-headless-run "Tool failed with exit $rc; see gpu-report-headless.log"; fi
    fi
else
    record_not_launched BLOCKED gpu-report-headless "GCC Debug did not produce mengine_gpu_report; headless report was not launched" "gpu-report-headless.log"
fi

DISPLAY_CONFIGURED=0
[[ -n "${WAYLAND_DISPLAY:-}${DISPLAY:-}${SDL_VIDEODRIVER:-}" ]] && DISPLAY_CONFIGURED=1
if [[ ! -x "$GPU_TOOL" ]]; then
    record_not_launched BLOCKED gpu-report-surface "GPU report executable was not built; SDL surface/swapchain smoke was not launched" "gpu-report-surface.log"
elif (( ! DISPLAY_CONFIGURED )); then
    record_not_launched CAPABILITY_LIMITED gpu-report-surface "No display/video driver environment configured; SDL surface capability cannot be exercised on this session" "gpu-report-surface.log"
else
    SURFACE_REPORT="$OUT/gpu-capabilities-surface.json"
    if run_logged "$OUT/gpu-report-surface.log" timeout 120s "$GPU_TOOL" --gpu integrated --output "$SURFACE_REPORT"; then
        record PASS gpu-report-surface-run "SDL-backed Vulkan capability-report command completed"
        if run_logged "$OUT/gpu-report-surface-validate.log" python3 "$ROOT/tests/validate_vulkan_capability_report.py" "$SURFACE_REPORT"; then
            record PASS gpu-report-surface-json "Surface capability JSON passed schema validation"
            if run_logged "$OUT/gpu-report-surface-status.log" python3 -c \
                'import json,sys; print(json.load(open(sys.argv[1], encoding="utf-8"))["presentation_swapchain_smoke"]["status"])' \
                "$SURFACE_REPORT"; then
                smoke_status="$(python3 -c 'import json,sys; print(json.load(open(sys.argv[1], encoding="utf-8"))["presentation_swapchain_smoke"]["status"])' "$SURFACE_REPORT")"
                case "$smoke_status" in
                    created_and_destroyed) record PASS gpu-report-surface-swapchain "Real Vulkan swapchain was created, queried and destroyed" ;;
                    capability_limited) record CAPABILITY_LIMITED gpu-report-surface-swapchain "Actual SDL drawable/platform capability prevented swapchain smoke" ;;
                    failed) record FAIL gpu-report-surface-swapchain "Vulkan swapchain smoke failed; inspect JSON error and console log" ;;
                    not_requested) record BLOCKED gpu-report-surface-swapchain "Surface report did not request a swapchain; inspect report generation mode" ;;
                    *) record FAIL gpu-report-surface-swapchain "Unexpected swapchain smoke status: $smoke_status" ;;
                esac
            else
                rc=$?; record FAIL gpu-report-surface-status "Unable to read swapchain status from generated report (exit $rc)"
            fi
        else
            rc=$?; record FAIL gpu-report-surface-json "Surface report JSON validation failed with exit $rc"
        fi
    else
        rc=$?
        if [[ $rc -eq 77 && -s "$SURFACE_REPORT" ]] && grep -q 'capability_limited' "$SURFACE_REPORT"; then
            record CAPABILITY_LIMITED gpu-report-surface-run "Surface path reported a capability limitation; see JSON/log"
        elif [[ $rc -eq 124 || $rc -eq 137 ]]; then
            record FAIL gpu-report-surface-run "Surface report timed out with exit $rc; partial output preserved"
        else
            record FAIL gpu-report-surface-run "SDL/Vulkan surface or swapchain smoke failed with exit $rc"
        fi
    fi
fi

TRIANGLE="$OUT/build/gcc-debug/mengine_triangle"
# This gate is unit-tested independently so a requested regression cannot be
# silently reported as an optional skip when its executable was not built.
source "$ROOT/scripts/lib/mengine_m1_triangle_gate.sh"
M1_GATE_STATUS="$(mengine_m1_triangle_gate "$M1_TRIANGLE_REQUESTED" "$TRIANGLE" "$DISPLAY_CONFIGURED")"
case "$M1_GATE_STATUS" in
    SKIPPED)
        record_not_launched SKIPPED m1-direct-triangle "Optional M1 direct-renderer regression was not requested (MENGINE_RUN_M1_TRIANGLE=0)" "m1-direct-triangle-not-launched.log"
        ;;
    BLOCKED)
        record_not_launched BLOCKED m1-direct-triangle "M1 direct-renderer regression was requested, but the GCC Debug triangle executable was not produced; inspect gcc-debug-build-verbose.log" "m1-direct-triangle-not-launched.log"
        ;;
    CAPABILITY_LIMITED)
        record_not_launched CAPABILITY_LIMITED m1-direct-triangle "M1 direct-renderer regression was requested and built, but no display/video backend is configured" "m1-direct-triangle-not-launched.log"
        ;;
    RUN)
        if run_logged "$OUT/m1-direct-triangle-interactive.log" timeout 600s "$TRIANGLE" --gpu integrated; then
            record PASS m1-direct-triangle "Interactive M1 direct triangle was closed normally"
        else rc=$?; record FAIL m1-direct-triangle "Interactive M1 triangle exited/timed out with code $rc"; fi
        ;;
esac

write_report
printf 'Increment 2 evidence: %s\nPASS=%s FAIL=%s BLOCKED=%s SKIPPED=%s CAPABILITY_LIMITED=%s NOT_APPLICABLE=%s TOTAL_PENDING=%s\n' \
    "$OUT" "$passed" "$failed" "$blocked" "$skipped" "$capability_limited" "$not_applicable" "$pending"
if ((failed)); then exit 1; fi
if ((pending)); then exit 3; fi
exit 0
