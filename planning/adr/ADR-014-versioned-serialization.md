# ADR-014: Versioned source schemas and cooked runtime formats

**Status:** Proposed  
**Decision:** Project/scene/source configuration uses a documented, versioned schema with migration functions; runtime uses validated cooked binary resources. Persistent entities/assets use GUIDs; all load operations stage and validate before commit.

**Alternatives:** Native struct dumps (ABI/endian/compiler-specific); runtime-only opaque binary files (poor diff/merge/debug); non-versioned JSON (migration ambiguity).

**Consequences:** Schema migration tests are release blockers. Atomic save/backup and corruption recovery are mandatory.
