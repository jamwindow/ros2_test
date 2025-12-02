# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_kinetic_diff_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED kinetic_diff_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(kinetic_diff_FOUND FALSE)
  elseif(NOT kinetic_diff_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(kinetic_diff_FOUND FALSE)
  endif()
  return()
endif()
set(_kinetic_diff_CONFIG_INCLUDED TRUE)

# output package information
if(NOT kinetic_diff_FIND_QUIETLY)
  message(STATUS "Found kinetic_diff: 0.0.0 (${kinetic_diff_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'kinetic_diff' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT kinetic_diff_DEPRECATED_QUIET)
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(kinetic_diff_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${kinetic_diff_DIR}/${_extra}")
endforeach()
