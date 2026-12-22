# MEngine M1 Arch Linux Verification

- Run ID: `20261222T083938Z-12380`
- Host classification: Arch Linux x86_64 (script precondition passed)
- **Recorded M1 baseline: ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE (ADR-026).** This invocation is supplemental evidence; it does not automatically revoke or reassert the original run.

## Operation summary

| Result | Count |
|---|---:|
| PASS | 116 |
| FAIL | 0 |
| BLOCKED | 0 |
| PENDING | 7 |
| SKIPPED | 5 |
| CAPABILITY_LIMITED | 4 |
| TIMEOUT | 0 |

## Executed operations

| Operation | Classification | Status | Reason | Evidence |
|---|---|---|---|---|
| host environment captured | Dependency checked | PASS | environment facts recorded, not inferred from user-supplied package list | artifacts/m1/archlinux/20261222T083938Z-12380/environment.txt |
| Arch Linux x86_64 host check | Dependency checked | PASS | Arch Linux x86_64 detected | artifacts/m1/archlinux/20261222T083938Z-12380/environment.txt |
| tool-gcc-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/tool-gcc-version.log |
| tool-gpp-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/tool-gpp-version.log |
| tool-clang-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/tool-clang-version.log |
| tool-clangpp-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/tool-clangpp-version.log |
| tool-llvm-config-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/tool-llvm-config-version.log |
| tool-ld.lld-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/tool-ld.lld-version.log |
| tool-cmake-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/tool-cmake-version.log |
| tool-ninja-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/tool-ninja-version.log |
| tool-python-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/tool-python-version.log |
| tool-glslangValidator-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/tool-glslangValidator-version.log |
| tool-glslc-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/tool-glslc-version.log |
| tool-spirv-val-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/tool-spirv-val-version.log |
| gcc-full-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/gcc-full-version.log |
| clang-full-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/clang-full-version.log |
| cmake-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/cmake-version.log |
| ninja-version | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/ninja-version.log |
| package gcc | Dependency checked | PASS | installed package database entry found | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-gcc.log |
| package clang | Dependency checked | PASS | installed package database entry found | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-clang.log |
| package llvm | Dependency checked | PASS | installed package database entry found | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-llvm.log |
| package lld | Dependency checked | PASS | installed package database entry found | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-lld.log |
| package cmake | Dependency checked | PASS | installed package database entry found | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-cmake.log |
| package ninja | Dependency checked | PASS | installed package database entry found | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-ninja.log |
| package python | Dependency checked | PASS | installed package database entry found | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-python.log |
| package sdl3 | Dependency checked | PASS | installed package database entry found | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-sdl3.log |
| package vulkan-headers | Dependency checked | PASS | installed package database entry found | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-vulkan-headers.log |
| package vulkan-icd-loader | Dependency checked | PASS | installed package database entry found | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-vulkan-icd-loader.log |
| package vulkan-tools | Dependency checked | PASS | installed package database entry found | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-vulkan-tools.log |
| package vulkan-validation-layers | Dependency checked | PASS | installed package database entry found | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-vulkan-validation-layers.log |
| shader compiler alternative | Dependency checked | PASS | available shader compiler: /usr/bin/glslc | artifacts/m1/archlinux/20261222T083938Z-12380/tool-paths.tsv |
| optional package spirv-tools | Dependency checked | PASS | optional package is installed | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-spirv-tools.log |
| optional package mesa | Dependency checked | PASS | optional package is installed | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-mesa.log |
| optional package vulkan-intel | Dependency checked | PASS | optional package is installed | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-vulkan-intel.log |
| optional SPIR-V validator | Dependency checked | PASS | spirv-val is available for Vulkan 1.1 shader validation | artifacts/m1/archlinux/20261222T083938Z-12380/tool-paths.tsv |
| package group/package base-devel | Dependency checked | PASS | base-devel package/group query succeeded | artifacts/m1/archlinux/20261222T083938Z-12380/logs/package-base-devel.log |
| cmake-sdl3-vulkan-package-probe | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/cmake-sdl3-vulkan-package-probe.log |
| vulkaninfo-summary | Runtime-verified | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/vulkaninfo-summary.log |
| Khronos validation layer discovered by Vulkan loader | Runtime-verified | PASS | layer appears in successful vulkaninfo summary | artifacts/m1/archlinux/20261222T083938Z-12380/logs/vulkaninfo-summary.log |
| Vulkan physical-device summary | Runtime-verified | PASS | vulkaninfo returned device information; inspect log for exact device names | artifacts/m1/archlinux/20261222T083938Z-12380/logs/vulkaninfo-summary.log |
| vkcube diagnostic availability | Dependency checked | PASS | vkcube is present; run interactively using the README instructions, not from this non-interactive verifier | artifacts/m1/archlinux/20261222T083938Z-12380/environment.txt |
| vulkan-loader-library-cache | Dependency checked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/vulkan-loader-library-cache.log |
| Vulkan ICD manifests and driver libraries | Dependency checked | PASS | every discovered ICD manifest parses and its driver shared library resolves | artifacts/m1/archlinux/20261222T083938Z-12380/icd-library-audit.json |
| Khronos validation layer manifest and library | Dependency checked | PASS | the Khronos manifest parses and its declared shared library resolves | artifacts/m1/archlinux/20261222T083938Z-12380/layer-library-audit.json |
| DRM device nodes | Dependency checked | PASS | /dev/dri exists; device inventory recorded | artifacts/m1/archlinux/20261222T083938Z-12380/drm-devices.txt |
| DRM render-node permissions | Dependency checked | PASS | current user can read and write at least one render node | artifacts/m1/archlinux/20261222T083938Z-12380/drm-devices.txt |
| Wayland session environment | Dependency checked | PASS | WAYLAND_DISPLAY and XDG_RUNTIME_DIR are set; actual SDL display operation requires runtime test | artifacts/m1/archlinux/20261222T083938Z-12380/environment.txt |
| X11/XWayland display environment | Dependency checked | PASS | DISPLAY is set; actual SDL X11 fallback is tested separately when requested | artifacts/m1/archlinux/20261222T083938Z-12380/environment.txt |
| configure-gcc-debug-graphics | Configured | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/configure-gcc-debug-graphics.log |
| compiler identity gcc-debug-graphics | Dependency checked | PASS | CMake cache and configure output agree with explicit compiler path | artifacts/m1/archlinux/20261222T083938Z-12380/logs/compiler-identity-gcc-debug-graphics.txt |
| build-gcc-debug-graphics | Compiled | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/build-gcc-debug-graphics.log |
| verbose compiler invocation gcc-debug-graphics | Compiled | PASS | verbose build commands contain the selected C and C++ compiler executables | artifacts/m1/archlinux/20261222T083938Z-12380/logs/build-gcc-debug-graphics.log |
| ctest-gcc-debug-graphics | Smoke-tested | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/ctest-gcc-debug-graphics.log |
| install-gcc-debug-graphics | Installed | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/install-gcc-debug-graphics.log |
| consumer-configure-gcc-static | Configured | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/consumer-configure-gcc-static.log |
| consumer-build-gcc-static | Linked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/consumer-build-gcc-static.log |
| consumer-run-gcc-static | Smoke-tested | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/consumer-run-gcc-static.log |
| consumer-configure-gcc-shared | Configured | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/consumer-configure-gcc-shared.log |
| consumer-build-gcc-shared | Linked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/consumer-build-gcc-shared.log |
| consumer-run-gcc-shared | Smoke-tested | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/consumer-run-gcc-shared.log |
| graphics-runtime-core-wayland-gcc-debug-graphics | Runtime-verified | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-runtime-core-wayland-gcc-debug-graphics.log |
| Khronos validation core runtime summary gcc-debug-graphics | Runtime-verified | PASS | core presentation/input/EngineHost test completed with zero validation errors and 0 warnings | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-runtime-core-wayland-gcc-debug-graphics.log |
| graphics-window-manager-wayland-gcc-debug-graphics | Smoke-tested | SKIPPED | CTest marked the runtime test skipped because a compositor-dependent capability was not exercised; per-operation markers are retained | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-debug-graphics.log |
| window-manager subtest resize-window-size gcc-debug-graphics | Runtime-verified | PASS | observed logical window size 631x357 (requested 798x484); resize event=yes; compositor/window manager adjusted the requested size; SDL accepted the size request | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-debug-graphics.log |
| window-manager subtest resize-drawable-size gcc-debug-graphics | Runtime-verified | PASS | observed drawable size 631x357; swapchain generation 1 -> 2 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-debug-graphics.log |
| window-manager subtest swapchain-recreation gcc-debug-graphics | Runtime-verified | PASS | observed drawable size 631x357; swapchain generation 1 -> 2 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-debug-graphics.log |
| window-manager subtest minimize gcc-debug-graphics | Runtime-verified | CAPABILITY_LIMITED | no minimized flag or zero drawable was observed within 5 seconds; request SDL accepted the request but no minimized state was observed | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-debug-graphics.log |
| window-manager subtest restore gcc-debug-graphics | Runtime-verified | PENDING | restore transition cannot be exercised because the window never entered an observed minimized state | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-debug-graphics.log |
| Khronos validation window-manager teardown gcc-debug-graphics | Runtime-verified | PASS | renderer teardown reported zero validation errors and 0 warnings; compositor operation statuses are recorded independently | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-debug-graphics.log |
| physical GPU core frame presentation gcc-debug-graphics | Hardware-verified | PASS | core runtime test presented frames using an integrated/discrete Vulkan GPU; see capability JSON | artifacts/m1/archlinux/20261222T083938Z-12380/mengine-vulkan-capabilities-gcc-debug-graphics.json |
| Intel Tiger Lake-LP 8086:9a78 core Vulkan target | Hardware-verified | PASS | core runtime test completed on the exact requested Intel PCI device | artifacts/m1/archlinux/20261222T083938Z-12380/mengine-vulkan-capabilities-gcc-debug-graphics.json |
| configure-gcc-release-graphics | Configured | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/configure-gcc-release-graphics.log |
| compiler identity gcc-release-graphics | Dependency checked | PASS | CMake cache and configure output agree with explicit compiler path | artifacts/m1/archlinux/20261222T083938Z-12380/logs/compiler-identity-gcc-release-graphics.txt |
| build-gcc-release-graphics | Compiled | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/build-gcc-release-graphics.log |
| verbose compiler invocation gcc-release-graphics | Compiled | PASS | verbose build commands contain the selected C and C++ compiler executables | artifacts/m1/archlinux/20261222T083938Z-12380/logs/build-gcc-release-graphics.log |
| ctest-gcc-release-graphics | Smoke-tested | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/ctest-gcc-release-graphics.log |
| install-gcc-release-graphics | Installed | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/install-gcc-release-graphics.log |
| graphics-runtime-core-wayland-gcc-release-graphics | Runtime-verified | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-runtime-core-wayland-gcc-release-graphics.log |
| Khronos validation core runtime summary gcc-release-graphics | Runtime-verified | PASS | core presentation/input/EngineHost test completed with zero validation errors and 0 warnings | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-runtime-core-wayland-gcc-release-graphics.log |
| graphics-window-manager-wayland-gcc-release-graphics | Smoke-tested | SKIPPED | CTest marked the runtime test skipped because a compositor-dependent capability was not exercised; per-operation markers are retained | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-release-graphics.log |
| window-manager subtest resize-window-size gcc-release-graphics | Runtime-verified | PASS | observed logical window size 631x357 (requested 798x484); resize event=yes; compositor/window manager adjusted the requested size; SDL accepted the size request | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-release-graphics.log |
| window-manager subtest resize-drawable-size gcc-release-graphics | Runtime-verified | PASS | observed drawable size 631x357; swapchain generation 1 -> 2 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-release-graphics.log |
| window-manager subtest swapchain-recreation gcc-release-graphics | Runtime-verified | PASS | observed drawable size 631x357; swapchain generation 1 -> 2 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-release-graphics.log |
| window-manager subtest minimize gcc-release-graphics | Runtime-verified | CAPABILITY_LIMITED | no minimized flag or zero drawable was observed within 5 seconds; request SDL accepted the request but no minimized state was observed | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-release-graphics.log |
| window-manager subtest restore gcc-release-graphics | Runtime-verified | PENDING | restore transition cannot be exercised because the window never entered an observed minimized state | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-release-graphics.log |
| Khronos validation window-manager teardown gcc-release-graphics | Runtime-verified | PASS | renderer teardown reported zero validation errors and 0 warnings; compositor operation statuses are recorded independently | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-gcc-release-graphics.log |
| physical GPU core frame presentation gcc-release-graphics | Hardware-verified | PASS | core runtime test presented frames using an integrated/discrete Vulkan GPU; see capability JSON | artifacts/m1/archlinux/20261222T083938Z-12380/mengine-vulkan-capabilities-gcc-release-graphics.json |
| Intel Tiger Lake-LP 8086:9a78 core Vulkan target | Hardware-verified | PASS | core runtime test completed on the exact requested Intel PCI device | artifacts/m1/archlinux/20261222T083938Z-12380/mengine-vulkan-capabilities-gcc-release-graphics.json |
| configure-clang-debug-graphics | Configured | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/configure-clang-debug-graphics.log |
| compiler identity clang-debug-graphics | Dependency checked | PASS | CMake cache and configure output agree with explicit compiler path | artifacts/m1/archlinux/20261222T083938Z-12380/logs/compiler-identity-clang-debug-graphics.txt |
| build-clang-debug-graphics | Compiled | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/build-clang-debug-graphics.log |
| verbose compiler invocation clang-debug-graphics | Compiled | PASS | verbose build commands contain the selected C and C++ compiler executables | artifacts/m1/archlinux/20261222T083938Z-12380/logs/build-clang-debug-graphics.log |
| ctest-clang-debug-graphics | Smoke-tested | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/ctest-clang-debug-graphics.log |
| install-clang-debug-graphics | Installed | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/install-clang-debug-graphics.log |
| consumer-configure-clang-static | Configured | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/consumer-configure-clang-static.log |
| consumer-build-clang-static | Linked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/consumer-build-clang-static.log |
| consumer-run-clang-static | Smoke-tested | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/consumer-run-clang-static.log |
| consumer-configure-clang-shared | Configured | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/consumer-configure-clang-shared.log |
| consumer-build-clang-shared | Linked | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/consumer-build-clang-shared.log |
| consumer-run-clang-shared | Smoke-tested | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/consumer-run-clang-shared.log |
| graphics-runtime-core-wayland-clang-debug-graphics | Runtime-verified | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-runtime-core-wayland-clang-debug-graphics.log |
| Khronos validation core runtime summary clang-debug-graphics | Runtime-verified | PASS | core presentation/input/EngineHost test completed with zero validation errors and 0 warnings | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-runtime-core-wayland-clang-debug-graphics.log |
| graphics-window-manager-wayland-clang-debug-graphics | Smoke-tested | SKIPPED | CTest marked the runtime test skipped because a compositor-dependent capability was not exercised; per-operation markers are retained | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-debug-graphics.log |
| window-manager subtest resize-window-size clang-debug-graphics | Runtime-verified | PASS | observed logical window size 631x357 (requested 798x484); resize event=yes; compositor/window manager adjusted the requested size; SDL accepted the size request | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-debug-graphics.log |
| window-manager subtest resize-drawable-size clang-debug-graphics | Runtime-verified | PASS | observed drawable size 631x357; swapchain generation 1 -> 2 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-debug-graphics.log |
| window-manager subtest swapchain-recreation clang-debug-graphics | Runtime-verified | PASS | observed drawable size 631x357; swapchain generation 1 -> 2 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-debug-graphics.log |
| window-manager subtest minimize clang-debug-graphics | Runtime-verified | CAPABILITY_LIMITED | no minimized flag or zero drawable was observed within 5 seconds; request SDL accepted the request but no minimized state was observed | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-debug-graphics.log |
| window-manager subtest restore clang-debug-graphics | Runtime-verified | PENDING | restore transition cannot be exercised because the window never entered an observed minimized state | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-debug-graphics.log |
| Khronos validation window-manager teardown clang-debug-graphics | Runtime-verified | PASS | renderer teardown reported zero validation errors and 0 warnings; compositor operation statuses are recorded independently | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-debug-graphics.log |
| physical GPU core frame presentation clang-debug-graphics | Hardware-verified | PASS | core runtime test presented frames using an integrated/discrete Vulkan GPU; see capability JSON | artifacts/m1/archlinux/20261222T083938Z-12380/mengine-vulkan-capabilities-clang-debug-graphics.json |
| Intel Tiger Lake-LP 8086:9a78 core Vulkan target | Hardware-verified | PASS | core runtime test completed on the exact requested Intel PCI device | artifacts/m1/archlinux/20261222T083938Z-12380/mengine-vulkan-capabilities-clang-debug-graphics.json |
| configure-clang-release-graphics | Configured | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/configure-clang-release-graphics.log |
| compiler identity clang-release-graphics | Dependency checked | PASS | CMake cache and configure output agree with explicit compiler path | artifacts/m1/archlinux/20261222T083938Z-12380/logs/compiler-identity-clang-release-graphics.txt |
| build-clang-release-graphics | Compiled | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/build-clang-release-graphics.log |
| verbose compiler invocation clang-release-graphics | Compiled | PASS | verbose build commands contain the selected C and C++ compiler executables | artifacts/m1/archlinux/20261222T083938Z-12380/logs/build-clang-release-graphics.log |
| ctest-clang-release-graphics | Smoke-tested | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/ctest-clang-release-graphics.log |
| install-clang-release-graphics | Installed | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/install-clang-release-graphics.log |
| graphics-runtime-core-wayland-clang-release-graphics | Runtime-verified | PASS | command exited 0 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-runtime-core-wayland-clang-release-graphics.log |
| Khronos validation core runtime summary clang-release-graphics | Runtime-verified | PASS | core presentation/input/EngineHost test completed with zero validation errors and 0 warnings | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-runtime-core-wayland-clang-release-graphics.log |
| graphics-window-manager-wayland-clang-release-graphics | Smoke-tested | SKIPPED | CTest marked the runtime test skipped because a compositor-dependent capability was not exercised; per-operation markers are retained | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-release-graphics.log |
| window-manager subtest resize-window-size clang-release-graphics | Runtime-verified | PASS | observed logical window size 307x357 (requested 479x484); resize event=yes; compositor/window manager adjusted the requested size; SDL accepted the size request | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-release-graphics.log |
| window-manager subtest resize-drawable-size clang-release-graphics | Runtime-verified | PASS | observed drawable size 307x357; swapchain generation 1 -> 2 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-release-graphics.log |
| window-manager subtest swapchain-recreation clang-release-graphics | Runtime-verified | PASS | observed drawable size 307x357; swapchain generation 1 -> 2 | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-release-graphics.log |
| window-manager subtest minimize clang-release-graphics | Runtime-verified | CAPABILITY_LIMITED | no minimized flag or zero drawable was observed within 5 seconds; request SDL accepted the request but no minimized state was observed | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-release-graphics.log |
| window-manager subtest restore clang-release-graphics | Runtime-verified | PENDING | restore transition cannot be exercised because the window never entered an observed minimized state | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-release-graphics.log |
| Khronos validation window-manager teardown clang-release-graphics | Runtime-verified | PASS | renderer teardown reported zero validation errors and 0 warnings; compositor operation statuses are recorded independently | artifacts/m1/archlinux/20261222T083938Z-12380/logs/graphics-window-manager-wayland-clang-release-graphics.log |
| physical GPU core frame presentation clang-release-graphics | Hardware-verified | PASS | core runtime test presented frames using an integrated/discrete Vulkan GPU; see capability JSON | artifacts/m1/archlinux/20261222T083938Z-12380/mengine-vulkan-capabilities-clang-release-graphics.json |
| Intel Tiger Lake-LP 8086:9a78 core Vulkan target | Hardware-verified | PASS | core runtime test completed on the exact requested Intel PCI device | artifacts/m1/archlinux/20261222T083938Z-12380/mengine-vulkan-capabilities-clang-release-graphics.json |
| X11/XWayland SDL runtime diagnostic | Runtime-verified | SKIPPED | set MENGINE_TEST_X11=1 with a working DISPLAY to run this separately |  |
| optional Intel desktop triangle screenshot | Hardware-verified | PENDING | optional visual archive item; screenshot is not a formal ADR-020 acceptance gate and none was supplied |  |
| AMD RADV physical GPU acceptance | Hardware-verified | PENDING | no AMD physical device was available to this run; source policy is vendor-neutral but RADV hardware is not verified |  |
| NVIDIA proprietary/NVK physical GPU acceptance | Hardware-verified | PENDING | no NVIDIA physical device was available to this run; proprietary and NVK hardware remain unverified |  |
| M1 baseline decision (ADR-026) | Acceptance baseline | ACCEPTED_BASELINE | M1 accepted for the Intel Linux Vulkan vertical slice; review this run for regressions if source/dependencies changed | docs/adr/ADR-026-m1-acceptance-reconciliation.md |

## Interpretation

- `PASS` means the recorded command exited successfully; it does not automatically imply hardware acceptance.
- `SKIPPED`, `BLOCKED`, `PENDING` and `CAPABILITY_LIMITED` are not passes. Compositor limitation affects only that subtest, not core presentation results.
- Both graphics CTests have a 150-second CTest TIMEOUT and an outer `timeout` guard; a timeout is always recorded as FAIL with partial logs retained.
- Check the `mengine-vulkan-capabilities-*.json` reports to distinguish Intel/AMD/NVIDIA physical GPUs from CPU/virtual Vulkan implementations.
- Wayland and optional X11/XWayland runs are recorded separately.
- This script never uses sudo or changes packages, drivers, or system configuration.
