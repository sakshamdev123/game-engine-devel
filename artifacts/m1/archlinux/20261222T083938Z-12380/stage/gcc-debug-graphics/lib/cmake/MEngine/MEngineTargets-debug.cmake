#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "MEngine::Static" for configuration "Debug"
set_property(TARGET MEngine::Static APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(MEngine::Static PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_DEBUG "CXX"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/libmengine_static.a"
  )

list(APPEND _cmake_import_check_targets MEngine::Static )
list(APPEND _cmake_import_check_files_for_MEngine::Static "${_IMPORT_PREFIX}/lib/libmengine_static.a" )

# Import target "MEngine::Shared" for configuration "Debug"
set_property(TARGET MEngine::Shared APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(MEngine::Shared PROPERTIES
  IMPORTED_LINK_DEPENDENT_LIBRARIES_DEBUG "SDL3::SDL3-shared"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/libmengine_shared.so.0.1.0"
  IMPORTED_SONAME_DEBUG "libmengine_shared.so.0"
  )

list(APPEND _cmake_import_check_targets MEngine::Shared )
list(APPEND _cmake_import_check_files_for_MEngine::Shared "${_IMPORT_PREFIX}/lib/libmengine_shared.so.0.1.0" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
