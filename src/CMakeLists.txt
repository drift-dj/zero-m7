add_executable(${PROJECT_NAME})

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
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/boards/evkmimx8mn/board.h"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/boards/evkmimx8mn/clock_config.c"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/boards/evkmimx8mn/clock_config.h"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/devices/MIMX8MN5/drivers/fsl_iomuxc.h"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/ecspi/fsl_ecspi_sdma.c"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/ecspi/fsl_ecspi.c"
)

include(${CMAKE_SOURCE_DIR}/lib/nxp/core/all_devices.cmake)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
	"${CMAKE_SOURCE_DIR}/src/display"
	"${CMAKE_SOURCE_DIR}/src/display/ssd1322"
	# "${CMAKE_SOURCE_DIR}/src/gpio"
	"${CMAKE_SOURCE_DIR}/src/hmi"
	"${CMAKE_SOURCE_DIR}/src/remoteproc"

	"${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/ecspi"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/mu"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/drivers/sdma"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/boards/evkmimx8mn"
    "${CMAKE_SOURCE_DIR}/lib/nxp/core/devices/MIMX8MN5"
	"${CMAKE_SOURCE_DIR}/lib/nxp/core/devices/MIMX8MN5/drivers"
	"${CMAKE_SOURCE_DIR}/lib/nxp/middleware/multicore/rpmsg_lite/lib/include"
	"${CMAKE_SOURCE_DIR}/lib/nxp/middleware/multicore/rpmsg_lite/lib/include/environment/bm"
	"${CMAKE_SOURCE_DIR}/lib/nxp/middleware/multicore/rpmsg_lite/lib/include/platform/imx8mn_m7"
)

# Set elf file name
set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "${PROJECT_NAME}.elf")


# target_compile_definitions(
#     ${PROJECT_NAME}
#     PUBLIC
#     DISPLAY_SSD1322
# )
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
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${POSTPROCESS_UTILITY} $<TARGET_FILE:${PROJECT_NAME}>
)