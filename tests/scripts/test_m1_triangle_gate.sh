#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
# shellcheck source=../../scripts/lib/mengine_m1_triangle_gate.sh
source "$ROOT/scripts/lib/mengine_m1_triangle_gate.sh"

TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT
TRIANGLE="$TMP_DIR/mengine_triangle"
printf '#!/usr/bin/env sh\nexit 0\n' > "$TRIANGLE"
chmod +x "$TRIANGLE"

assert_status() {
    local expected="$1" actual="$2" label="$3"
    if [[ "$actual" != "$expected" ]]; then
        printf 'FAIL: %s expected=%s actual=%s\n' "$label" "$expected" "$actual" >&2
        exit 1
    fi
    printf 'PASS: %s -> %s\n' "$label" "$actual"
}

assert_status SKIPPED "$(mengine_m1_triangle_gate 0 "$TRIANGLE" 1)" 'optional regression not requested'
assert_status BLOCKED "$(mengine_m1_triangle_gate 1 "$TMP_DIR/missing" 1)" 'requested but executable was not built'
assert_status CAPABILITY_LIMITED "$(mengine_m1_triangle_gate 1 "$TRIANGLE" 0)" 'requested but no display is available'
assert_status RUN "$(mengine_m1_triangle_gate 1 "$TRIANGLE" 1)" 'requested executable and display are available'
