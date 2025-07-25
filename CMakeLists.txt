# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# CMake configuration file for Drift DJ zero.
# https://driftdj.com/zero
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
cmake_minimum_required(VERSION 3.23)
set(CMAKE_GENERATOR "Ninja")
include(FetchContent)

# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# Project Definition / Settings
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
project(zero-m7
  VERSION 0.0.1
  DESCRIPTION "Cortex-M7 firmware for the NXP i.MX 8M Nano on the Drift DJ Zero"
  HOMEPAGE_URL "https://driftdj.com/zero"
  LANGUAGES C CXX ASM
)

# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# CMake Configuration
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# Build Options
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
set(LIBRARY_TYPE "NEWLIB" CACHE STRING "Library type" FORCE)
set(DEBUG_CONSOLE "UART" CACHE STRING "Debug console" FORCE)

# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# Executable
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# Generate a name for the output file based on the project name and version
# replace . with _ and convert to lowercase
string(TOLOWER "${PROJECT_NAME}_v${PROJECT_VERSION}_${CMAKE_BUILD_TYPE}" TARGET_NAME)
string(REPLACE "." "_" TARGET_NAME ${TARGET_NAME})
add_executable(${TARGET_NAME})

target_compile_definitions(${TARGET_NAME} PRIVATE
    DISPLAY_SSD1322
)

# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# Additional CMake Files
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
include(${CMAKE_SOURCE_DIR}/cmake/compiler_flags.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/nxp_config.cmake)

# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# Source Code Files
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
target_sources(${TARGET_NAME} PRIVATE
	# Zero Project Sources
	"${CMAKE_SOURCE_DIR}/src/audio/audio.c"
	"${CMAKE_SOURCE_DIR}/src/audio/audio_dac.c"
	"${CMAKE_SOURCE_DIR}/src/audio/audio_adc.c"
	"${CMAKE_SOURCE_DIR}/src/audio/driver/pcm1865.c"
	"${CMAKE_SOURCE_DIR}/src/audio/driver/pcm5122.c"
	"${CMAKE_SOURCE_DIR}/src/clock/clock.c"
	"${CMAKE_SOURCE_DIR}/src/display/display.c"
	"${CMAKE_SOURCE_DIR}/src/display/ssd1322/ssd1322.c"
	"${CMAKE_SOURCE_DIR}/src/hmi/hmi.c"
	"${CMAKE_SOURCE_DIR}/src/i2c/i2c.c"
	"${CMAKE_SOURCE_DIR}/src/main.c"
	"${CMAKE_SOURCE_DIR}/src/pinmux/pin_mux.c"
	"${CMAKE_SOURCE_DIR}/src/remoteproc/rsc_table.c"
	"${CMAKE_SOURCE_DIR}/src/sdma/sdma.c"

	   
	# NXP SDK Sources - these have been modified for use with Zero, 
	# but remain in the NXP SDK library directory to utilise the existing NXP CMake project files.

	# Note - if you need to add NXP driver sources then you use the appropriate config
	# option in cmake/nxp_config.cmake, for example `set(CONFIG_USE_driver_common true)`

	"${CMAKE_SOURCE_DIR}/lib/nxp/core/boards/evkmimx8mn/board.c"
)

# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# Include Directories
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
target_include_directories(${TARGET_NAME} PRIVATE
  "${CMAKE_SOURCE_DIR}/src"
	"${CMAKE_SOURCE_DIR}/src/audio"
	"${CMAKE_SOURCE_DIR}/src/audio/driver"
	"${CMAKE_SOURCE_DIR}/src/clock"	
	"${CMAKE_SOURCE_DIR}/src/display"
	"${CMAKE_SOURCE_DIR}/src/display/ssd1322"
	"${CMAKE_SOURCE_DIR}/src/gpio"
	"${CMAKE_SOURCE_DIR}/src/hmi"
	"${CMAKE_SOURCE_DIR}/src/i2c"
	"${CMAKE_SOURCE_DIR}/src/pinmux"
	"${CMAKE_SOURCE_DIR}/src/remoteproc"

	"${CMAKE_SOURCE_DIR}/lib"
)

# ------------------------------------------------------------------------------
# External Libraries
# ------------------------------------------------------------------------------
include(${CMAKE_SOURCE_DIR}/lib/nxp/core/all_devices.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/lib-cmsis-6.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/lib-rpmsg-lite.cmake)

# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# Pre/Post/Custom Build Commands
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #

# Configure the ELF output
set_target_properties(${TARGET_NAME} PROPERTIES
  SUFFIX ".elf"
  OUTPUT_NAME "${TARGET_NAME}"
)

# Check if CMAKE_RUNTIME_OUTPUT_DIRECTORY is set, if not set to the build directory
# This is to ensure that a parent project can override the output directory and still see the _bin target correctly
if(NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY)
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
endif()

# Create a custom target for the binary that becomes the primary output
add_custom_target(${TARGET_NAME}_bin ALL
  DEPENDS ${TARGET_NAME}
  COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${TARGET_NAME}> ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${TARGET_NAME}.bin
  BYPRODUCTS ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${TARGET_NAME}.bin
  COMMENT "Generating binary file: ${TARGET_NAME}.bin"
)

# Add the directory to the files/folders to be cleaned
set_directory_properties(PROPERTIES ADDITIONAL_CLEAN_FILES "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

# Add a post-build command to execute NXP mcux-fixelf utility.
# This utility is required to generate a binary that the MCU can boot
# if(DEFINED ENV{MCUX_FIXELF_PATH})
# 	message(STATUS "Post-process utility: $ENV{MCUX_FIXELF_PATH}")
	
# 	add_custom_command(
# 		TARGET ${TARGET_NAME} POST_BUILD
# 		WORKING_DIRECTORY ${EXECUTABLE_OUTPUT_PATH}
# 		COMMAND $ENV{MCUX_FIXELF_PATH} ${TARGET_NAME}.elf
# 		# COMMAND ${CMAKE_COMMAND} -E rename $<TARGET_FILE_NAME:${TARGET_NAME}> ${TARGET_NAME}.bin
# 		COMMAND ${CMAKE_COMMAND} -E echo "Generated binary: ${EXECUTABLE_OUTPUT_PATH}/${TARGET_NAME}.bin"
# 		VERBATIM
# 	)

# else()
# 	message(WARNING "MCUX_FIXELF_PATH not set")
# endif()