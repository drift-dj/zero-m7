# FetchContent_Declare(
#   mri
#   GIT_REPOSITORY https://github.com/adamgreen/mri.git
#   GIT_TAG        master
# )

# set(MRI_BOARD "imx8nm" CACHE STRING "NXP IMX8 Nano M7")

# FetchContent_GetProperties(mri)
# FetchContent_MakeAvailable(mri)

# add_custom_target(mri_custom
#     # First, copy the custom board files to MRI's boards directory
#     COMMAND ${CMAKE_COMMAND} -E make_directory ${mri_SOURCE_DIR}/boards/${MRI_BOARD}
#     COMMAND ${CMAKE_COMMAND} -E copy_if_different
#         ${CMAKE_CURRENT_SOURCE_DIR}/lib/mri/board.c
#         ${CMAKE_CURRENT_SOURCE_DIR}/lib/mri/board.h
#         ${CMAKE_CURRENT_SOURCE_DIR}/lib/mri/platform_config.h
#         ${mri_SOURCE_DIR}/boards/${MRI_BOARD}/
    
#     # Add the board to MRI's Makefile
#     COMMAND ${CMAKE_COMMAND} -E echo "
# # ${MRI_BOARD} board
# $$(eval $$(call armv7m_module,${MRI_BOARD},boards/${MRI_BOARD}))
# $$(eval $$(call make_board_library,${MRI_BOARD}_1,libmri_${MRI_BOARD}.a,\\
#                                  CORE_FPU SEMIHOST_FPU ARMV7M_FPU NATIVE_MEM_FPU ${MRI_BOARD}_FPU,\\
#                                  cmsis/YOUR_MCU))" >> ${mri_SOURCE_DIR}/Makefile
    
#     # Build MRI
#     COMMAND make
#     WORKING_DIRECTORY ${mri_SOURCE_DIR}
# )

# # Create an imported library target for MRI
# add_library(mri STATIC IMPORTED GLOBAL)
# set_property(TARGET mri PROPERTY IMPORTED_LOCATION 
#     ${mri_SOURCE_DIR}/lib/armv7-m/libmri_${MRI_BOARD}.a)

# # Make sure MRI is built before we try to use it
# add_dependencies(mri mri_with_custom_board)

set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -DMRI_DEBUGGER_ENABLE")
