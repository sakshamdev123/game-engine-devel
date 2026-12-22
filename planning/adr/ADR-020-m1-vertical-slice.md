# ADR-020: M1 is a proven SDL3/Vulkan + installed SDK vertical slice

**Status:** Proposed — Phase 0.1  
**Date:** 2026-12-21

## Context

A CMake configure/build does not prove that the application lifecycle, platform integration, graphics synchronization, library installation or SDK consumer contract works.

## Decision

M1 must open an SDL3 window, process input, initialize Vulkan, render a triangle, resize/recreate presentation resources, log diagnostics, clean up GPU resources without relevant validation errors, pass unit/integration tests, build both monolithic static/shared SDKs and build/run independent external consumers against each installed SDK variant using GCC and Clang qualification.

## Consequences

M1 has a strict runtime and package acceptance gate. Headless/software Vulkan CI is supplemental; at least one real Linux Vulkan hardware acceptance run is required before M1 is declared complete.
