# ADR-009: Content-addressed import and platform cooking pipeline

**Status:** Proposed  
**Decision:** Separate source import/cook host tools from runtime resource loading. Assets use stable GUIDs, source/content hashes, importer-settings hashes, dependency tracking, versioned metadata, cooked target formats and manifest-driven runtime lookup.

**Alternatives:** Load all source formats at runtime (larger runtime/attack surface); hand-authored project file lists only (dependency omissions); absolute paths (non-portable).

**Consequences:** Importer/cooker versions are cache inputs. All cooked output is staged and atomically replaced. Runtime package verifies hashes and required dependency closure.
