# M2 Increment 1 — evidence index

This directory records only the completed portable RHI-contract increment and its CPU/core-only verification in Debian GNU/Linux 13 x86-64.

- `environment.txt`: OS, kernel, compiler/tool versions and graphics dependency availability.
- `commands-and-toolchain.txt`: exact configure/build/test/install/consumer command templates and actual compiler identities.
- `final-build-matrix.txt`: concise final results for all four compiler/configuration runs.
- `*-final-configure.log`, `*-final-build-verbose.log`, `*-final-ctest.log`, `*-final-ctest.xml`: definitive build and CTest evidence.
- `clang-release-final-build-resume.log`: completion of Clang Release after the initial wrapper timeout interrupted the first invocation.
- `*-final-install.log` and `*-installed-sdk-manifest.sha256`: clean Debug SDK installation records.
- `*-final-consumer-*.log`: independent installed static/shared downstream consumer configure, build and run logs.
- `development-note.txt`: corrected test fixture and verifier issues from initial development iterations.
- `arch-script-host-guard.stdout`: local Debian-only host-guard exercise. It is not Arch evidence.

## Result

GCC 14.2 Debug/Release and Clang 17 Debug/Release core-only builds produced static/shared SDK variants. Each configuration passed 6/6 CTests (24/24 executions total). Four compiler-matched installed SDK consumers built and ran.

## Explicit non-claims

This evidence does not establish SDL3/Vulkan graphics compilation, shader compilation, Vulkan runtime, software Vulkan, physical Intel GPU execution or Arch Linux verification. The graphics option was disabled because SDL3 and Vulkan development packages/headers are missing in this Debian environment. The accepted M1 Arch evidence remains separately preserved under `artifacts/m1/` and is not evidence for M2.
