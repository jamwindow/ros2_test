# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_Kinetic_Diff_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED Kinetic_Diff_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(Kinetic_Diff_FOUND FALSE)
  elseif(NOT Kinetic_Diff_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(Kinetic_Diff_FOUND FALSE)
  endif()
  return()
endif()
set(_Kinetic_Diff_CONFIG_INCLUDED TRUE)

# output package information
if(NOT Kinetic_Diff_FIND_QUIETLY)
  message(STATUS "Found Kinetic_Diff: 0.0.0 (${Kinetic_Diff_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'Kinetic_Diff' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT Kinetic_Diff_DEPRECATED_QUIET)
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(Kinetic_Diff_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${Kinetic_Diff_DIR}/${_extra}")
endforeach()
