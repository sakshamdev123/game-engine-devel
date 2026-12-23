# Debian verification commands

All commands below ran in Debian GNU/Linux 13 x86-64, not on the user's Arch machine.

Compiler identity:

- GCC/G++: `/usr/bin/gcc`, `/usr/bin/g++`, GNU 14.2.0.
- Clang/Clang++: `/usr/local/swift/usr/bin/clang`, `/usr/local/swift/usr/bin/clang++`, Clang 17.0.0.
- CMake 3.31.6, Ninja 1.12.1.

Each configuration used a fresh build directory under this evidence run with `MENGINE_BUILD_GRAPHICS=OFF`, `MENGINE_BUILD_TESTS=ON`, `MENGINE_BUILD_SHARED=ON`.

Configure/build/test/install command pattern (replace `<cfg>` and `<compiler>` with the matching recorded configuration):

```bash
cmake -S . -B artifacts/m2/failure-reconciliation/debian/20261222T174500Z-debian-final/build/<cfg> -G Ninja \
  -DCMAKE_BUILD_TYPE=<Debug-or-Release> \
  -DCMAKE_C_COMPILER=<gcc-or-clang> -DCMAKE_CXX_COMPILER=<g++-or-clang++> \
  -DMENGINE_BUILD_GRAPHICS=OFF -DMENGINE_BUILD_TESTS=ON -DMENGINE_BUILD_SHARED=ON
cmake --build artifacts/m2/failure-reconciliation/debian/20261222T174500Z-debian-final/build/<cfg> --verbose -j2
ctest --test-dir artifacts/m2/failure-reconciliation/debian/20261222T174500Z-debian-final/build/<cfg> --output-on-failure --timeout 90 \
  --output-junit artifacts/m2/failure-reconciliation/debian/20261222T174500Z-debian-final/<cfg>-ctest.xml
cmake --install artifacts/m2/failure-reconciliation/debian/20261222T174500Z-debian-final/build/<cfg> \
  --prefix artifacts/m2/failure-reconciliation/debian/20261222T174500Z-debian-final/stage/<cfg>
```

Eight independent consumers then configured, built and ran from `examples/consumer-static` and `examples/consumer-shared`, against the matching install prefix and compiler. Exact commands and output are retained in each `*-consumer-*-{configure,build,run}.log` file.

Additional commands:

```bash
cmake --list-presets
bash -n scripts/archlinux_m2_increment02_verify.sh scripts/lib/mengine_m1_triangle_gate.sh tests/scripts/test_m1_triangle_gate.sh
bash tests/scripts/test_m1_triangle_gate.sh
python3 tests/validate_vulkan_capability_report.py examples/gpu_report/example-report.json
```

The Arch verifier was invoked on Debian with `MENGINE_RUN_M1_TRIANGLE=1` solely to check the host guard and environment capture. It correctly exited 2 before any graphics/build operations. Its evidence is in `artifacts/m2/script-host-guard/debian/20261222T130447Z-2747/` and is explicitly labelled Debian.
