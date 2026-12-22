# Language Binding Architecture (Phase 0.1)

## 1. Boundary policy

The stable external interoperability layer is the versioned C ABI. External language bindings must not depend on internal C++ headers or compiler-specific object layouts. The one planned exception is engine-hosted Lua, where scripts are embedded inside the C++ runtime and use an internal C++ binding bridge; this bridge still exposes validated engine handles and respects the runtime's ownership/thread contracts.

## 2. Binding matrix

| Language | Integration route | Primary target | Initial useful slice | Required evidence |
|---|---|---|---|---|
| C++ | Direct public C++ API | Native platforms | engine lifecycle, window, input, 2D draw, assets/scene as added | installed external app static/shared builds |
| C | Native C ABI | Native platforms | version, context, window, input, resources/render basics | C compiler consumer, ABI/symbol/lifetime tests |
| Python | CFFI or ctypes over C ABI; optional CPython extension over same C ABI | Linux/Windows initially | initialize, window, input, draw, resource ownership, callbacks | wheel/package import, independent example, GC and invalid-handle tests |
| Rust | bindgen-generated raw FFI over C ABI + safe wrapper crate | Native platforms | Context/Window/Texture RAII, input and render | compile/run example, Drop, panic boundary and unsafe audit |
| C# | P/Invoke over C ABI with `SafeHandle` | Windows/Linux as supported; later Android tooling | lifecycle/window/input/resources | standalone .NET sample, GC/finalization and native lifetime tests |
| Lua | Embedded runtime uses direct C++ bridge (sol2-like); external module may use C ABI | Runtime-supported platforms | scripts, components, events, input, physics as available | script sample, lifecycle/reload/stale handles, quotas and error tests |
| Java | JNI shim calls C ABI | Android first | lifecycle, native surface, input, audio focus | APK sample, emulator/device lifecycle, JNI reference/thread tests |
| Kotlin | Kotlin API over Java/JNI shim (C ABI underneath) | Android first | lifecycle, surface, input, application callbacks | independent Kotlin sample and Android instrumentation tests |
| JavaScript | Emscripten-generated C ABI wrappers | Browser/Wasm | initialize, canvas/surface, input, assets, events | browser automation and exported sample |
| TypeScript | Typed declarations and wrapper over JS C ABI module | Browser/Wasm | same as JS with typed handles/results | tsc + browser sample, disposal tests |

## 3. C ABI requirements

- Opaque context/resource handles; no public C++ class layout.
- Fixed-width integer types and explicit POD layouts.
- Structs begin with `struct_size` and/or `abi_version` for forward extension.
- UTF-8 strings; ownership and lifetime stated for every input/output string.
- Each acquired resource has a matching release function or documented retained-reference policy.
- No exceptions cross the ABI. Errors return `ME_Result`; optional detailed error retrieval is context-scoped/thread-aware.
- Callbacks accept a `void* user_data`; callback thread and reentrancy are documented.
- Every function is labeled thread-safe, main-thread-affine, render-thread-affine, or audio/network callback restricted.
- Handles reject stale generation IDs and invalid contexts safely.
- No internal pointers are returned unless explicitly borrowed with a precise lifetime and invalidation rule.

## 4. Error and ownership model

C ABI functions return a status and write outputs only on success. Optional `ME_ErrorInfo` contains stable category/code, message UTF-8 and context fields. Error strings copied to caller-owned memory use `me_string_free` or a documented buffer API. Borrowed strings are valid only until the documented next call/context destruction. Resource handles are explicit ownership tokens; `retain/release` is used only where reference sharing is needed. A binding maps these into idiomatic `Result`, exceptions, `SafeHandle`, `Dispose`, `Drop` or garbage-collected finalization without relying on GC timing for critical cleanup.

## 5. Threading and callback rules

The default context/game API is main-thread-affine unless a function explicitly says otherwise. Logging and immutable metadata queries may be thread-safe. Audio callback code cannot call ordinary engine APIs; use real-time-safe command queue interfaces only. JNI calls use a valid attached JVM thread and do not retain local references. Browser callbacks obey browser main-thread and asynchronous resource-loading rules.

## 6. API coverage stages

Bindings are delivered incrementally by subsystem. A language is listed as `experimental` until all APIs in its declared coverage tier have build/import/example/test evidence. A partial binding must publish a coverage table and known restrictions; no `full support` label based on a create-window demonstration.

## 7. Packaging

- Python: versioned wheel with native artifact and matching runtime package; platform/architecture wheel matrix.
- Rust: `mengine-sys` + safe `mengine` crate; bundled or separately resolved runtime documented.
- C#: NuGet package containing P/Invoke declarations and correct native runtime assets by RID.
- Lua: engine-embedded runtime plus optional standalone module, each versioned against C ABI/plugin ABI.
- Java/Kotlin: Android AAR/JNI libraries and API-level metadata.
- JS/TS: npm package with `.wasm`, JS glue, `.d.ts`, asset loader and server requirements.

## 8. Binding completion checklist

Every binding needs a clean independent project, pinned toolchain, build/import test, functional program that exercises at least lifecycle + input + rendering/resource + error path where platform allows, lifetime stress, callback/thread tests, documentation, API coverage matrix and package artifact. Unimplemented APIs must return a documented unsupported result rather than silently no-op.
