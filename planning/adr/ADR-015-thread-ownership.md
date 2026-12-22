# ADR-015: Thread ownership and staged cross-thread communication

**Status:** Proposed  
**Decision:** Establish explicit thread ownership for platform, render, audio, network IO, and world mutation. Use task groups/workers for parallel jobs and bounded message queues for communication. Start with straightforward synchronized queues; optimize after contention measurement.

**Alternatives:** All systems freely callable from any thread (unsafe); global lock (contention); lock-free everywhere (unjustified complexity).

**Consequences:** APIs document thread affinity. Structural ECS/scene changes are deferred or command-buffered. Audio callback has stricter no-allocation/no-blocking constraints. TSan is required for concurrency-heavy modules.
