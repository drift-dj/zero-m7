if(NOT DEFINED FPU)  
    set(FPU "-mfloat-abi=hard -mfpu=fpv5-sp-d16")  
endif()  

if(NOT DEFINED SPECS)  
    set(SPECS "--specs=nano.specs --specs=nosys.specs")  
endif()  

if(NOT DEFINED DEBUG_CONSOLE_CONFIG)  
    set(DEBUG_CONSOLE_CONFIG "-DSDK_DEBUGCONSOLE=1")  
endif()  

set(COMMON_ASM_FLAGS " \
    -D__STARTUP_CLEAR_BSS \
    -D__STARTUP_INITIALIZE_NONCACHEDATA \
    -mcpu=cortex-m7 \
    -mthumb \
    ${FPU} \
")

set(COMMON_C_FLAGS " \
    -DCPU_MIMX8MN5CVPIZ \
    -DCPU_MIMX8MN5CVPIZ_cm7 \
    -DMCUXPRESSO_SDK \
    -DSDK_DELAY_USE_DWT \
    -fdata-sections \
    -ffunction-sections \
    -fdiagnostics-color \
    -fno-builtin \
    -fno-common \
    -mapcs \
    -mcpu=cortex-m7 \
    -MMD \
    -MP \
    -mthumb \
    -std=gnu99 \
    -Wall \
    -Wno-address-of-packed-member \
    ${DEBUG_CONSOLE_CONFIG} \
    ${FPU} \
")

set(COMMON_CXX_FLAGS " \
    -DCPU_MIMX8MN5CVPIZ \
    -DCPU_MIMX8MN5CVPIZ_cm7 \
    -DMCUXPRESSO_SDK \
    -fdata-sections \
    -ffunction-sections \
    -fdiagnostics-color \
    -fno-builtin \
    -fno-common \
    -fno-exceptions \
    -fno-rtti \
    -mapcs \
    -mcpu=cortex-m7 \
    -MMD \
    -MP \
    -mthumb \
    -Wall \
    -Wno-address-of-packed-member \
    ${DEBUG_CONSOLE_CONFIG} \
    ${FPU} \
")

set(COMMON_LINKER_FLAGS " \
    -fdata-sections \
    -ffunction-sections \
    -fdiagnostics-color \
    -fno-builtin \
    -fno-common \
    -mapcs \
    -mcpu=cortex-m7 \
    -mthumb \
    -Wall \
    -Wl,--print-memory-usage \
    -Xlinker --gc-sections \
    -Xlinker -Map=output.map \
    -Xlinker -static \
    -Xlinker -z \
    -Xlinker muldefs \
    ${FPU} \
    ${SPECS} \
    -T\"${CMAKE_SOURCE_DIR}/lib/nxp/core/devices/MIMX8MN5/gcc/MIMX8MN5xxxxx_cm7_ram.ld\" -static \
")

set(CMAKE_ASM_FLAGS_DEBUG " \
    ${CMAKE_ASM_FLAGS_DEBUG} \
    -DDEBUG \
    ${COMMON_ASM_FLAGS} \
")

set(CMAKE_ASM_FLAGS_RELEASE " \
    ${CMAKE_ASM_FLAGS_RELEASE} \
    -DNDEBUG \
    ${COMMON_ASM_FLAGS} \
")

set(CMAKE_C_FLAGS_DEBUG " \
    ${CMAKE_C_FLAGS_DEBUG} \
    -DDEBUG \
    -g \
    -O0 \
    ${COMMON_C_FLAGS} \
")

set(CMAKE_C_FLAGS_RELEASE " \
    ${CMAKE_C_FLAGS_RELEASE} \
    -DNDEBUG \
    -Os \
    ${COMMON_C_FLAGS} \
")

set(CMAKE_CXX_FLAGS_DEBUG " \
    ${CMAKE_CXX_FLAGS_DEBUG} \
    -DDEBUG \
    -g \
    -O0 \
    ${COMMON_CXX_FLAGS} \
")

set(CMAKE_CXX_FLAGS_RELEASE " \
    ${CMAKE_CXX_FLAGS_RELEASE} \
    -DNDEBUG \
    -Os \
    ${COMMON_CXX_FLAGS} \
")

set(CMAKE_EXE_LINKER_FLAGS_DEBUG " \
    ${CMAKE_EXE_LINKER_FLAGS_DEBUG} \
    -g \
    ${COMMON_LINKER_FLAGS} \
")

set(CMAKE_EXE_LINKER_FLAGS_RELEASE " \
    ${CMAKE_EXE_LINKER_FLAGS_RELEASE} \
    ${COMMON_LINKER_FLAGS} \
")
