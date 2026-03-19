IF(NOT DEFINED FPU)  
    SET(FPU "-mfloat-abi=hard -mfpu=fpv5-sp-d16")  
ENDIF()  

IF(NOT DEFINED SPECS)  
    SET(SPECS "--specs=nosys.specs")  
ENDIF()  

IF(NOT DEFINED DEBUG_CONSOLE_CONFIG)  
    SET(DEBUG_CONSOLE_CONFIG "-DSDK_DEBUGCONSOLE=1")  
ENDIF()  

SET(CMAKE_ASM_FLAGS_DEBUG " \
    ${CMAKE_ASM_FLAGS_DEBUG} \
    -DCPU_MCXW727CMFTA_cm33_core0 \
    -DMCXW727C_cm33_core0_SERIES \
    -D__STARTUP_CLEAR_BSS \
    -DMCUXPRESSO_SDK \
    -DBOARD_DBG_NBU_ENABLE=1 \
    -DECC_RAM_STCM8_INIT=1 \
    -include \
    ${ProjDirPath}/mcux_config.h \
    -include \
    ${ProjDirPath}/mcuxsdk_version.h \
    -mthumb \
    -mcpu=cortex-m33 \
    -g \
    ${FPU} \
")
SET(CMAKE_C_FLAGS_DEBUG " \
    ${CMAKE_C_FLAGS_DEBUG} \
    -DCPU_MCXW727CMFTA_cm33_core0 \
    -DMCXW727C_cm33_core0_SERIES \
    -D__STARTUP_CLEAR_BSS \
    -DDEBUG \
    -DMCUX_META_BUILD \
    -DMCUXPRESSO_SDK \
    -DBOARD_DBG_NBU_ENABLE=1 \
    -DGENERIC_LIST_LIGHT=1 \
    -DECC_RAM_STCM8_INIT=1 \
    -DMULTICORE_APP=1 \
    -DMCMGR_HANDLE_EXCEPTIONS=1 \
    -D__SEMIHOST_HARDFAULT_DISABLE=1 \
    -include \
    ${ProjDirPath}/mcux_config.h \
    -include \
    ${ProjDirPath}/mcuxsdk_version.h \
    --specs=nano.specs \
    -Wall \
    -fno-common \
    -ffunction-sections \
    -fdata-sections \
    -fno-builtin \
    -mthumb \
    -mapcs \
    -std=gnu99 \
    -Werror \
    -fstack-usage \
    -mcpu=cortex-m33 \
    -g \
    -O0 \
    ${FPU} \
    ${DEBUG_CONSOLE_CONFIG} \
")
SET(CMAKE_EXE_LINKER_FLAGS_DEBUG " \
    ${CMAKE_EXE_LINKER_FLAGS_DEBUG} \
    -Wall \
    -fno-common \
    -ffunction-sections \
    -fdata-sections \
    -fno-builtin \
    -mthumb \
    -mapcs \
    -Wl,--gc-sections \
    -Wl,-static \
    -Wl,--print-memory-usage \
    -Xlinker \
    -Map=output.map \
    -mcpu=cortex-m33 \
    -g \
    -Wl,--no-warn-rwx-segments \
    ${FPU} \
    ${SPECS} \
    -T\"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/gcc/mcxw727_cm33_core0_flash.ld\" -static \
")
