# ADR-022: Dependency-independent SDK verification

Status: Accepted for development evidence only.

When SDL3/Vulkan SDKs are unavailable, the core SDK can be configured with `MENGINE_BUILD_GRAPHICS=OFF` to verify C++ API, static/shared packaging and external consumers. This does not qualify the graphics backend and cannot satisfy M1 runtime acceptance. The graphics-enabled target remains a separate mandatory gate.
