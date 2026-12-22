#!/usr/bin/env bash
# Verify M2 Increment 1 (portable CPU-only RHI contracts) on Arch Linux.
# No sudo, package installation, driver changes, or system configuration writes.
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ARCHIVE_ROOT="$ROOT/artifacts/m2/archlinux"
RUN_ID="$(date -u +%Y%m%dT%H%M%SZ)-$$"
OUT="$ARCHIVE_ROOT/$RUN_ID"
mkdir -p "$OUT"

failures=0
passed=0
skipped=0

record() {
    local status="$1" name="$2" detail="$3"
    printf '%s\t%s\t%s\n' "$status" "$name" "$detail" >> "$OUT/results.tsv"
    case "$status" in
        PASS) passed=$((passed + 1)) ;;
        FAIL) failures=$((failures + 1)) ;;
        SKIPPED|PENDING) skipped=$((skipped + 1)) ;;
    esac
}

run_logged() {
    local log="$1"; shift
    printf '$' > "$log"
    printf ' %q' "$@" >> "$log"
    printf '\n' >> "$log"
    "$@" >> "$log" 2>&1
    local rc=$?
    printf '\nEXIT_CODE=%s\n' "$rc" >> "$log"
    return "$rc"
}

cat > "$OUT/environment.txt" <<ENV
Run ID: $RUN_ID
Date UTC: $(date -u --iso-8601=seconds)
Operating system: $(. /etc/os-release 2>/dev/null; printf '%s %s' "${PRETTY_NAME:-unknown}" "${ID:-unknown}")
Kernel: $(uname -srmo)
Architecture: $(uname -m)
GCC: $(gcc --version 2>/dev/null | head -n1 || echo unavailable)
G++: $(g++ --version 2>/dev/null | head -n1 || echo unavailable)
Clang: $(clang --version 2>/dev/null | head -n1 || echo unavailable)
Clang++: $(clang++ --version 2>/dev/null | head -n1 || echo unavailable)
CMake: $(cmake --version 2>/dev/null | head -n1 || echo unavailable)
Ninja: $(ninja --version 2>/dev/null || echo unavailable)
SDL3 pkg-config: $(pkg-config --modversion sdl3 2>&1 || true)
Vulkan pkg-config: $(pkg-config --modversion vulkan 2>&1 || true)
Vulkan header: $(test -f /usr/include/vulkan/vulkan.h && echo present || echo absent)
Shader compiler: $(command -v glslangValidator || command -v glslc || echo unavailable)
DRM devices: $(ls /dev/dri 2>/dev/null | tr '\n' ' ' || echo unavailable)
Graphics scope: not built by Increment 1; this workflow validates portable CPU-only contracts.
ENV

: > "$OUT/results.tsv"

if [[ "$(uname -s)" != "Linux" || "$(uname -m)" != "x86_64" ]]; then
    record FAIL host "Requires Linux x86_64; found $(uname -s) $(uname -m)"
    printf 'Host guard failed. No build was attempted.\n' > "$OUT/REPORT.md"
    exit 2
fi

if [[ ! -r /etc/os-release ]] || ! grep -q '^ID=arch$' /etc/os-release; then
    record FAIL host "Requires Arch Linux; detected OS does not identify as ID=arch"
    cat > "$OUT/REPORT.md" <<REPORT
# M2 Increment 1 Arch Verification

**Result: HOST GUARD FAILED.** This script was executed on $(. /etc/os-release 2>/dev/null; echo "${PRETTY_NAME:-unknown}"). It performs no build outside Arch Linux x86_64. No results in this run are Arch verification.

