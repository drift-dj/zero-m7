FetchContent_Declare(
   cmsis6
   GIT_REPOSITORY https://github.com/ARM-software/CMSIS_6.git
   GIT_TAG        v6.1.0
)

FetchContent_MakeAvailable(cmsis6)

target_include_directories(${TARGET_NAME} PRIVATE
   ${cmsis6_SOURCE_DIR}/CMSIS/Core/Include
)