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
# set(CMAKE_BUILD_TYPE "release" CACHE STRING "Build type" FORCE)

# # ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# # Variables
# # ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/build/${CMAKE_BUILD_TYPE})

# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# Build Options
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
set(LIBRARY_TYPE "NEWLIB" CACHE STRING "Library type" FORCE)
set(DEBUG_CONSOLE "UART" CACHE STRING "Debug console" FORCE)

# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
# Executable
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #
string(TOLOWER "${PROJECT_NAME}_v${PROJECT_VERSION}_${CMAKE_BUILD_TYPE}" TARGET_NAME)
add_executable(${TARGET_NAME})

set_target_properties(${TARGET_NAME} PROPERTIES
    SUFFIX ".elf"
)

target_compile_definitions(${TARGET_NAME} PRIVATE
    DISPLAY_SSD1322
)

# # Set a default build type if none was specified
# set(default_build_type "RelWithDebInfo")
# if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
#   message(STATUS "Setting build type to '${default_build_type}' as none was specified.")
#   set(CMAKE_BUILD_TYPE "${default_build_type}" CACHE
#       STRING "Choose the type of build."
#       FORCE
#   )
#   # Set the possible values of build type for cmake-gui/ccmake
#   set_property(CACHE CMAKE_BUILD_TYPE
#     PROPERTY STRINGS "Debug" "Release" "MinSizeRel" "RelWithDebInfo"
#   )
# endif()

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
# Archived for now
# ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ #

# IF(NOT DEFINED TARGET_LINK_SYSTEM_LIBRARIES)  
#     SET(TARGET_LINK_SYSTEM_LIBRARIES "-lm -lc -lgcc -lnosys")  
# ENDIF()  

# TARGET_LINK_LIBRARIES(${PROJECT_NAME} PRIVATE -Wl,--start-group)

# target_link_libraries(${PROJECT_NAME} PRIVATE ${TARGET_LINK_SYSTEM_LIBRARIES})

# TARGET_LINK_LIBRARIES(${PROJECT_NAME} PRIVATE -Wl,--end-group)

# ADD_CUSTOM_COMMAND(TARGET ${PROJECT_NAME} POST_BUILD COMMAND ${CMAKE_OBJCOPY}
# -Obinary ${EXECUTABLE_OUTPUT_PATH}/${PROJECT_NAME} ${EXECUTABLE_OUTPUT_PATH}/zero-m7.bin)

# set_target_properties(${PROJECT_NAME} PROPERTIES ADDITIONAL_CLEAN_FILES "output.map;${EXECUTABLE_OUTPUT_PATH}/zero-m7.bin")

# Post-process utility
# add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
#     COMMAND ${POSTPROCESS_UTILITY} $<TARGET_FILE:${PROJECT_NAME}>
# )