FetchContent_Declare(
   rpmsg-lite
   GIT_REPOSITORY https://github.com/nxp-mcuxpresso/rpmsg-lite.git
   GIT_TAG        v5.1.2
)

FetchContent_MakeAvailable(rpmsg-lite)

target_sources(${TARGET_NAME} PRIVATE
   ${rpmsg-lite_SOURCE_DIR}/lib/common/llist.c
   ${rpmsg-lite_SOURCE_DIR}/lib/rpmsg_lite/rpmsg_lite.c
   ${rpmsg-lite_SOURCE_DIR}/lib/rpmsg_lite/rpmsg_ns.c
   ${rpmsg-lite_SOURCE_DIR}/lib/virtio/virtqueue.c
   ${rpmsg-lite_SOURCE_DIR}/lib/rpmsg_lite/porting/environment/rpmsg_env_bm.c
   ${rpmsg-lite_SOURCE_DIR}/lib/rpmsg_lite/porting/platform/imx8mn_m7/rpmsg_platform.c
)

target_include_directories(${TARGET_NAME} PRIVATE
   ${CMAKE_SOURCE_DIR}/src/remoteproc
   ${rpmsg-lite_SOURCE_DIR}/lib/include
   ${rpmsg-lite_SOURCE_DIR}/lib/include/environment/bm
   ${rpmsg-lite_SOURCE_DIR}/lib/include/platform/imx8mn_m7
)