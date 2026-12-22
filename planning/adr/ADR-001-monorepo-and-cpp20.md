# ADR-001: Modular monorepo and C++20 baseline

**Status:** Proposed  
**Decision:** Keep engine, editor, runtime apps, tools, tests, bindings and examples in one modular repository. Use C++20 as the baseline and selectively use C++23 behind tested compiler support.

**Context:** The SDK, editor, and runtime must share source and versioned APIs. A monorepo simplifies atomic changes to serialized formats, ABI, renderer and editor integration.

**Alternatives:** Separate repositories (more release/version coordination); C++23-only (toolchain portability risk); C++17 (misses useful baseline facilities).

**Consequences:** Strict module dependency rules and optional target composition are required. C++ modules are not a required first-release technology. Public headers remain stable and installed separately from private headers.
