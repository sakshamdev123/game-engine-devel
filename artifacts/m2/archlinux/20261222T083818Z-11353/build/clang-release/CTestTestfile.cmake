# CMake generated Testfile for 
# Source directory: /home/peel/Music/MEngine
# Build directory: /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T083818Z-11353/build/clang-release
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test("mengine.core-input-lifecycle" "/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T083818Z-11353/build/clang-release/mengine_tests")
set_tests_properties("mengine.core-input-lifecycle" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T083818Z-11353/build/clang-release/mengine_tests" _BACKTRACE_TRIPLES "/home/peel/Music/MEngine/CMakeLists.txt;151;add_test;/home/peel/Music/MEngine/CMakeLists.txt;0;")
add_test("mengine.gpu-selection-policy" "/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T083818Z-11353/build/clang-release/mengine_gpu_selection_tests")
set_tests_properties("mengine.gpu-selection-policy" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T083818Z-11353/build/clang-release/mengine_gpu_selection_tests" _BACKTRACE_TRIPLES "/home/peel/Music/MEngine/CMakeLists.txt;156;add_test;/home/peel/Music/MEngine/CMakeLists.txt;0;")
add_test("mengine.rhi-portable-contracts" "/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T083818Z-11353/build/clang-release/mengine_rhi_contract_tests")
set_tests_properties("mengine.rhi-portable-contracts" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T083818Z-11353/build/clang-release/mengine_rhi_contract_tests" _BACKTRACE_TRIPLES "/home/peel/Music/MEngine/CMakeLists.txt;166;add_test;/home/peel/Music/MEngine/CMakeLists.txt;0;")
add_test("mengine.rhi-public-header-native-boundary" "/usr/bin/cmake" "-DMENGINE_PUBLIC_INCLUDE_DIR=/home/peel/Music/MEngine/include" "-P" "/home/peel/Music/MEngine/tests/rhi_cpu/check_public_header_boundary.cmake")
set_tests_properties("mengine.rhi-public-header-native-boundary" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "" _BACKTRACE_TRIPLES "/home/peel/Music/MEngine/CMakeLists.txt;167;add_test;/home/peel/Music/MEngine/CMakeLists.txt;0;")
add_test("mengine.c-abi-static" "/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T083818Z-11353/build/clang-release/mengine_c_api_tests")
set_tests_properties("mengine.c-abi-static" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T083818Z-11353/build/clang-release/mengine_c_api_tests" _BACKTRACE_TRIPLES "/home/peel/Music/MEngine/CMakeLists.txt;197;add_test;/home/peel/Music/MEngine/CMakeLists.txt;0;")
add_test("mengine.c-abi-shared" "/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T083818Z-11353/build/clang-release/mengine_c_api_shared_tests")
set_tests_properties("mengine.c-abi-shared" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T083818Z-11353/build/clang-release/mengine_c_api_shared_tests" _BACKTRACE_TRIPLES "/home/peel/Music/MEngine/CMakeLists.txt;203;add_test;/home/peel/Music/MEngine/CMakeLists.txt;0;")
