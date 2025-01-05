ExternalProject_Add(cmsis
   GIT_REPOSITORY    https://github.com/ARM-software/CMSIS_6.git
   GIT_TAG          v6.1.0
   SOURCE_DIR       ${EXTERNAL_LIB_PATH}/cmsis
   BINARY_DIR       ${CMAKE_BINARY_DIR}/lib/cmsis
   CONFIGURE_COMMAND ""
   BUILD_COMMAND    ""
   INSTALL_COMMAND  ""
)

target_include_directories(${PROJECT_NAME} PRIVATE
   ${EXTERNAL_LIB_PATH}/cmsis/CMSIS/Core/Include
)

add_dependencies(${PROJECT_NAME} cmsis)