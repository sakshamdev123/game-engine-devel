#!/usr/bin/env bash
# Classifies the opt-in interactive M1 regression gate without launching it.
# Arguments: requested(0|1), triangle executable path, display-configured(0|1).
mengine_m1_triangle_gate() {
    local requested="${1:-0}"
    local triangle_executable="${2:-}"
    local display_configured="${3:-0}"

    if [[ "$requested" != "1" ]]; then
        printf '%s\n' 'SKIPPED'
    elif [[ ! -x "$triangle_executable" ]]; then
        printf '%s\n' 'BLOCKED'
    elif [[ "$display_configured" != "1" ]]; then
        printf '%s\n' 'CAPABILITY_LIMITED'
    else
        printf '%s\n' 'RUN'
    fi
}
