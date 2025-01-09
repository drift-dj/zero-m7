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
	# project
	"${CMAKE_SOURCE_DIR}/src/display/display.c"
	"${CMAKE_SOURCE_DIR}/src/display/ssd1322/ssd1322.c"
	"${CMAKE_SOURCE_DIR}/src/hmi/hmi_state_enco.c"
	"${CMAKE_SOURCE_DIR}/src/hmi/hmi_state_pb.c"
	"${CMAKE_SOURCE_DIR}/src/hmi/hmi_state_pot.c"
	"${CMAKE_SOURCE_DIR}/src/hmi/hmi.c"
	"${CMAKE_SOURCE_DIR}/src/main.c"
	"${CMAKE_SOURCE_DIR}/src/pin_mux.c"
	"${CMAKE_SOURCE_DIR}/src/pin_mux.h"
	"${CMAKE_SOURCE_DIR}/src/remoteproc/rsc_table.c"
	"${CMAKE_SOURCE_DIR}/src/sdma/sdma.c"
   
   # nxp sdk
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/boards/evkmimx8mn/board.c"
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/boards/evkmimx8mn/clock_config.c"
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/devices/MIMX8MN5/drivers/fsl_iomuxc.h"
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/ecspi/fsl_ecspi.c"
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/ecspi/fsl_ecspi_sdma.c"
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/mu/fsl_mu.c"
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/sdma/fsl_sdma.c"
)

# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# Include Directories
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
target_include_directories(${TARGET_NAME} PRIVATE
   "${CMAKE_SOURCE_DIR}/src"
	"${CMAKE_SOURCE_DIR}/src/display"
	"${CMAKE_SOURCE_DIR}/src/display/ssd1322"
	# "${CMAKE_SOURCE_DIR}/src/gpio"
	"${CMAKE_SOURCE_DIR}/src/hmi"
	"${CMAKE_SOURCE_DIR}/src/remoteproc"

	"${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/common"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/ecspi"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/mu"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/sdma"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/boards/evkmimx8mn"
   	"${CMAKE_SOURCE_DIR}/lib/nxp/core/devices/MIMX8MN5"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/devices/MIMX8MN5/drivers"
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
# Set the output path for the binaries (.elf and .bin)
set(EXECUTABLE_OUTPUT_PATH "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${EXECUTABLE_OUTPUT_PATH})

# Add the directory to the files/folders to be cleaned when running clean rebuild or clean all
set_directory_properties(PROPERTIES ADDITIONAL_CLEAN_FILES 
	"${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
)

# Add the suffix .elf to the output file
set_target_properties(${TARGET_NAME} PROPERTIES
    SUFFIX ".elf"
)

# Add a custom command to be run postbuild to generate a binary file.
add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${TARGET_NAME}> ${EXECUTABLE_OUTPUT_PATH}/${TARGET_NAME}.bin
	COMMAND ${CMAKE_COMMAND} -E echo "Generated binary: ${EXECUTABLE_OUTPUT_PATH}/${TARGET_NAME}.bin"
	VERBATIM
)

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
