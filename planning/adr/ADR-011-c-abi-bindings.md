# ADR-011: Versioned C ABI as the external language interoperability boundary

**Status:** Proposed — Phase 0.1 revision  
**Date:** 2026-12-21

## Context

C++ ABI varies across compilers, standard libraries, runtimes, build flags and versions. Language bindings require opaque handles, fixed layouts, explicit ownership and predictable errors.

## Decision

Provide a stable, versioned C ABI for external language consumers. It exposes opaque handles, fixed-width POD structures with version/size fields, UTF-8 strings, explicit ownership/release, result codes and callbacks/userdata. No STL, exceptions or internal class layout cross this ABI. Python, Rust, C#, Java/Kotlin and JS/TS consume it. Engine-hosted Lua uses an internal C++ bridge; optional standalone Lua integration may consume the C ABI.

C++ remains the primary ergonomic API, but binary compatibility is promised only for a declared compiler/toolchain tuple and engine compatibility window. No cross-GCC/Clang/MSVC C++ ABI guarantee is made.

## Consequences

Every binding must test ownership, stale handles, callbacks, thread affinity, errors and disposal. A C ABI major change requires explicit versioning/migration. Bindings are not called fully supported until independent examples and automated tests pass.
