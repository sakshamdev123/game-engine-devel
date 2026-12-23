# Debian-only host-guard verification

This directory was produced by running `scripts/archlinux_m2_increment02_verify.sh` in the assistant's Debian 13 x86-64 development workspace with `MENGINE_RUN_M1_TRIANGLE=1` in the environment. The script captured the variable, rejected the non-Arch host with exit code 2, and did not execute any Arch build or GPU test. This is script/host-guard evidence only, not Arch verification.
