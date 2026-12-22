cmake_minimum_required(VERSION 3.25)
project(MEngine VERSION 0.1.0 LANGUAGES C CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(MENGINE_BUILD_GRAPHICS "Build the SDL3 + Vulkan 1.1 renderer and triangle example" OFF)
option(MENGINE_BUILD_TESTS "Build MEngine unit tests" ON)
option(MENGINE_BUILD_SHARED "Build the shared SDK variant in addition to static" ON)
option(MENGINE_BUILD_GRAPHICS_RUNTIME_TESTS "Build opt-in SDL3 + Vulkan software/hardware integration test" OFF)
option(MENGINE_WARNINGS_AS_ERRORS "Treat MEngine compiler warnings as errors" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

find_package(Threads REQUIRED)

set(MENGINE_SOURCES
    src/core/log.cpp
    src/core/engine.cpp
    src/core/c_api.cpp
)

if(MENGINE_BUILD_GRAPHICS)
    find_package(SDL3 3.2 CONFIG REQUIRED)
    find_package(Vulkan 1.1 REQUIRED)

    find_program(MENGINE_GLSLC_EXECUTABLE NAMES glslc NO_CMAKE_FIND_ROOT_PATH)
    find_program(MENGINE_GLSLANG_EXECUTABLE NAMES glslangValidator NO_CMAKE_FIND_ROOT_PATH)
    find_program(MENGINE_SPIRV_VAL_EXECUTABLE NAMES spirv-val NO_CMAKE_FIND_ROOT_PATH)
    if(NOT MENGINE_GLSLC_EXECUTABLE AND NOT MENGINE_GLSLANG_EXECUTABLE)
        message(FATAL_ERROR "M1 graphics requires glslc or glslangValidator to produce Vulkan 1.1 SPIR-V shaders")
    endif()

    set(MENGINE_SHADER_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/shaders")
    file(MAKE_DIRECTORY "${MENGINE_SHADER_OUTPUT_DIR}")
    set(MENGINE_VERTEX_SPV "${MENGINE_SHADER_OUTPUT_DIR}/triangle.vert.spv")
    set(MENGINE_FRAGMENT_SPV "${MENGINE_SHADER_OUTPUT_DIR}/triangle.frag.spv")

    if(MENGINE_GLSLC_EXECUTABLE)
        add_custom_command(OUTPUT "${MENGINE_VERTEX_SPV}"
            COMMAND "${MENGINE_GLSLC_EXECUTABLE}" --target-env=vulkan1.1 "${PROJECT_SOURCE_DIR}/shaders/triangle.vert" -o "${MENGINE_VERTEX_SPV}"
            DEPENDS shaders/triangle.vert VERBATIM)
        add_custom_command(OUTPUT "${MENGINE_FRAGMENT_SPV}"
            COMMAND "${MENGINE_GLSLC_EXECUTABLE}" --target-env=vulkan1.1 "${PROJECT_SOURCE_DIR}/shaders/triangle.frag" -o "${MENGINE_FRAGMENT_SPV}"
            DEPENDS shaders/triangle.frag VERBATIM)
        set(MENGINE_SHADER_COMPILER_NAME "glslc")
    else()
        add_custom_command(OUTPUT "${MENGINE_VERTEX_SPV}"
            COMMAND "${MENGINE_GLSLANG_EXECUTABLE}" -V --target-env vulkan1.1 "${PROJECT_SOURCE_DIR}/shaders/triangle.vert" -o "${MENGINE_VERTEX_SPV}"
            DEPENDS shaders/triangle.vert VERBATIM)
        add_custom_command(OUTPUT "${MENGINE_FRAGMENT_SPV}"
            COMMAND "${MENGINE_GLSLANG_EXECUTABLE}" -V --target-env vulkan1.1 "${PROJECT_SOURCE_DIR}/shaders/triangle.frag" -o "${MENGINE_FRAGMENT_SPV}"
            DEPENDS shaders/triangle.frag VERBATIM)
        set(MENGINE_SHADER_COMPILER_NAME "glslangValidator")
    endif()
    add_custom_target(mengine_shaders DEPENDS "${MENGINE_VERTEX_SPV}" "${MENGINE_FRAGMENT_SPV}")
    if(MENGINE_SPIRV_VAL_EXECUTABLE)
        add_custom_target(mengine_validate_shaders
            COMMAND "${MENGINE_SPIRV_VAL_EXECUTABLE}" --target-env vulkan1.1 "${MENGINE_VERTEX_SPV}"
            COMMAND "${MENGINE_SPIRV_VAL_EXECUTABLE}" --target-env vulkan1.1 "${MENGINE_FRAGMENT_SPV}"
            DEPENDS "${MENGINE_VERTEX_SPV}" "${MENGINE_FRAGMENT_SPV}"
            COMMENT "Validating triangle SPIR-V for Vulkan 1.1"
            VERBATIM)
        add_dependencies(mengine_shaders mengine_validate_shaders)
    else()
        message(STATUS "spirv-val was not found; SPIR-V validation will be skipped")
    endif()
    list(APPEND MENGINE_SOURCES
        src/platform/sdl3_window.cpp
        src/graphics/vulkan/vulkan_context.cpp
    )

    # Phase 0.1 requires independent graphics backend build targets. Keep the
    # Vulkan adapter and its private capability-report serializer in a separate
    # backend compilation target, then link its objects into the existing SDK
    # variants. Native Vulkan types remain private under src/.
    add_library(rhi_vulkan OBJECT
        src/graphics/vulkan/vulkan_backend.cpp
        src/graphics/vulkan/vulkan_capability_report.cpp
    )
    target_include_directories(rhi_vulkan PRIVATE
        "${PROJECT_SOURCE_DIR}/include"
        "${PROJECT_SOURCE_DIR}/src"
    )
    target_compile_features(rhi_vulkan PRIVATE cxx_std_20)
    target_compile_definitions(rhi_vulkan PRIVATE
        "MENGINE_BUILD_IDENTITY=\"${PROJECT_VERSION}-$<CONFIG>\"")
    target_link_libraries(rhi_vulkan PRIVATE SDL3::SDL3 Vulkan::Vulkan)
    set_target_properties(rhi_vulkan PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINES_HIDDEN YES)
    if(MSVC)
        target_compile_options(rhi_vulkan PRIVATE /W4 /permissive-)
    else()
        target_compile_options(rhi_vulkan PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
    endif()
endif()

function(mengine_configure_library target)
    target_compile_features(${target} PUBLIC cxx_std_20)
    target_include_directories(${target}
        PUBLIC
            $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
        PRIVATE
            "${PROJECT_SOURCE_DIR}/src"
    )
    target_link_libraries(${target} PRIVATE Threads::Threads)
    set_target_properties(${target} PROPERTIES
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINES_HIDDEN YES
    )
    if(MENGINE_BUILD_GRAPHICS)
        target_sources(${target} PRIVATE $<TARGET_OBJECTS:rhi_vulkan>)
        target_compile_definitions(${target} PRIVATE MENGINE_HAS_SDL3=1 MENGINE_HAS_VULKAN=1)
        target_link_libraries(${target} PRIVATE SDL3::SDL3 Vulkan::Vulkan)
    endif()
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive-)
        if(MENGINE_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
        if(MENGINE_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
    endif()
endfunction()

add_library(mengine_static STATIC ${MENGINE_SOURCES})
add_library(MEngine::Static ALIAS mengine_static)
set_target_properties(mengine_static PROPERTIES OUTPUT_NAME mengine_static EXPORT_NAME Static)
mengine_configure_library(mengine_static)

if(MENGINE_BUILD_SHARED)
    add_library(mengine_shared SHARED ${MENGINE_SOURCES})
    add_library(MEngine::Shared ALIAS mengine_shared)
    target_compile_definitions(mengine_shared PRIVATE MENGINE_SHARED_BUILD=1 MENGINE_C_SHARED=1 MENGINE_C_BUILD=1)
    target_compile_definitions(mengine_shared INTERFACE MENGINE_SHARED_USE=1 MENGINE_C_SHARED=1)
    set_target_properties(mengine_shared PROPERTIES
        OUTPUT_NAME mengine_shared
        VERSION ${PROJECT_VERSION}
        SOVERSION 0
        EXPORT_NAME Shared
    )
    mengine_configure_library(mengine_shared)
endif()

if(MENGINE_BUILD_GRAPHICS)
    add_executable(mengine_triangle examples/triangle/main.cpp)
    target_link_libraries(mengine_triangle PRIVATE mengine_static)
    target_compile_definitions(mengine_triangle PRIVATE
        MENGINE_TRIANGLE_VERTEX_SPV="${MENGINE_VERTEX_SPV}"
        MENGINE_TRIANGLE_FRAGMENT_SPV="${MENGINE_FRAGMENT_SPV}"
    )
    add_dependencies(mengine_triangle mengine_shaders)

    add_executable(mengine_gpu_report examples/gpu_report/main.cpp)
    target_include_directories(mengine_gpu_report PRIVATE "${PROJECT_SOURCE_DIR}/src")
    target_link_libraries(mengine_gpu_report PRIVATE mengine_static SDL3::SDL3 Vulkan::Vulkan)
    install(TARGETS mengine_gpu_report RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
    install(FILES docs/m2/schemas/vulkan-capability-report-v1.schema.json
        DESTINATION ${CMAKE_INSTALL_DATADIR}/mengine/schemas)
endif()

if(MENGINE_BUILD_TESTS)
    enable_testing()
    function(mengine_enable_test_assertions target)
        # CMake Release flags define NDEBUG; keep assert-based test suites active.
        if(MSVC)
            target_compile_options(${target} PRIVATE /UNDEBUG)
        else()
            target_compile_options(${target} PRIVATE -UNDEBUG)
        endif()
    endfunction()
    add_executable(mengine_tests tests/test_core.cpp)
    target_link_libraries(mengine_tests PRIVATE mengine_static)
    mengine_enable_test_assertions(mengine_tests)
    add_test(NAME mengine.core-input-lifecycle COMMAND mengine_tests)

    add_executable(mengine_gpu_selection_tests tests/test_gpu_selection.cpp)
    target_link_libraries(mengine_gpu_selection_tests PRIVATE mengine_static)
    mengine_enable_test_assertions(mengine_gpu_selection_tests)
    add_test(NAME mengine.gpu-selection-policy COMMAND mengine_gpu_selection_tests)

    add_executable(mengine_device_request_tests tests/test_device_request_evaluation.cpp)
    target_link_libraries(mengine_device_request_tests PRIVATE mengine_static)
    mengine_enable_test_assertions(mengine_device_request_tests)
    add_test(NAME mengine.device-request-evaluation COMMAND mengine_device_request_tests)

    add_executable(mengine_queue_family_selection_tests tests/test_queue_family_selection.cpp)
    target_link_libraries(mengine_queue_family_selection_tests PRIVATE mengine_static)
    mengine_enable_test_assertions(mengine_queue_family_selection_tests)
    add_test(NAME mengine.queue-family-selection COMMAND mengine_queue_family_selection_tests)

    add_executable(mengine_vulkan_report_json_tests
        tests/test_vulkan_capability_report.cpp
        src/graphics/vulkan/vulkan_capability_report.cpp)
    target_include_directories(mengine_vulkan_report_json_tests PRIVATE "${PROJECT_SOURCE_DIR}/src")
    target_compile_features(mengine_vulkan_report_json_tests PRIVATE cxx_std_20)
    mengine_enable_test_assertions(mengine_vulkan_report_json_tests)
    add_test(NAME mengine.vulkan-capability-report-serializer
        COMMAND mengine_vulkan_report_json_tests "${CMAKE_CURRENT_BINARY_DIR}/vulkan-capability-report-fixture.json")
    set_tests_properties(mengine.vulkan-capability-report-serializer PROPERTIES FIXTURES_SETUP vulkan_report_json)
    find_package(Python3 COMPONENTS Interpreter QUIET)
    if(Python3_Interpreter_FOUND)
        add_test(NAME mengine.vulkan-capability-report-json-valid
            COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tests/validate_vulkan_capability_report.py"
                    "${CMAKE_CURRENT_BINARY_DIR}/vulkan-capability-report-fixture.json")
        set_tests_properties(mengine.vulkan-capability-report-json-valid PROPERTIES FIXTURES_REQUIRED vulkan_report_json)
    endif()

    add_executable(mengine_rhi_contract_tests tests/rhi_cpu/test_rhi_contracts.cpp)
    target_link_libraries(mengine_rhi_contract_tests PRIVATE mengine_static)
    mengine_enable_test_assertions(mengine_rhi_contract_tests)
    if(MSVC)
        target_compile_options(mengine_rhi_contract_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(mengine_rhi_contract_tests PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
    endif()
    add_test(NAME mengine.rhi-portable-contracts COMMAND mengine_rhi_contract_tests)
    add_test(NAME mengine.rhi-public-header-native-boundary
        COMMAND ${CMAKE_COMMAND}
            -DMENGINE_PUBLIC_INCLUDE_DIR=${PROJECT_SOURCE_DIR}/include
            -P ${PROJECT_SOURCE_DIR}/tests/rhi_cpu/check_public_header_boundary.cmake)

    add_library(mengine_rhi_header_self_containment OBJECT
        tests/rhi_cpu/header_backend.cpp
        tests/rhi_cpu/header_error.cpp
        tests/rhi_cpu/header_capabilities.cpp
        tests/rhi_cpu/header_resource.cpp
        tests/rhi_cpu/header_device.cpp
        tests/rhi_cpu/header_execution.cpp
        tests/rhi_cpu/header_render_pass.cpp
        tests/rhi_cpu/header_pipeline.cpp
        tests/rhi_cpu/header_presentation.cpp
        tests/rhi_cpu/header_extensions.cpp
        tests/rhi_cpu/header_rhi.cpp
    )
    target_include_directories(mengine_rhi_header_self_containment PRIVATE "${PROJECT_SOURCE_DIR}/include")
    target_compile_features(mengine_rhi_header_self_containment PRIVATE cxx_std_20)
    if(MSVC)
        target_compile_options(mengine_rhi_header_self_containment PRIVATE /W4 /permissive-)
    else()
        target_compile_options(mengine_rhi_header_self_containment PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
    endif()

    add_executable(mengine_c_api_tests tests/test_c_api.c)
    target_link_libraries(mengine_c_api_tests PRIVATE mengine_static)
    mengine_enable_test_assertions(mengine_c_api_tests)
    set_target_properties(mengine_c_api_tests PROPERTIES LINKER_LANGUAGE CXX)
    add_test(NAME mengine.c-abi-static COMMAND mengine_c_api_tests)
    if(MENGINE_BUILD_SHARED)
        add_executable(mengine_c_api_shared_tests tests/test_c_api.c)
        target_link_libraries(mengine_c_api_shared_tests PRIVATE mengine_shared)
        mengine_enable_test_assertions(mengine_c_api_shared_tests)
        set_target_properties(mengine_c_api_shared_tests PROPERTIES LINKER_LANGUAGE CXX)
        add_test(NAME mengine.c-abi-shared COMMAND mengine_c_api_shared_tests)
    endif()
    if(MENGINE_BUILD_GRAPHICS AND MENGINE_BUILD_GRAPHICS_RUNTIME_TESTS)
        add_executable(mengine_graphics_runtime_tests tests/test_graphics_runtime.cpp)
        target_include_directories(mengine_graphics_runtime_tests PRIVATE "${PROJECT_SOURCE_DIR}/src")
        target_link_libraries(mengine_graphics_runtime_tests PRIVATE mengine_static SDL3::SDL3 Vulkan::Vulkan)
        mengine_enable_test_assertions(mengine_graphics_runtime_tests)
        target_compile_definitions(mengine_graphics_runtime_tests PRIVATE
            MENGINE_TEST_VERTEX_SPV="${MENGINE_VERTEX_SPV}"
            MENGINE_TEST_FRAGMENT_SPV="${MENGINE_FRAGMENT_SPV}"
        )
        add_dependencies(mengine_graphics_runtime_tests mengine_shaders)
        add_test(NAME mengine.graphics-runtime-core COMMAND mengine_graphics_runtime_tests)
        add_test(NAME mengine.graphics-window-manager COMMAND mengine_graphics_runtime_tests --window-manager)
        set_tests_properties(
            mengine.graphics-runtime-core
            PROPERTIES TIMEOUT 150 LABELS "requires-sdl3;requires-vulkan-surface;software-or-hardware"
        )
        set_tests_properties(
            mengine.graphics-window-manager
            PROPERTIES TIMEOUT 150 SKIP_RETURN_CODE 77
                       LABELS "requires-sdl3;requires-vulkan-surface;software-or-hardware"
        )
        add_test(NAME mengine.vulkan-gpu-report-headless
            COMMAND mengine_gpu_report --headless --output "${CMAKE_CURRENT_BINARY_DIR}/vulkan-capabilities-headless.json")
        set_tests_properties(mengine.vulkan-gpu-report-headless PROPERTIES TIMEOUT 60 SKIP_RETURN_CODE 77 LABELS "requires-vulkan-loader;physical-or-software")
        add_test(NAME mengine.vulkan-gpu-report-sdl-surface
            COMMAND mengine_gpu_report --output "${CMAKE_CURRENT_BINARY_DIR}/vulkan-capabilities-surface.json")
        set_tests_properties(mengine.vulkan-gpu-report-sdl-surface PROPERTIES TIMEOUT 60 SKIP_RETURN_CODE 77 LABELS "requires-sdl3;requires-vulkan-surface;physical-or-software")
    endif()
endif()

install(TARGETS mengine_static EXPORT MEngineTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
if(MENGINE_BUILD_SHARED)
    install(TARGETS mengine_shared EXPORT MEngineTargets
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    )
endif()
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT MEngineTargets NAMESPACE MEngine:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/MEngine)

if(MENGINE_BUILD_GRAPHICS)
    set(MENGINE_PACKAGE_HAS_GRAPHICS "TRUE")
else()
    set(MENGINE_PACKAGE_HAS_GRAPHICS "FALSE")
endif()
configure_package_config_file(
    cmake/MEngineConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/MEngineConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/MEngine
)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/MEngineConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/MEngineConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/MEngineConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/MEngine
)

message(STATUS "MEngine graphics: ${MENGINE_BUILD_GRAPHICS}")
if(MENGINE_BUILD_GRAPHICS)
    message(STATUS "MEngine shader compiler: ${MENGINE_SHADER_COMPILER_NAME}")
endif()
