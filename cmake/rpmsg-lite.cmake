ExternalProject_Add(rpmsg-lite
   GIT_REPOSITORY    https://github.com/nxp-mcuxpresso/rpmsg-lite.git
   GIT_TAG          v5.1.2
   SOURCE_DIR       ${EXTERNAL_LIB_PATH}/rpmsg-lite
   BINARY_DIR       ${CMAKE_BINARY_DIR}/lib/rpmsg-lite
   CONFIGURE_COMMAND ""
   BUILD_COMMAND    ""
   INSTALL_COMMAND  ""
)

target_include_directories(${PROJECT_NAME} PRIVATE
   ${EXTERNAL_LIB_PATH}/rpmsg-lite/lib/include
   ${EXTERNAL_LIB_PATH}/rpmsg-lite/lib/include/environment/bm
   ${EXTERNAL_LIB_PATH}/rpmsg-lite/lib/include/platform/imx8mn_m7

)

add_dependencies(${PROJECT_NAME} rpmsg-lite)