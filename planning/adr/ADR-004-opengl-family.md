# ADR-004: Separate desktop OpenGL, GLES and WebGL2 backends

**Status:** Proposed — Phase 0.1 revision  
**Date:** 2026-12-21

## Context

Desktop OpenGL 4.6, OpenGL ES 3.x and WebGL2 are related but not interchangeable. WebGL2 is browser-managed and has a restricted ES 3.0-like feature set. GLES compute requires 3.1+, while WebGL2 does not expose compute shader support.

## Decision

Build separate CMake/runtime implementations: `rhi_opengl` for desktop GL 4.6 Core, `rhi_gles` for Android ES 3.0 baseline with optional 3.1/3.2, and `rhi_webgl2` for browser WebGL2/GLSL ES 3.00. Each owns lifecycle, loader/context setup, capabilities, shader target, sync translation and conformance suite.

## Consequences

Renderer path and project requirements are checked against exact backend capabilities. The backend matrix is authoritative. Desktop GL 4.6 is not silently treated as an Android or browser baseline.
