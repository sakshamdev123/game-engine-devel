# Third-Party Dependency and Reproducibility Manifest (Phase 0.1)

## 1. Policy

No floating `main`, `master`, `latest`, unbounded semver range or package-manager rolling version is allowed in a release build. Every source dependency must resolve to an immutable upstream release tag plus commit SHA, or exact commit SHA, and an archive SHA-256 (or verified signed source release). Every binary/toolchain dependency records exact version, host/target, acquisition source and checksum/signature where available.

A dependency may not be marked `qualified` until GCC and Clang Linux builds plus its relevant unit/integration/license checks have passed. This Phase 0.1 document is the policy and proposed inventory; it does not claim that unbuilt candidate revisions have been tested. Exact revision+digest values are frozen before first source integration in M1.

## 2. Proposed minimal dependency inventory

| Dependency | Purpose | Use scope | Policy/status |
|---|---|---|---|
| SDL3 | window, input, platform events, surface integration | Runtime target | Direct dependency; pin stable release tag/commit. Current stable candidate observed: 3.4.18; 3.5.x was a preview, do not pin preview for production baseline without approval |
| Volk | Vulkan function loading | Vulkan backend | Direct only for Vulkan backend; exact tag/commit required |
| Vulkan-Headers / Vulkan SDK tools | Vulkan API headers, validation and development tools | Host dev/CI; target API headers | Pin header revision and separately pin SDK/tool bundle; runtime loader/driver supplied by OS/device |
| GLAD (generated) | desktop GL/GLES loader where needed | GL/GLES backend | Generate from committed registry/profile and commit generated source; avoid runtime package dependency where possible |
| glslang or shaderc | GLSL/HLSL to SPIR-V | Host shader compiler | Choose one primary frontend to avoid duplicate compiler stacks; record tool version and license |
| SPIRV-Tools | SPIR-V validation/optimization | Host tool and tests | Direct shader validation dependency |
| SPIRV-Cross | SPIR-V reflection/cross-compile to GL/GLES | Host shader pipeline | No WGSL translation assumption; exact revision |
| Dear ImGui docking branch | editor panels/docking | Editor-only | Pin commit; license notice and branch policy |
| miniaudio | audio backend | Runtime | Use one audio backend; do not also add OpenAL unless separate backend requirement justifies it |
| Assimp | broad model import | Host asset importer only | Optional importer dependency, not required in player runtime if cooked assets are used |
| stb_image | image decode | Host importer or runtime if justified | Pin commit; document single-header license and redistribution notice |
| zstd | asset/package compression | Host and runtime as required | Exact release/commit; license and ABI tracked |
| Lua 5.4 | embedded script runtime | Runtime | Pin exact patch release/source hash |
| sol2 (or alternative) | internal Lua/C++ bridge | Runtime | Optional header-only direct integration; pin exact release/commit; Lua remains engine host dependency |
| GoogleTest | unit/integration tests | Host test builds | Test-only; exact tag/commit |
| Google Benchmark | micro/throughput benchmarks | Host benchmark builds | Test-only; exact tag/commit |
| Tracy | optional profiling client | Dev/editor/runtime instrumentation builds | Optional; pin revision and ensure disabled/controlled for shipping |
| Doxygen + Graphviz | docs | Host tools | Exact package/container version recorded |
| Emscripten | WebAssembly compiler/runtime toolchain | Host toolchain | Version pinned in CI image/SDK install manifest |
| Android NDK/SDK + Gradle plugin | Android build/export | Host toolchain | Pin NDK revision, command-line tools, platform/build tools and Gradle plugin |
| MinGW-w64 toolchain | Windows cross build | Host toolchain | Pin distro image/package snapshot or container digest |
| MSVC/Windows SDK | native Windows build | Windows host | Pin Visual Studio toolset and Windows SDK in runner image |

## 3. Removed/rejected redundancy

