#!/usr/bin/env bash
# M2 Increment 2 verification on Arch Linux x86-64.
# No sudo, package installation, driver mutation, or system configuration writes.
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ARCHIVE_ROOT="$ROOT/artifacts/m2/archlinux"
RUN_ID="$(date -u +%Y%m%dT%H%M%SZ)-$$"
HOST_PRETTY_NAME="$(. /etc/os-release 2>/dev/null; echo "${PRETTY_NAME:-unknown}")"
HOST_ARCH="$(uname -m)"
OUT="$ARCHIVE_ROOT/$RUN_ID"
mkdir -p "$OUT"

passed=0
failed=0
skipped=0
: > "$OUT/results.tsv"

record() {
    local status="$1" name="$2" detail="$3"
    printf '%s\t%s\t%s\n' "$status" "$name" "$detail" >> "$OUT/results.tsv"
    case "$status" in
        PASS) passed=$((passed + 1)) ;;
        FAIL) failed=$((failed + 1)) ;;
        SKIPPED|PENDING) skipped=$((skipped + 1)) ;;
    esac
}

run_logged() {
    local log="$1"; shift
    {
        printf '$'
        printf ' %q' "$@"
        printf '\n'
    } > "$log"
    "$@" >> "$log" 2>&1
    local rc=$?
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
        echo "WAYLAND_DISPLAY: ${WAYLAND_DISPLAY:-unset}"
        echo "DISPLAY: ${DISPLAY:-unset}"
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
    # Keep the human and machine reports self-contained: every operation and
    # its exact detail is copied from results.tsv into REPORT.json and REPORT.md.
    python3 - "$OUT" "$RUN_ID" "$passed" "$failed" "$skipped" <<'PY'
import json, pathlib, platform, sys
out = pathlib.Path(sys.argv[1])
os_release = {}
try:
    for line in pathlib.Path("/etc/os-release").read_text(encoding="utf-8").splitlines():
        if "=" in line:
            key, value = line.split("=", 1)
            os_release[key] = value.strip().strip('"')
except OSError:
    pass
operations = []
results_path = out / "results.tsv"
if results_path.exists():
    for line in results_path.read_text(encoding="utf-8").splitlines():
        parts = line.split("\t", 2)
        if len(parts) == 3:
            operations.append({"status": parts[0], "name": parts[1], "detail": parts[2]})
failed = int(sys.argv[4])
skipped = int(sys.argv[5])
arch_guard_passed = os_release.get("ID") == "arch" and platform.system() == "Linux" and platform.machine() == "x86_64"
exit_code = 2 if not arch_guard_passed else (1 if failed else (3 if skipped else 0))
report = {
    "run_id": sys.argv[2],
    "host_os_id": os_release.get("ID", "unknown"),
    "host_os_name": os_release.get("PRETTY_NAME", platform.system()),
    "host_architecture": platform.machine(),
    "arch_guard_passed": arch_guard_passed,
    "scope": "M2 Increment 2 Vulkan backend and capability report",
    "passed_operations": int(sys.argv[3]),
    "failed_operations": failed,
    "skipped_or_pending": skipped,
    "overall": "FAIL" if failed else ("INCOMPLETE_SKIPPED_OR_PENDING" if skipped else "PASS"),
    "exit_code": exit_code,
    "operations": operations,
    "log_files": sorted(p.name for p in out.glob("*.log")),
    "results_file": "results.tsv",
}
(out / "REPORT.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
md = [
    "# MEngine M2 Increment 2 — Verification Report",
    "",
    f"- Run ID: {sys.argv[2]}",
    f"- Host: {report['host_os_name']} ({report['host_architecture']})",
    f"- Arch host guard: {'PASS' if report['arch_guard_passed'] else 'FAIL'}",
    f"- PASS operations: {sys.argv[3]}",
    f"- FAIL operations: {sys.argv[4]}",
    f"- SKIPPED/PENDING operations: {sys.argv[5]}",
    f"- Overall: {report['overall']}",
    f"- Script exit code: {exit_code}",
    "",
    "| Status | Operation | Detail |",
    "|---|---|---|",
]
for op in operations:
    detail = op["detail"].replace("|", "\\|")
    md.append(f"| {op['status']} | {op['name']} | {detail} |")
md += [
    "",
    "Individual command logs and CTest XML are retained in this run directory.",
    "Skipped operations are not passes. A run with skips is INCOMPLETE and exits 3 when there are no failures.",
    "A headless report does not establish presentation compatibility. A physical-device result requires actual loader/ICD enumeration.",
]
(out / "REPORT.md").write_text("\n".join(md) + "\n", encoding="utf-8")
PY
}

capture_environment
if [[ "$(uname -s)" != "Linux" || "$(uname -m)" != "x86_64" ]]; then
    record FAIL host "Requires Linux x86_64; found $(uname -s) $(uname -m)"
    write_report
    exit 2
fi
if [[ ! -r /etc/os-release ]] || ! grep -q '^ID=arch$' /etc/os-release; then
    record FAIL host "Requires Arch Linux; detected non-Arch OS"
    write_report
    exit 2
fi
record PASS host "Arch Linux x86_64 detected"

required=(cmake ninja gcc g++ clang clang++ python3 timeout)
missing=()
for item in "${required[@]}"; do command -v "$item" >/dev/null 2>&1 || missing+=("$item"); done
if ((${#missing[@]})); then
    record FAIL toolchain "Missing required tools: ${missing[*]}"
    write_report
    exit 1
fi
record PASS toolchain "GCC, Clang, CMake, Ninja and Python are available"

if ! pkg-config --exists sdl3; then record FAIL sdl3 "SDL3 pkg-config metadata missing"; else record PASS sdl3 "SDL3 $(pkg-config --modversion sdl3)"; fi
if ! pkg-config --exists vulkan; then record FAIL vulkan "Vulkan pkg-config metadata missing"; else record PASS vulkan "Vulkan $(pkg-config --modversion vulkan)"; fi
if [[ ! -r /usr/include/vulkan/vulkan.h ]]; then record FAIL vulkan-headers "Vulkan development header missing"; else record PASS vulkan-headers "Vulkan headers present"; fi
if ! ldconfig -p 2>/dev/null | grep -q 'libvulkan.so'; then record FAIL vulkan-loader "Vulkan loader shared library not found by ldconfig"; else record PASS vulkan-loader "Vulkan loader library found"; fi
if ! command -v glslc >/dev/null 2>&1 && ! command -v glslangValidator >/dev/null 2>&1; then record FAIL shader-tool "Neither glslc nor glslangValidator found"; else record PASS shader-tool "Shader compiler available"; fi
if command -v spirv-val >/dev/null 2>&1; then record PASS spirv-val "SPIR-V validator available"; else record SKIPPED spirv-val "SPIR-V validator unavailable; CMake will record the skip"; fi
if command -v vulkaninfo >/dev/null 2>&1; then
    if command -v timeout >/dev/null 2>&1; then
        if run_logged "$OUT/vulkaninfo-summary.log" timeout 60s vulkaninfo --summary; then record PASS vulkaninfo "vulkaninfo --summary completed"; else record FAIL vulkaninfo "See vulkaninfo-summary.log"; fi
    else
        if run_logged "$OUT/vulkaninfo-summary.log" vulkaninfo --summary; then record PASS vulkaninfo "vulkaninfo --summary completed"; else record FAIL vulkaninfo "See vulkaninfo-summary.log"; fi
    fi
else
    record SKIPPED vulkaninfo "vulkaninfo tool unavailable"
fi

# ICD and validation-layer discovery evidence; no manifest is selected or altered.
find /usr/share/vulkan/icd.d -maxdepth 1 -type f -name '*.json' -print 2>/dev/null | sort > "$OUT/icd-manifests.txt"
find /usr/share/vulkan/explicit_layer.d -maxdepth 1 -type f -name '*.json' -print 2>/dev/null | sort > "$OUT/validation-layer-manifests.txt"
if [[ -s "$OUT/icd-manifests.txt" ]]; then record PASS icd-manifests "ICD manifests found; contents preserved"; else record FAIL icd-manifests "No standard Vulkan ICD manifest found"; fi
if grep -R -q 'VK_LAYER_KHRONOS_validation' /usr/share/vulkan/explicit_layer.d 2>/dev/null; then record PASS validation-layer "Khronos validation layer manifest found"; else record SKIPPED validation-layer "Khronos validation layer manifest not found"; fi
if [[ -d /dev/dri ]]; then
    ls -l /dev/dri > "$OUT/drm-permissions.txt" 2>&1
    record PASS drm "DRM nodes listed; see drm-permissions.txt"
else
    record SKIPPED drm "No /dev/dri; software Vulkan may still be available"
fi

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
        record PASS "$name-configure" "Fresh graphics-enabled CMake configuration; compiler cache captured"
    else
        record FAIL "$name-configure" "See $name-configure.log"
        continue
    fi
    if run_logged "$OUT/$name-build-verbose.log" cmake --build "$build" --verbose -j2; then
        record PASS "$name-build" "Static/shared SDK, SDL3/Vulkan backend, GPU report and graphics tests compiled/linked"
    else
        record FAIL "$name-build" "See $name-build-verbose.log"
        continue
    fi
    if run_logged "$OUT/$name-ctest.log" ctest --test-dir "$build" --output-on-failure --timeout 180 --output-junit "$OUT/$name-ctest.xml"; then
        record PASS "$name-ctest" "All non-skipped CPU and available graphics runtime tests passed"
    else
        rc=$?
        record FAIL "$name-ctest" "CTest exit $rc; inspect test log and XML (skips remain separately reported)"
    fi

    prefix="$OUT/stage/$name"
    if run_logged "$OUT/$name-install.log" cmake --install "$build" --prefix "$prefix"; then
        record PASS "$name-install" "Graphics-enabled static/shared SDK installed to clean prefix"
        for kind in static shared; do
            if [[ "$kind" == static ]]; then consumer_src="$ROOT/examples/consumer-static"; else consumer_src="$ROOT/examples/consumer-shared"; fi
            cb="$OUT/consumers/$name-$kind"
            if run_logged "$OUT/$name-consumer-$kind-configure.log" cmake -S "$consumer_src" -B "$cb" -G Ninja \
                -DCMAKE_BUILD_TYPE="$config" -DCMAKE_CXX_COMPILER="$(command -v "$cxx")" -DCMAKE_PREFIX_PATH="$prefix"; then
                if run_logged "$OUT/$name-consumer-$kind-build.log" cmake --build "$cb" --verbose -j2 && \
                   run_logged "$OUT/$name-consumer-$kind-run.log" "$cb/consumer"; then
                    record PASS "$name-consumer-$kind" "Independent graphics-enabled installed SDK consumer built and ran"
                else record FAIL "$name-consumer-$kind" "Consumer build or run failed"; fi
            else record FAIL "$name-consumer-$kind" "Consumer configure failed"; fi
        done
    else record FAIL "$name-install" "Install failed; see log"; fi

done

# Runtime reports are generated by the real built executable, not by this script.
GPU_REPORT="$OUT/gpu-capabilities-headless.json"
GPU_TOOL="$OUT/build/gcc-debug/mengine_gpu_report"
if [[ -x "$GPU_TOOL" ]]; then
    if run_logged "$OUT/gpu-report-headless.log" timeout 120s "$GPU_TOOL" --headless --gpu integrated --output "$GPU_REPORT"; then
        if python3 "$ROOT/tests/validate_vulkan_capability_report.py" "$GPU_REPORT" > "$OUT/gpu-report-headless-validate.log" 2>&1; then
            record PASS gpu-report-headless "Actual headless Vulkan device report generated and parsed; presentation explicitly not requested"
        else record FAIL gpu-report-headless-json "Generated JSON failed validation"; fi
    else
        rc=$?
        if [[ $rc -eq 77 ]]; then record SKIPPED gpu-report-headless "No physical Vulkan device enumerated; report/log preserved"
        elif [[ $rc -eq 124 || $rc -eq 137 ]]; then record FAIL gpu-report-headless "Runtime timed out (exit $rc); partial log/report preserved"
        else record FAIL gpu-report-headless "Tool exit $rc; see log and any generated JSON"; fi
        if [[ -s "$GPU_REPORT" ]]; then python3 "$ROOT/tests/validate_vulkan_capability_report.py" "$GPU_REPORT" > "$OUT/gpu-report-headless-validate.log" 2>&1 || true; fi
    fi
else record FAIL gpu-report-headless "GPU report executable missing from GCC Debug build"; fi

if [[ -n "${WAYLAND_DISPLAY:-}${DISPLAY:-}" && -x "$GPU_TOOL" ]]; then
    SURFACE_REPORT="$OUT/gpu-capabilities-surface.json"
    if run_logged "$OUT/gpu-report-surface.log" timeout 120s "$GPU_TOOL" --gpu integrated --output "$SURFACE_REPORT"; then
        if python3 "$ROOT/tests/validate_vulkan_capability_report.py" "$SURFACE_REPORT" > "$OUT/gpu-report-surface-validate.log" 2>&1; then
            smoke_status="$(python3 -c 'import json,sys; print(json.load(open(sys.argv[1], encoding="utf-8"))["presentation_swapchain_smoke"]["status"])' "$SURFACE_REPORT")"
            case "$smoke_status" in
                created_and_destroyed) record PASS gpu-report-surface "SDL3 surface, compatible queues and real swapchain create/query/destroy smoke succeeded" ;;
                capability_limited) record SKIPPED gpu-report-surface "SDL drawable extent prevented swapchain smoke; see report explanation" ;;
                failed) record FAIL gpu-report-surface "Vulkan swapchain smoke failed; inspect JSON error and console log" ;;
                *) record FAIL gpu-report-surface "Unexpected swapchain smoke status: $smoke_status" ;;
            esac
        else record FAIL gpu-report-surface-json "Surface report JSON invalid"; fi
    else
        rc=$?
        if [[ $rc -eq 77 ]]; then
            if [[ -s "$SURFACE_REPORT" ]]; then
                python3 "$ROOT/tests/validate_vulkan_capability_report.py" "$SURFACE_REPORT" > "$OUT/gpu-report-surface-validate.log" 2>&1 || true
            fi
            record SKIPPED gpu-report-surface "SDL3 display surface unavailable or drawable extent capability-limited; report/log preserved"
        elif [[ $rc -eq 124 || $rc -eq 137 ]]; then record FAIL gpu-report-surface "Runtime timed out (exit $rc); partial log/report preserved"
        else record FAIL gpu-report-surface "Surface/device selection or swapchain smoke failed with exit $rc"; fi
    fi
