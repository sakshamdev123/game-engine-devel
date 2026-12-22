# Game Export and Distribution Architecture (Phase 0.1)

## 1. Export manifest

Each export contains `mengine-runtime-manifest.json` (or equivalent canonical binary/JSON manifest) with:

- game ID/name/version/build ID;
- MEngine product/runtime version and minimum/maximum compatible runtime API;
- public C ABI version and plugin ABI version;
- target OS/architecture/ABI and renderer/backend requirements;
- project schema, scene schema, cooked asset format, shader package format versions;
- startup scene and required resource bundles;
- content hashes, dependency closure and relative resource paths;
- plugin IDs, versions, ABI requirements and optional/required status;
- required runtime libraries and minimum OS/device capabilities;
- third-party notices/license bundle identifier;
- build toolchain/dependency-lock digest and reproducibility metadata.

Absolute developer paths and secrets are prohibited.

## 2. Asset/scene migration

Project source, scene serialization, cooked asset bundles, shader packages and import databases have independent schema versions. A migration registry maps supported old versions to current schema. Migrations are deterministic, idempotent where feasible, run on a copy/staging area, validate references and hashes, and commit atomically. Keep backup/rollback data for user projects. Runtime does not silently mutate user source files; migration is initiated by the editor/CLI and reported. Exported runtime may support only explicitly listed cooked format versions.

## 3. Plugin compatibility

Plugin manifest fields: plugin ID/version, engine range, plugin ABI version, target platform/architecture, required API capabilities, dependencies, load mode, license and entrypoint. Reject incompatible required plugins before scene start with a clear error. Optional incompatible plugins are disabled only with an export/runtime diagnostic. Unload requires callback/task quiescence, resource release and no outstanding code pointers. Plugin ABI is C-based; arbitrary C++ plugin ABI is not promised across compilers or MEngine majors.

## 4. Export pipeline

1. Validate project files and schema.
2. Resolve target architecture, toolchain, backend and capability profile.
3. Validate required plugins and engine/runtime compatibility.
4. Build game code and link selected static/shared runtime.
5. Cook assets and collect dependency hashes.
6. Compile backend-specific shader variants and validate layouts.
7. Generate runtime manifest and license notices.
8. Stage required shared libraries/system runtime redistributables and assets.
9. Package into the target format.
10. Verify package paths, manifests, hashes, signatures (if signed), dependency closure and missing resources.
11. Execute target smoke test if target runner/device/browser exists.
12. Emit a report distinguishing compile, link, package, signature validation and runtime smoke status.

## 5. Platform packaging

| Platform | Output | Validation |
|---|---|---|
| Linux | executable + required shared libs/assets, `.tar.zst`, optional AppImage/DEB | ELF dependency scan, relocation test, launch in clean compatible VM/container, GPU driver note |
| Windows | `.exe`, required DLLs/VC runtime as appropriate, ZIP/installer | PE dependency scan, MSVC/MinGW ABI correctness, launch on clean Windows runner |
| Android | APK and AAB, optional ABI splits | APK signature check with `apksigner`; AAB signing via Gradle/jarsigner workflow; `bundletool` APK-set generation/install/test; emulator and device smoke |
| Web | `index.html`, JS, Wasm, cooked assets, manifest and license notices | HTTP(S) server, correct MIME for Wasm, CORS/CORP requirements, browser console, WebGL2 runtime and optional WebGPU runtime |
| Editable project | portable source/project metadata/assets/scripts/config | relative paths, dependency manifest, project validation and migration check |

## 6. Android signing workflow

- Debug builds use a generated CI/debug key and are never distributed as production credentials.
- Release keys reside in a protected signing service or CI secret store; never commit keystores or passwords.
- APK output is signed and verified with `apksigner`; verify certificate digest and package identity.
- AAB signing is performed via the Android Gradle signing configuration or the documented jarsigner flow. `apksigner` is not the AAB signing tool. Use `bundletool` to derive APK sets for device testing.
- Play App Signing can be used for distribution; upload-key custody and app-signing-key responsibilities are documented.
- Keep unsigned/reproducible payload hashes separate from signatures and signing timestamps.

Official tool references: https://developer.android.com/tools/apksigner, https://developer.android.com/tools/bundletool, https://developer.android.com/studio/publish/app-signing.

## 7. Browser deployment requirements

Baseline single-threaded WebAssembly/WebGL2 package:

- Serve over HTTP(S), not `file://`.
- Configure `application/wasm` MIME and valid content types.
- Ensure asset fetch paths, CORS and cache headers are correct.
- Audio playback begins only after a user activation where required by the browser.
- Handle browser tab suspension, resize, visibility, pointer lock, fullscreen and context/device loss.
- Provide loading/error UI and asynchronous asset failure diagnostics.

Optional threaded WebAssembly:

- Compile/link consistently with `-pthread`; configure a worker pool.
- Browser deployment must be cross-origin isolated for SharedArrayBuffer/pthreads, generally using `Cross-Origin-Opener-Policy: same-origin` and `Cross-Origin-Embedder-Policy: require-corp` (or an explicitly validated compatible policy).
- Cross-origin assets/workers/iframes must satisfy CORS/CORP/COEP; test on the actual hosting origin/CDN.
- Detect isolation at runtime and provide a single-threaded fallback package or clear unsupported error.
- Do not make pthreads a baseline deployment requirement.

Official Emscripten documentation states pthreads rely on browser SharedArrayBuffer support and COOP/COEP deployment headers: https://emscripten.org/docs/porting/pthreads.html. See also https://web.dev/articles/coop-coep/.

## 8. Third-party notices

Export must include notices for redistributable runtime dependencies and bundled asset/tool licenses. The manifest identifies each dependency/version/license. Non-redistributable SDK tools (e.g. developer-only shader validation components) are not bundled unless license explicitly permits. A license scanner blocks export on unknown license status for distributed binaries/assets.

## 9. Reproducible package generation

Reproducibility requires pinned source/dependencies/toolchain, deterministic asset ordering, stable timestamps/permissions, fixed compression settings, deterministic shader outputs where possible and no absolute paths. Signing is a separate stage. Store provenance: source commit, dependency lock digest, compiler IDs, CMake/Ninja, flags, cook version, backend profile and output hashes.