- GLFW is not a required dependency because SDL3 is the primary platform abstraction. It may be reconsidered only as an independently justified alternate window adapter.
- GLM is not a core dependency because MEngine owns its math library. It may be used only in isolated import/test tools if needed, never in public engine ABI.
- pybind11 is not required for the initial Python binding because Python consumes the C ABI through CFFI/ctypes or a thin C-ABI extension. Avoid a parallel direct C++ wrapper ABI.
- Do not depend on both miniaudio and OpenAL as mandatory audio layers. Start with one backend and preserve the engine-owned audio interface.
- Do not bundle the Vulkan SDK or proprietary GPU drivers with exported games. The Vulkan loader/driver is supplied by the target platform; developer validation tools are host-only.

## 4. Lock format

The repository should contain:

- `dependencies/manifest.toml`: logical dependency, purpose, license, upstream URL, platforms, host/target class, linkage and optionality.
- `dependencies/lock.json`: exact revision/tag, commit SHA, archive SHA-256, tool version and patch hash.
- `dependencies/licenses/`: license texts and notices.
- `dependencies/patches/`: maintained local patch series with upstream revision and rationale.

Example entry (schema illustration, values intentionally not fabricated):

```toml
[[dependency]]
name = "SDL3"
source = "https://github.com/libsdl-org/SDL"
revision = "release-3.4.18" # candidate; commit SHA still required in lock.json
role = "target-runtime"
license = "zlib"
platforms = ["linux", "windows", "android", "web"]
status = "candidate-unqualified"
```

Before merge, CI rejects branch names without immutable commit, missing hashes, unrecognized SPDX identifiers, unreviewed license changes and dependency drift. Archive hash and commit must be verified from upstream source, not guessed.

## 5. Toolchain lock requirements

The same lock/provenance record must pin the build toolchain used for each CI lane: CMake, Ninja, GCC, Clang/LLVM, MinGW-w64, MSVC/Windows SDK, Android command-line tools/NDK/Gradle plugin, Emscripten and browser automation runtime. Record exact version, source/distribution URL, checksum or runner/container digest, host OS image, target triple and relevant environment flags. The project minimum CMake version is selected during M1 qualification and then pinned in CI; do not rely on whichever rolling Arch package happens to be installed. Arch Linux package snapshots or an immutable container image are used for reproducible reference builds.

## 6. Host/target separation

| Class | Examples | Must execute on |
|---|---|---|
| Host tools | shaderc/glslang, SPIRV-Tools, asset compiler, project generator, packager | Build host |
| Target runtime libs | SDL3 target build, miniaudio, Vulkan/OpenGL backend, zstd runtime | Target architecture |
| Test-only | GoogleTest, Google Benchmark, fuzz runtime | CI/host build or target test runner |
| Platform toolchain | NDK, Emscripten, MinGW, MSVC | Host tool environment, outputs target code |

Cross builds may compile target-format assets with host tools but must tag the output target profile. A target executable is never used as a host code generator.

## 7. Licensing and redistribution

Maintain SPDX identifier, license URL/text, copyright notice, modification status, static/dynamic linking implications, source-offer/notice obligations, patent clauses if any, platform distribution restrictions and whether the dependency is included in exported games. License review occurs before vendoring, before binary redistribution and on every version upgrade. Unknown or incompatible licensing blocks shipping.

## 8. Security and maintenance risk

For each dependency record upstream activity, release cadence, security advisories, open critical issues, fuzzing/import attack surface, CVE review, transitive dependencies, build scripts and supply-chain provenance. Prefer pinned source plus checksum, isolated build, minimal feature set, automated update PRs and reproducible builds. Asset/shader parsers process untrusted content and require fuzzing/sandbox limits. A dependency update is a reviewed change, not a rolling rebuild.

## 9. Initial version observations

At the planning date (2026-12-21), SDL release listings surfaced stable 3.4.18 while 3.5.2 was described upstream as a preview for a future 3.6.0 release; therefore use stable 3.4.18 as a candidate baseline and do not adopt a preview as the release default without explicit qualification. LunarG announced Vulkan SDK 1.4.370.0 on 2026-12-15; the SDK version is a development-toolchain pin, not a runtime API minimum. Source references: https://github.com/libsdl-org/SDL/releases and https://www.lunarg.com/lunarg-releases-vulkan-sdk-1-4-370-0/.
