if(NOT DEFINED MENGINE_PUBLIC_INCLUDE_DIR OR NOT EXISTS "${MENGINE_PUBLIC_INCLUDE_DIR}")
    message(FATAL_ERROR "MENGINE_PUBLIC_INCLUDE_DIR must name the public include tree")
endif()

file(GLOB_RECURSE RHI_HEADERS
    "${MENGINE_PUBLIC_INCLUDE_DIR}/mengine/rendering/*.hpp")
if(NOT RHI_HEADERS)
    message(FATAL_ERROR "No public RHI headers were found")
endif()

set(NATIVE_INCLUDE_PATTERN "#[ \t]*include[ \t]*[<\"](vulkan/|SDL3/|SDL\\.h|GL/|GLES[23]?/|webgpu/|emscripten/)")
set(FOUND_NATIVE_INCLUDES "")
foreach(HEADER IN LISTS RHI_HEADERS)
    file(READ "${HEADER}" CONTENT)
    if(CONTENT MATCHES "${NATIVE_INCLUDE_PATTERN}")
        string(APPEND FOUND_NATIVE_INCLUDES "${HEADER}\n")
    endif()
endforeach()

if(FOUND_NATIVE_INCLUDES)
    message(FATAL_ERROR "Native graphics/platform SDK includes leaked into common RHI headers:\n${FOUND_NATIVE_INCLUDES}")
endif()
message(STATUS "Public RHI header boundary passed (${RHI_HEADERS})")
