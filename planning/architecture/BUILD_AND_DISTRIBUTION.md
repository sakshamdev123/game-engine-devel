# Build and SDK Matrix (Phase 0.1)

## 1. External SDK products

Initial public deliverables:

- `mengine_static` — full supported MEngine SDK as one static archive/library target.
- `mengine_shared` — full supported MEngine SDK as one shared library target plus platform runtime/import library as required.
- Public C++ headers and C ABI headers.
- Relocatable `MEngineConfig.cmake`, version file and imported targets `MEngine::Static` and `MEngine::Shared`.

Internal CMake components remain modular; they are not initially shipped as a family of individually versioned binaries. Split modules only after a separate ADR demonstrates a real consumer benefit.

## 2. Options

```cmake
MENGINE_BUILD_STATIC=ON
MENGINE_BUILD_SHARED=ON
MENGINE_BUILD_EDITOR=ON
MENGINE_BUILD_PLAYER=ON
MENGINE_BUILD_HEADLESS=ON
MENGINE_BUILD_CLI=ON
MENGINE_BUILD_TESTS=ON
MENGINE_BUILD_EXAMPLES=ON
MENGINE_BUILD_BENCHMARKS=ON
MENGINE_DEFAULT_LINKAGE=STATIC # or SHARED
```

Build static and shared from separately compiled internal object/component targets where platform export macros require different definitions. Do not rely only on `BUILD_SHARED_LIBS`.

## 3. Build verification matrix

| Host/runner | Target | Compiler/toolchain | Required build products | Evidence class |
|---|---|---|---|---|
| Linux x86-64 | Linux x86-64 | GCC | static, shared, editor, player, headless, CLI, tests, examples | build + link + install consumer + runtime |
| Linux x86-64 | Linux x86-64 | Clang | static, shared, tests, external consumers | build + link + runtime |
| Linux x86-64 | Windows x86-64 | MinGW-w64 | static/shared libs, player, CLI/packager | cross compile + link + Windows runner runtime separately |
| Windows x86-64 | Windows x86-64 | MSVC | static/shared libs, editor/player/headless, tests | native build + link + runtime |
| Linux/Windows | Android ARM64 | Android NDK + Gradle | static/shared native libraries, APK, AAB | build + package + emulator/device runtime |
| Linux/Windows | Android x86-64 | Android NDK + Gradle | where practical | build + package + emulator runtime |
| Linux/Windows | WebAssembly | Emscripten | static archive, JS/Wasm/HTML package | compile + package + real browser runtime |

A cross-compiled Windows binary is not counted as Windows runtime verified. An Android AAB being created is not proof that a generated APK runs. A Wasm link is not browser runtime proof.

## 4. CMake target layout

Internal module targets use `mengine_<module>_obj` / private component naming. The final public targets are `mengine_static` and `mengine_shared`; target aliases are `MEngine::Static` and `MEngine::Shared`. The package may expose a selected `MEngine::MEngine` alias only if its linkage selection is explicit and does not map both files to one ambiguous imported target.

The C API is included in the library ABI surface. If a tiny C-only loader shim is required for platform loading, it is versioned with the same C ABI and documented.

## 5. ABI and compatibility policy

- C++ source compatibility is documented per release; C++ binary compatibility is limited to a declared compiler/toolchain tuple (compiler family/version range, standard library, runtime, architecture, ABI flags and build mode).
- GCC/libstdc++, Clang/libstdc++, Clang/libc++, MinGW and MSVC binaries are not treated as interchangeable.
- Public class layout changes may break C++ ABI; use pimpl/opaque handles for long-lived boundaries.
- No `std::string`, STL containers, exceptions, RTTI-owned object layouts or templates are passed across the stable C ABI.
- C ABI version/struct version and library product version are independent. Use ELF SONAME and Windows DLL product/ABI version policy.
- Static consumer tests link and run a clean external project. Shared consumer tests verify loader paths, exported symbols and runtime dependency closure.

## 6. Reproducibility

Every configure uses a committed dependency lock manifest, a pinned compiler/toolchain container or version record, CMake/Ninja version, preset, source revision, flags and environment. Network fetches are forbidden in release builds unless the dependency content is locked and verified. Cache keys include target triple and compiler identity. Host tools and target binaries use separate build trees.

