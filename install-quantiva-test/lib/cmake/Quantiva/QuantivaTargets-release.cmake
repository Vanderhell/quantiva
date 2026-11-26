#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "Quantiva::Quantiva" for configuration "Release"
set_property(TARGET Quantiva::Quantiva APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(Quantiva::Quantiva PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "C"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libquantiva.a"
  )

list(APPEND _cmake_import_check_targets Quantiva::Quantiva )
list(APPEND _cmake_import_check_files_for_Quantiva::Quantiva "${_IMPORT_PREFIX}/lib/libquantiva.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
