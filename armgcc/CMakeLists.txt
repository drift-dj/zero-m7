# CROSS COMPILER SETTING
SET(CMAKE_SYSTEM_NAME Generic)
CMAKE_MINIMUM_REQUIRED (VERSION 3.10.0)

# ENABLE ASM
ENABLE_LANGUAGE(ASM)

# CURRENT DIRECTORY
SET(ProjDirPath ${CMAKE_CURRENT_SOURCE_DIR})


SET(EXECUTABLE_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})
SET(LIBRARY_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})

project(zero-m7)
set(MCUX_BUILD_TYPES debug release)
set(MCUX_SDK_PROJECT_NAME zero-m7.elf)


include(${ProjDirPath}/flags.cmake)
include(${ProjDirPath}/config.cmake)

add_executable(${MCUX_SDK_PROJECT_NAME} 
    "${ProjDirPath}/../src/main.c"
    "${ProjDirPath}/../src/pin_mux.c"
    "${ProjDirPath}/../src/pin_mux.h"
    "${ProjDirPath}/../src/display/display.c"
    "${ProjDirPath}/../src/display/ssd1322/ssd1322.c"
    "${ProjDirPath}/../src/hmi/hmi.c"
    "${ProjDirPath}/../src/hmi/hmi_state_enco.c"
    "${ProjDirPath}/../src/hmi/hmi_state_pb.c"
    "${ProjDirPath}/../src/hmi/hmi_state_pot.c"
    "${ProjDirPath}/../src/i2c/i2c.c"
    "${ProjDirPath}/../src/remoteproc/rsc_table.c"
    "${ProjDirPath}/../src/sdma/sdma.c"

    "${SdkRootDirPath}/core/boards/evkmimx8mn/board.c"
    "${SdkRootDirPath}/core/boards/evkmimx8mn/board.h"
    "${SdkRootDirPath}/core/boards/evkmimx8mn/clock_config.c"
    "${SdkRootDirPath}/core/boards/evkmimx8mn/clock_config.h"
    "${SdkRootDirPath}/core/devices/MIMX8MN5/drivers/fsl_iomuxc.h"
    "${SdkRootDirPath}/core/drivers/ecspi/fsl_ecspi.c"
    "${SdkRootDirPath}/core/drivers/ecspi/fsl_ecspi_sdma.c"
    "${SdkRootDirPath}/core/drivers/ii2c/fsl_i2c.c"
    "${SdkRootDirPath}/core/drivers/mu/fsl_mu.c"
    "${SdkRootDirPath}/core/drivers/sdma/fsl_sdma.c"

    "${SdkRootDirPath}/middleware/multicore/rpmsg_lite/lib/common/llist.c"
    "${SdkRootDirPath}/middleware/multicore/rpmsg_lite/lib/rpmsg_lite/rpmsg_lite.c"
    "${SdkRootDirPath}/middleware/multicore/rpmsg_lite/lib/rpmsg_lite/rpmsg_ns.c"
    "${SdkRootDirPath}/middleware/multicore/rpmsg_lite/lib/virtio/virtqueue.c"
    "${SdkRootDirPath}/middleware/multicore/rpmsg_lite/lib/rpmsg_lite/porting/environment/rpmsg_env_bm.c"
    "${SdkRootDirPath}/middleware/multicore/rpmsg_lite/lib/rpmsg_lite/porting/platform/imx8mn_m7/rpmsg_platform.c"
)

target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE
    ${ProjDirPath}/../src
    ${ProjDirPath}/../src/display
    ${ProjDirPath}/../src/display/ssd1322
    # ${ProjDirPath}/../src/gpio
    ${ProjDirPath}/../src/hmi
    ${ProjDirPath}/../src/i2c
    ${ProjDirPath}/../src/remoteproc

    ${SdkRootDirPath}/core/drivers/ecspi
    ${SdkRootDirPath}/core/drivers/ii2c
    ${SdkRootDirPath}/core/drivers/mu
    ${SdkRootDirPath}/core/drivers/sdma
    ${SdkRootDirPath}/core/boards/evkmimx8mn
    ${SdkRootDirPath}/core/devices/MIMX8MN5/drivers
    ${SdkRootDirPath}/middleware/multicore/rpmsg_lite/lib/include
    ${SdkRootDirPath}/middleware/multicore/rpmsg_lite/lib/include/environment/bm
    ${SdkRootDirPath}/middleware/multicore/rpmsg_lite/lib/include/platform/imx8mn_m7

    ${SdkRootDirPath}/core/CMSIS/Core/Include
)

include(${SdkRootDirPath}/core/devices/MIMX8MN5/all_lib_device.cmake)

target_compile_definitions(
    ${MCUX_SDK_PROJECT_NAME}
    PUBLIC
    DISPLAY_SSD1322
)
IF(NOT DEFINED TARGET_LINK_SYSTEM_LIBRARIES)  
    SET(TARGET_LINK_SYSTEM_LIBRARIES "-lm -lc -lgcc -lnosys")  
ENDIF()  

TARGET_LINK_LIBRARIES(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--start-group)

target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE ${TARGET_LINK_SYSTEM_LIBRARIES})

TARGET_LINK_LIBRARIES(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--end-group)

ADD_CUSTOM_COMMAND(TARGET ${MCUX_SDK_PROJECT_NAME} POST_BUILD COMMAND ${CMAKE_OBJCOPY}
-Obinary ${EXECUTABLE_OUTPUT_PATH}/${MCUX_SDK_PROJECT_NAME} ${EXECUTABLE_OUTPUT_PATH}/zero-m7.bin)

set_target_properties(${MCUX_SDK_PROJECT_NAME} PROPERTIES ADDITIONAL_CLEAN_FILES "output.map;${EXECUTABLE_OUTPUT_PATH}/zero-m7.bin")

