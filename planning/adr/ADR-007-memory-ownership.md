# ADR-007: RAII, generational handles and tagged allocators

**Status:** Proposed  
**Decision:** RAII is default ownership; long-lived services own resources; public handles are opaque/generational; use tagged arenas/pools/scratch allocators where measured.

**Alternatives:** Global new/delete interception (fragile); pervasive shared_ptr (hidden cost/lifetime cycles); raw pointers across public API (unsafe).

**Consequences:** Resource lifetimes and thread affinity must be documented. GPU handles retire after fence/timeline completion. Allocation tracking is opt-in/diagnostic-aware, not a requirement for every release allocation.
