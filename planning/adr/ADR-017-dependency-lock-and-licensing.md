# ADR-017: Immutable third-party dependency lock and license provenance

**Status:** Proposed — Phase 0.1  
**Date:** 2026-12-21

## Decision

Release builds consume immutable dependency revisions only: exact release+commit or commit SHA, archive digest, license identifier/text, upstream URL, patches, platforms, host/target role and build options are recorded in `dependencies/manifest.toml` and `dependencies/lock.json`. Rolling branches and unbounded ranges are rejected. A candidate becomes qualified only after required compiler/platform tests.

## Consequences

Dependency updates are reviewed changes. CI checks missing pins/hashes/license data and builds against pinned toolchains. No dependency is labelled tested during planning.