else record SKIPPED gpu-report-surface "No display variables or GPU report executable"; fi

# The accepted M1 triangle remains the direct-renderer regression path. It is
# interactive by design; run only when the user explicitly opts in so the
# verifier never hangs waiting for a window to be closed.
TRIANGLE="$OUT/build/gcc-debug/mengine_triangle"
if [[ "${MENGINE_RUN_M1_TRIANGLE:-0}" == "1" && -x "$TRIANGLE" && -n "${WAYLAND_DISPLAY:-}${DISPLAY:-}" ]]; then
    if run_logged "$OUT/m1-direct-triangle-interactive.log" timeout 600s "$TRIANGLE" --gpu integrated; then
        record PASS m1-direct-triangle "Interactive M1 direct triangle was closed normally; see console log"
    else
        rc=$?
        record FAIL m1-direct-triangle "Interactive M1 triangle exited/timed out with code $rc; see log"
    fi
else
    record SKIPPED m1-direct-triangle "Set MENGINE_RUN_M1_TRIANGLE=1 in a graphical session to run the interactive M1 regression"
fi

write_report
printf 'Increment 2 evidence: %s\nPASS=%s FAIL=%s SKIPPED/PENDING=%s\n' "$OUT" "$passed" "$failed" "$skipped"
if ((failed)); then exit 1; fi
# A run with skipped/pending requirements is not a fully successful run.
# Exit 3 is distinct from operation failure (1) and host guard failure (2).
if ((skipped)); then exit 3; fi
exit 0