## 7. Preset names

- `linux-gcc-debug-both`
- `linux-gcc-release-static`
- `linux-gcc-release-shared`
- `linux-clang-debug-both`
- `linux-clang-release-static`
- `linux-clang-release-shared`
- `windows-mingw-release`
- `windows-msvc-release`
- `android-arm64-debug`
- `android-arm64-release`
- `android-x86_64-release`
- `web-wasm-debug`
- `web-wasm-release`

## 8. M1 proof commands (planned command contract)

Commands are proposed contract names to be implemented with the corresponding presets/scripts; they have not been run because implementation is not approved. Each compiler consumes libraries produced by that same compiler; these commands do not test or imply cross-compiler C++ ABI compatibility.

```bash
# Debug builds with both linkage variants enabled; run complete unit/integration suites.
cmake --preset linux-gcc-debug-both
cmake --build --preset linux-gcc-debug-both
ctest --preset linux-gcc-debug-both --output-on-failure

cmake --preset linux-clang-debug-both
cmake --build --preset linux-clang-debug-both
ctest --preset linux-clang-debug-both --output-on-failure

# GCC Release: install and test independently built static and shared SDKs.
cmake --preset linux-gcc-release-static
cmake --build --preset linux-gcc-release-static
cmake --install build/linux-gcc-release-static --prefix "$PWD/stage/gcc-static"
cmake --preset linux-gcc-release-shared
cmake --build --preset linux-gcc-release-shared
cmake --install build/linux-gcc-release-shared --prefix "$PWD/stage/gcc-shared"

cmake -S tests/consumer_static -B build/consumer-gcc-static \
  -DCMAKE_PREFIX_PATH="$PWD/stage/gcc-static" -DMENGINE_CONSUMER_LINKAGE=STATIC
cmake --build build/consumer-gcc-static
./build/consumer-gcc-static/mengine_consumer_static
cmake -S tests/consumer_shared -B build/consumer-gcc-shared \
  -DCMAKE_PREFIX_PATH="$PWD/stage/gcc-shared" -DMENGINE_CONSUMER_LINKAGE=SHARED
cmake --build build/consumer-gcc-shared
LD_LIBRARY_PATH="$PWD/stage/gcc-shared/lib:$PWD/stage/gcc-shared/lib64" \
  ./build/consumer-gcc-shared/mengine_consumer_shared

# Clang Release: install and test independently built static and shared SDKs.
cmake --preset linux-clang-release-static
cmake --build --preset linux-clang-release-static
cmake --install build/linux-clang-release-static --prefix "$PWD/stage/clang-static"
cmake --preset linux-clang-release-shared
cmake --build --preset linux-clang-release-shared
cmake --install build/linux-clang-release-shared --prefix "$PWD/stage/clang-shared"

CC=clang CXX=clang++ cmake -S tests/consumer_static -B build/consumer-clang-static \
  -DCMAKE_PREFIX_PATH="$PWD/stage/clang-static" -DMENGINE_CONSUMER_LINKAGE=STATIC
cmake --build build/consumer-clang-static
./build/consumer-clang-static/mengine_consumer_static
CC=clang CXX=clang++ cmake -S tests/consumer_shared -B build/consumer-clang-shared \
  -DCMAKE_PREFIX_PATH="$PWD/stage/clang-shared" -DMENGINE_CONSUMER_LINKAGE=SHARED
cmake --build build/consumer-clang-shared
LD_LIBRARY_PATH="$PWD/stage/clang-shared/lib:$PWD/stage/clang-shared/lib64" \
  ./build/consumer-clang-shared/mengine_consumer_shared

# Interactive M1 window/input/Vulkan triangle acceptance application.
./build/linux-gcc-debug-both/applications/mengine_m1_triangle
```

M1 additionally captures: CTest XML, compiler output, dependency-lock digest, Vulkan capability report, validation-layer log, triangle screenshot, resize test output, shutdown/resource-cleanup report, installed file manifest, exported-symbol report, and external-consumer logs. The shared consumer's runtime library search path will be platform-managed by the installation/package config; `LD_LIBRARY_PATH` above is a proof convenience, not the only supported deployment model.
