
# Cmake Settings
cmake_minimum_required(VERSION 3.23)
include(ExternalProject)

project(zero-m7 C CXX ASM)
add_executable(${PROJECT_NAME})

# Set output paths for compilation
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/build/${CMAKE_BUILD_TYPE})
set(LIBRARY_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/build/${CMAKE_BUILD_TYPE})
set(EXTERNAL_LIB_PATH ${CMAKE_SOURCE_DIR}/lib)

# Include additional CMake files
include(${CMAKE_SOURCE_DIR}/cmake/compiler_flags.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/nxp_config.cmake)



# Configure presets
set(CMAKE_BUILD_TYPE "release" CACHE STRING "Build type" FORCE)
set(LIBRARY_TYPE "NEWLIB" CACHE STRING "Library type" FORCE)
set(LANGUAGE "C" CACHE STRING "Language" FORCE)
set(DEBUG_CONSOLE "UART" CACHE STRING "Debug console" FORCE)

# Add subdirectories


include(${CMAKE_SOURCE_DIR}/lib/nxp/core/all_devices.cmake)
# include(${CMAKE_SOURCE_DIR}/lib/nxp/core/devices/MIMX8MN5/all_lib_device.cmake)

# Add source files
target_sources(${PROJECT_NAME} PRIVATE
	# Project Source Files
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
   
   # NXP SDK Source Files
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/boards/evkmimx8mn/board.c"
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/boards/evkmimx8mn/clock_config.c"
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/devices/MIMX8MN5/drivers/fsl_iomuxc.h"
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/ecspi/fsl_ecspi.c"
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/ecspi/fsl_ecspi_sdma.c"
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/mu/fsl_mu.c"
   "${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/sdma/fsl_sdma.c"

   # "${CMAKE_SOURCE_DIR}/lib/nxp/middleware/multicore/rpmsg_lite/lib/common/llist.c"
   # "${CMAKE_SOURCE_DIR}/lib/nxp/middleware/multicore/rpmsg_lite/lib/rpmsg_lite/rpmsg_lite.c"
   # "${CMAKE_SOURCE_DIR}/lib/nxp/middleware/multicore/rpmsg_lite/lib/rpmsg_lite/rpmsg_ns.c"
   # "${CMAKE_SOURCE_DIR}/lib/nxp/middleware/multicore/rpmsg_lite/lib/virtio/virtqueue.c"
   # "${CMAKE_SOURCE_DIR}/lib/nxp/middleware/multicore/rpmsg_lite/lib/rpmsg_lite/porting/environment/rpmsg_env_bm.c"
   # "${CMAKE_SOURCE_DIR}/lib/nxp/middleware/multicore/rpmsg_lite/lib/rpmsg_lite/porting/platform/imx8mn_m7/rpmsg_platform.c"
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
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
	# "${CMAKE_SOURCE_DIR}/lib/nxp/middleware/multicore/rpmsg_lite/lib/include"
	# "${CMAKE_SOURCE_DIR}/lib/nxp/middleware/multicore/rpmsg_lite/lib/include/environment/bm"
	# "${CMAKE_SOURCE_DIR}/lib/nxp/middleware/multicore/rpmsg_lite/lib/include/platform/imx8mn_m7"
)

# Set elf file name
set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "${PROJECT_NAME}.elf")

target_compile_definitions(
    ${PROJECT_NAME}
    PRIVATE
    DISPLAY_SSD1322
)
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

# ------------------------------------------------------------------------------
# External libraries
# ------------------------------------------------------------------------------
include(${CMAKE_SOURCE_DIR}/cmake/cmsis-6.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/rpmsg-lite.cmake)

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