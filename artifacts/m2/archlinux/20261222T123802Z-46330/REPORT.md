# MEngine M2 Increment 2 — Verification Report

- Run ID: 20261222T123802Z-46330
- Host: Arch Linux (x86_64)
- Arch host guard: PASS
- PASS operations: 16
- FAIL operations: 4
- SKIPPED/PENDING operations: 19
- Overall: FAIL
- Script exit code: 1

| Status | Operation | Exit | Command | Log | Detail |
|---|---|---:|---|---|---|
| PASS | host | 0 | `uname -s; uname -m; grep '^ID=' /etc/os-release` | environment.txt | Arch Linux x86_64 detected |
| PASS | toolchain | 0 | `command -v cmake ninja gcc g++ clang clang++ python3 timeout pkg-config` | environment.txt | GCC, Clang, CMake, Ninja, Python, timeout and pkg-config are available |
| PASS | sdl3 | 0 | `pkg-config --exists sdl3 && pkg-config --modversion sdl3` | environment.txt | SDL3 3.4.22 |
| PASS | vulkan | 0 | `pkg-config --exists vulkan && pkg-config --modversion vulkan` | environment.txt | Vulkan 1.4.370 |
| PASS | vulkan-headers | 0 | `test -r /usr/include/vulkan/vulkan.h` | environment.txt | Vulkan headers present |
| PASS | vulkan-loader | 0 | `pkg-config --variable=libdir vulkan; test -e <libvulkan.so\|libvulkan.so.1>; optional ldconfig -p fallback` | environment.txt | Vulkan loader library found at /usr/lib/libvulkan.so |
| PASS | shader-tool | 0 | `command -v glslc \|\| command -v glslangValidator` | environment.txt | Shader compiler available |
| PASS | spirv-val | 0 | `command -v spirv-val` | environment.txt | SPIR-V validator available |
| PASS | vulkaninfo | 0 | `timeout 60s vulkaninfo --summary` | vulkaninfo-summary.log | vulkaninfo --summary completed |
| PASS | icd-manifests | 0 | `find /usr/share/vulkan/icd.d -maxdepth 1 -type f -name '*.json'` | icd-manifests.txt | ICD manifests found; see icd-manifests.txt |
| PASS | validation-layer | 0 | `grep -R VK_LAYER_KHRONOS_validation /usr/share/vulkan/explicit_layer.d` | validation-layer-manifests.txt | Khronos validation layer manifest found |
| PASS | drm | 0 | `ls -l /dev/dri` | drm-permissions.txt | DRM nodes listed; see drm-permissions.txt |
| PASS | gcc-debug-configure | 0 | `cmake -S /home/peel/Music/MEngine -B /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123802Z-46330/build/gcc-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=/usr/bin/gcc -DCMAKE_CXX_COMPILER=/usr/bin/g++ -DMENGINE_BUILD_GRAPHICS=ON -DMENGINE_BUILD_TESTS=ON -DMENGINE_BUILD_GRAPHICS_RUNTIME_TESTS=ON -DMENGINE_BUILD_SHARED=ON` | gcc-debug-configure.log | Fresh graphics-enabled CMake configuration; explicit compiler identity captured |
| FAIL | gcc-debug-build | 1 | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123802Z-46330/build/gcc-debug --verbose -j2` | gcc-debug-build-verbose.log | Build failed with exit 1; see gcc-debug-build-verbose.log |
| PENDING | gcc-debug-ctest |  |  | gcc-debug-ctest.log | Blocked because build failed; CTest was not run |
| PENDING | gcc-debug-install |  |  | gcc-debug-install.log | Blocked because build failed |
| PENDING | gcc-debug-consumer-static |  |  | gcc-debug-consumer-static-configure.log | Blocked because install did not complete |
| PENDING | gcc-debug-consumer-shared |  |  | gcc-debug-consumer-shared-configure.log | Blocked because install did not complete |
| PASS | gcc-release-configure | 0 | `cmake -S /home/peel/Music/MEngine -B /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123802Z-46330/build/gcc-release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=/usr/bin/gcc -DCMAKE_CXX_COMPILER=/usr/bin/g++ -DMENGINE_BUILD_GRAPHICS=ON -DMENGINE_BUILD_TESTS=ON -DMENGINE_BUILD_GRAPHICS_RUNTIME_TESTS=ON -DMENGINE_BUILD_SHARED=ON` | gcc-release-configure.log | Fresh graphics-enabled CMake configuration; explicit compiler identity captured |
| FAIL | gcc-release-build | 1 | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123802Z-46330/build/gcc-release --verbose -j2` | gcc-release-build-verbose.log | Build failed with exit 1; see gcc-release-build-verbose.log |
| PENDING | gcc-release-ctest |  |  | gcc-release-ctest.log | Blocked because build failed; CTest was not run |
| PENDING | gcc-release-install |  |  | gcc-release-install.log | Blocked because build failed |
| PENDING | gcc-release-consumer-static |  |  | gcc-release-consumer-static-configure.log | Blocked because install did not complete |
| PENDING | gcc-release-consumer-shared |  |  | gcc-release-consumer-shared-configure.log | Blocked because install did not complete |
| PASS | clang-debug-configure | 0 | `cmake -S /home/peel/Music/MEngine -B /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123802Z-46330/build/clang-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=/usr/bin/clang -DCMAKE_CXX_COMPILER=/usr/bin/clang++ -DMENGINE_BUILD_GRAPHICS=ON -DMENGINE_BUILD_TESTS=ON -DMENGINE_BUILD_GRAPHICS_RUNTIME_TESTS=ON -DMENGINE_BUILD_SHARED=ON` | clang-debug-configure.log | Fresh graphics-enabled CMake configuration; explicit compiler identity captured |
| FAIL | clang-debug-build | 1 | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123802Z-46330/build/clang-debug --verbose -j2` | clang-debug-build-verbose.log | Build failed with exit 1; see clang-debug-build-verbose.log |
| PENDING | clang-debug-ctest |  |  | clang-debug-ctest.log | Blocked because build failed; CTest was not run |
| PENDING | clang-debug-install |  |  | clang-debug-install.log | Blocked because build failed |
| PENDING | clang-debug-consumer-static |  |  | clang-debug-consumer-static-configure.log | Blocked because install did not complete |
| PENDING | clang-debug-consumer-shared |  |  | clang-debug-consumer-shared-configure.log | Blocked because install did not complete |
| PASS | clang-release-configure | 0 | `cmake -S /home/peel/Music/MEngine -B /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123802Z-46330/build/clang-release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=/usr/bin/clang -DCMAKE_CXX_COMPILER=/usr/bin/clang++ -DMENGINE_BUILD_GRAPHICS=ON -DMENGINE_BUILD_TESTS=ON -DMENGINE_BUILD_GRAPHICS_RUNTIME_TESTS=ON -DMENGINE_BUILD_SHARED=ON` | clang-release-configure.log | Fresh graphics-enabled CMake configuration; explicit compiler identity captured |
| FAIL | clang-release-build | 1 | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123802Z-46330/build/clang-release --verbose -j2` | clang-release-build-verbose.log | Build failed with exit 1; see clang-release-build-verbose.log |
| PENDING | clang-release-ctest |  |  | clang-release-ctest.log | Blocked because build failed; CTest was not run |
| PENDING | clang-release-install |  |  | clang-release-install.log | Blocked because build failed |
| PENDING | clang-release-consumer-static |  |  | clang-release-consumer-static-configure.log | Blocked because install did not complete |
| PENDING | clang-release-consumer-shared |  |  | clang-release-consumer-shared-configure.log | Blocked because install did not complete |
| PENDING | gpu-report-headless |  |  | build/gcc-debug/mengine_gpu_report | Blocked because GCC Debug did not produce mengine_gpu_report |
| PENDING | gpu-report-surface |  |  | build/gcc-debug/mengine_gpu_report | Display variables are configured, but GPU report executable was not built |
| SKIPPED | m1-direct-triangle |  | `MENGINE_RUN_M1_TRIANGLE=1 timeout 600s <mengine_triangle> --gpu integrated` | m1-direct-triangle-interactive.log | Interactive direct-renderer regression not run; set MENGINE_RUN_M1_TRIANGLE=1 in a graphical session |

Commands and exit codes are recorded per operation in REPORT.json and results.tsv.
A PENDING operation was blocked by a prerequisite and was not executed. A SKIPPED operation was intentionally or capability-limited; neither is a pass.
CTest XML is written only for configurations that build and reach CTest. Missing XML is not reported as passed.
A headless report does not establish presentation support. Surface support requires the SDL-backed surface operation and a live device/ICD.
