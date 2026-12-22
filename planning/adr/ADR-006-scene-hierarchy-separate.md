# ADR-006: Scene hierarchy separate from ECS storage

**Status:** Proposed  
**Decision:** Store component data in ECS pools; represent parent/child and transform hierarchy in dedicated relationship/transform components and a scene hierarchy service.

**Alternatives:** Object-owned tree as the authoritative component storage (poor data locality); archetype-only scene graph (hierarchy changes become complex); duplicate GameObject and ECS object state (inconsistency risk).

**Consequences:** `GameObject` is a lightweight entity façade. Transform propagation uses dirty-subtree/topological updates. Persistent scene IDs are GUIDs, not runtime entity indices.
