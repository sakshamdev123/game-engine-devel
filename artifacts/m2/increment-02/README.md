# Earlier Increment 2 CPU verification evidence

This directory contains the earlier Debian core-only Increment 2 serializer/device-policy verification performed before the later request-evaluation regression test was added. Its CTest reports correctly show 9 tests per configuration for that source snapshot. They are historical and are superseded by the later fresh run at `artifacts/m2/failure-reconciliation/debian/20261222T115604Z/`, which records 10/10 CTests for GCC Debug, GCC Release, Clang Debug and Clang Release (40/40 total) and eight installed static/shared consumer runs.

This directory remains CPU-only. It contains no verified Vulkan/SDL graphics compile or runtime result. Use the later failure-reconciliation directory as the current Debian verification summary.
