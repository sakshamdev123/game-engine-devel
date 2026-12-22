# ADR-018: Consistent language-binding routes

**Status:** Proposed — Phase 0.1  
**Date:** 2026-12-21

## Decision

All external language bindings consume the versioned C ABI. Engine-hosted Lua uses an internal C++ bridge over validated handles; an optional external Lua module can consume C ABI. Each binding has an independent sample and CI tests for errors, resource lifetime, callbacks and threading before being labelled supported.