Evidence: \`environment.txt\`, \`results.tsv\`.
REPORT
    exit 2
fi
record PASS host "Arch Linux x86_64 detected"

required_tools=(cmake ninja gcc g++ clang clang++ ctest)
missing=()
for tool in "${required_tools[@]}"; do
    if ! command -v "$tool" >/dev/null 2>&1; then missing+=("$tool"); fi
done
if ((${#missing[@]})); then
    record FAIL tools "Missing required tools: ${missing[*]}"
    printf '# M2 Increment 1 Arch Verification\n\nRequired tools missing: %s\n' "${missing[*]}" > "$OUT/REPORT.md"
    exit 1
fi
record PASS tools "CMake, Ninja, GCC/G++, Clang/Clang++ and CTest found"

compiler_matrix=(
    "gcc-debug|gcc|g++|Debug"
    "gcc-release|gcc|g++|Release"
    "clang-debug|clang|clang++|Debug"
    "clang-release|clang|clang++|Release"
)

for spec in "${compiler_matrix[@]}"; do
    IFS='|' read -r name cc cxx config <<< "$spec"
    build="$OUT/build/$name"
    mkdir -p "$OUT/build"
    if run_logged "$OUT/$name-configure.log" cmake -S "$ROOT" -B "$build" -G Ninja \
        -DCMAKE_BUILD_TYPE="$config" -DCMAKE_C_COMPILER="$(command -v "$cc")" \
        -DCMAKE_CXX_COMPILER="$(command -v "$cxx")" \
        -DMENGINE_BUILD_GRAPHICS=OFF -DMENGINE_BUILD_TESTS=ON -DMENGINE_BUILD_SHARED=ON; then
        record PASS "$name-configure" "Fresh core-only CMake configuration; compiler identity in CMakeCache.txt"
    else
        record FAIL "$name-configure" "See $name-configure.log"
        continue
    fi
    grep -E '^CMAKE_(C|CXX)_COMPILER:' "$build/CMakeCache.txt" > "$OUT/$name-compiler-cache.txt" || true

    if run_logged "$OUT/$name-build.log" cmake --build "$build" --verbose -j2; then
        record PASS "$name-build" "Static/shared SDK and RHI header/test targets compiled"
    else
        record FAIL "$name-build" "See $name-build.log"
        continue
    fi

    if run_logged "$OUT/$name-ctest.log" ctest --test-dir "$build" --output-on-failure \
        --timeout 120 --output-junit "$OUT/$name-ctest.xml"; then
        record PASS "$name-ctest" "CPU/C ABI/GPU-policy/RHI contract tests passed"
    else
        record FAIL "$name-ctest" "See $name-ctest.log and $name-ctest.xml"
        continue
    fi

    prefix="$OUT/stage/$name"
    if run_logged "$OUT/$name-install.log" cmake --install "$build" --prefix "$prefix"; then
        record PASS "$name-install" "Static/shared SDK installed to clean prefix"
    else
        record FAIL "$name-install" "See $name-install.log"
        continue
    fi

    for kind in static shared; do
        consumer_build="$OUT/consumers/$name-$kind"
        if [[ "$kind" == static ]]; then consumer_src="$ROOT/examples/consumer-static"; else consumer_src="$ROOT/examples/consumer-shared"; fi
        if run_logged "$OUT/$name-consumer-$kind-configure.log" cmake -S "$consumer_src" -B "$consumer_build" -G Ninja \
            -DCMAKE_BUILD_TYPE="$config" -DCMAKE_CXX_COMPILER="$(command -v "$cxx")" \
            -DCMAKE_PREFIX_PATH="$prefix"; then
            if run_logged "$OUT/$name-consumer-$kind-build.log" cmake --build "$consumer_build" --verbose -j2; then
                if run_logged "$OUT/$name-consumer-$kind-run.log" "$consumer_build/consumer"; then
                    record PASS "$name-consumer-$kind" "Independent installed SDK consumer built and ran"
                else
                    record FAIL "$name-consumer-$kind" "Consumer execution failed; see run log"
                fi
            else
                record FAIL "$name-consumer-$kind" "Consumer build failed; see build log"
            fi
        else
            record FAIL "$name-consumer-$kind" "Consumer configure failed; see configure log"
        fi
    done
done

cat > "$OUT/REPORT.md" <<REPORT
# M2 Increment 1 Arch Verification Report

- Run: \`$RUN_ID\`
- Host: Arch Linux x86_64 (the script host guard passed)
- Scope: portable RHI CPU-only contracts; graphics is intentionally disabled for this increment.
- PASS records: $passed
- FAIL records: $failures
- SKIPPED/PENDING records: $skipped

See \`results.tsv\`, exact command logs, \`CMakeCache\` compiler identity extracts, CTest XML, installation logs and independent consumer logs.

SDL3/Vulkan availability is recorded in \`environment.txt\`. No graphics renderer, shader or GPU test is claimed by this increment-specific script. Those are run by later M2 graphics verification steps after their source increments exist.

A PASS applies only to the named operation. Any FAIL prevents the complete Increment 1 matrix from being considered passed.
REPORT

printf '{\n  "run_id": "%s",\n  "host": "Arch Linux x86_64",\n  "scope": "M2 Increment 1 CPU-only RHI contracts",\n  "passed_operations": %s,\n  "failed_operations": %s,\n  "skipped_or_pending": %s,\n  "overall": "%s"\n}\n' \
    "$RUN_ID" "$passed" "$failures" "$skipped" "$([[ $failures -eq 0 ]] && echo PASS || echo FAIL)" > "$OUT/REPORT.json"

printf 'Evidence directory: %s\nPASS=%s FAIL=%s SKIPPED/PENDING=%s\n' "$OUT" "$passed" "$failures" "$skipped"
if ((failures > 0)); then exit 1; fi
