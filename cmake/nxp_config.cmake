# config to select component, the format is CONFIG_USE_${component}
# Please refer to cmake files below to get available components:
#  ${SdkRootDirPath}/devices/MIMX8MN6/all_lib_device.cmake

set(MCUX_BUILD_TYPES debug release)
set(MCUX_SDK_PROJECT_NAME ${TARGET_NAME})

set(CONFIG_COMPILER gcc)
set(CONFIG_TOOLCHAIN armgcc)
set(CONFIG_USE_COMPONENT_CONFIGURATION false)
set(CONFIG_BOARD evkmimx8mn)
set(CONFIG_CORE cm7f)
set(CONFIG_DEVICE MIMX8MN5)
set(CONFIG_DEVICE_ID MIMX8MN5xxxJZ)
set(CONFIG_DSP NO_DSP)
set(CONFIG_FPU SP_FPU)
set(CONFIG_KIT evkmimx8mn)

set(CONFIG_USE_CMSIS_Include_core_cm true)
# set(CONFIG_USE_CMSIS_DSP_Include true)
# set(CONFIG_USE_CMSIS_Driver_Include_SPI true)
# set(CONFIG_USE_RTE_Device true)
set(CONFIG_USE_component_iuart_adapter true)
set(CONFIG_USE_component_lists true)

set(CONFIG_USE_device_MIMX8MN5_CMSIS true)
set(CONFIG_USE_device_MIMX8MN5_startup true)
set(CONFIG_USE_device_MIMX8MN5_system true)


set(CONFIG_USE_driver_clock true)
set(CONFIG_USE_driver_common true)
set(CONFIG_USE_driver_ecspi true)
set(CONFIG_USE_driver_ecspi_sdma true)
# set(CONFIG_USE_driver_cmsis_ecspi true)
set(RTE_SPI2_DMA_EN true)
set(CONFIG_USE_driver_ii2c true)
set(CONFIG_USE_driver_igpio true)
set(CONFIG_USE_driver_iuart true)
set(CONFIG_USE_driver_memory true)
set(CONFIG_USE_driver_mu true)
set(CONFIG_USE_driver_rdc true)
set(CONFIG_USE_driver_sdma true)
set(CONFIG_USE_driver_sai true)
set(CONFIG_USE_driver_sai_sdma true)

set(CONFIG_USE_middleware_multicore_rpmsg_lite true)
set(CONFIG_USE_middleware_multicore_rpmsg_lite_bm true)
set(CONFIG_USE_middleware_multicore_rpmsg_lite_imx8mn_m7_bm true)

set(CONFIG_USE_utilities_misc_utilities true)
set(CONFIG_USE_utility_assert_lite true)
set(CONFIG_USE_utility_debug_console_lite true)
set(CONFIG_USE_utility_str true)
