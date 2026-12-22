# ADR-002: SDL3 as initial cross-platform platform adapter

**Status:** Proposed  
**Decision:** Use SDL3 behind MEngine-owned platform interfaces for window, input events, controllers, displays and lifecycle; retain the option of a GLFW adapter for minimal desktop examples.

**Context:** Required targets include Windows/Linux, Android and Emscripten. GLFW is a strong native desktop window/context/input library but is not a single unified answer for the full mobile/browser target list. SDL3 documents support for desktop, Android and Emscripten and is zlib-licensed.

**Alternatives:** GLFW-only (requires other platform paths); Qt (large editor dependency and separate runtime concern); custom OS windowing from day one (large maintenance cost).

**Consequences:** Engine code depends on `PlatformWindow`/`SurfaceProvider`, never SDL types. Do not use SDL's GPU API as the MEngine RHI. Validate SDL3 version and lifecycle behaviour on each target.
