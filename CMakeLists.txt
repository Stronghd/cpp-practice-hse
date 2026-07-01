cmake_minimum_required(VERSION 3.25)

project(shad-cpp0)

set(CMAKE_CXX_STANDARD             23)
set(CMAKE_MODULE_PATH              "${CMAKE_SOURCE_DIR}/cmake")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_EXPORT_COMPILE_COMMANDS  ON)

# clang-tidy issues
if(APPLE)
  execute_process(
    COMMAND xcrun --sdk macosx --show-sdk-path
    OUTPUT_VARIABLE CMAKE_OSX_SYSROOT
  )
  string(STRIP "${CMAKE_OSX_SYSROOT}" CMAKE_OSX_SYSROOT)
endif()

include(cmake/TestSolution.cmake)
include(cmake/BuildFlags.cmake)
include(cmake/FindFFTW.cmake)
include_directories(utils)

find_package(Catch REQUIRED)
find_package(PNG)
find_package(JPEG)
find_package(FFTW)

function(add_if_exists name)
  if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${name})
    add_subdirectory(${name})
  endif()
endfunction()

add_if_exists(private)

add_if_exists(multiplication)

add_if_exists(bin-pow)
add_if_exists(unique)
add_if_exists(polish-notation)
add_if_exists(word-count)
add_if_exists(long-sum)
add_if_exists(rle)
add_if_exists(diff-pairs)

add_if_exists(dungeon)

add_if_exists(find-last)
add_if_exists(fold)
add_if_exists(functors)

find_package(PNG)
if (${PNG_FOUND})
  add_if_exists(raytracer-debug)
  add_if_exists(raytracer-geom)
  add_if_exists(raytracer-reader)
  add_if_exists(raytracer)
  add_if_exists(raytracer-b2)
else()
  message(STATUS "raytracer disabled. PNG:${PNG_FOUND}")
endif()

add_if_exists(subsequence)

if (PNG_FOUND AND JPEG_FOUND AND FFTW_FOUND)
  add_if_exists(jpeg-decoder)
else()
  message(STATUS "jpeg-decoder disabled. PNG:${PNG_FOUND} JPEG:${JPEG_FOUND} FFTW:${FFTW_FOUND}")
endif()
