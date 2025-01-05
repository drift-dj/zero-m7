
# Cmake Settings
cmake_minimum_required(VERSION 3.19)
include(ExternalProject)

project(zero-m7 C CXX ASM)

# Set output paths
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/build/${CMAKE_BUILD_TYPE})
set(LIBRARY_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/build/${CMAKE_BUILD_TYPE})

# Include additional CMake files
include(${CMAKE_SOURCE_DIR}/cmake/flags.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/config.cmake)

# Configure presets
set(CMAKE_BUILD_TYPE "release" CACHE STRING "Build type" FORCE)
set(LIBRARY_TYPE "NEWLIB" CACHE STRING "Library type" FORCE)
set(LANGUAGE "C" CACHE STRING "Language" FORCE)
set(DEBUG_CONSOLE "UART" CACHE STRING "Debug console" FORCE)

add_subdirectory(${CMAKE_SOURCE_DIR}/src)

# External libraries
ExternalProject_Add(CMSIS
   GIT_REPOSITORY    https://github.com/ARM-software/CMSIS_6.git
   GIT_TAG          6.1.0
   SOURCE_DIR       ${CMAKE_BINARY_DIR}/cmsis-src
   BINARY_DIR       ${CMAKE_BINARY_DIR}/cmsis-build
   CONFIGURE_COMMAND ""  # CMSIS doesn't use CMake by default
   BUILD_COMMAND    ""   # Most CMSIS parts are header-only
   INSTALL_COMMAND  ""   # Skip install
)

# Make CMSIS headers available to your target 
target_include_directories(YourTarget PRIVATE
   ${CMAKE_BINARY_DIR}/cmsis-src/CMSIS/Core/Include
   # Add other CMSIS include paths as needed
)

# Make sure CMSIS is downloaded before building your target
add_dependencies(YourTarget CMSIS)

set(MCUX_DEVICE "MIMX8MN5")

# # Set compiler and linker flags
# set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -O0 -g")
# set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O0 -g")
# set(CMAKE_ASM_FLAGS_DEBUG "${CMAKE_ASM_FLAGS_DEBUG} -g")
# set(CMAKE_EXE_LINKER_FLAGS_DEBUG "${CMAKE_EXE_LINKER_FLAGS_DEBUG}")

# set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -O3")
# set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
# set(CMAKE_ASM_FLAGS_RELEASE "${CMAKE_ASM_FLAGS_RELEASE}")
# set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE}")

# # Set compiler and linker flags
# set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${FLAGS_C}")
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${FLAGS_CXX}")
# set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} ${FLAGS_ASM}")
# set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${FLAGS_LINKER}")