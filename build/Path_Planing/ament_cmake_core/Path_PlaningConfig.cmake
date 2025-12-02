# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_Path_Planing_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED Path_Planing_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(Path_Planing_FOUND FALSE)
  elseif(NOT Path_Planing_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(Path_Planing_FOUND FALSE)
  endif()
  return()
endif()
set(_Path_Planing_CONFIG_INCLUDED TRUE)

# output package information
if(NOT Path_Planing_FIND_QUIETLY)
  message(STATUS "Found Path_Planing: 0.0.0 (${Path_Planing_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'Path_Planing' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT Path_Planing_DEPRECATED_QUIET)
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(Path_Planing_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${Path_Planing_DIR}/${_extra}")
endforeach()
