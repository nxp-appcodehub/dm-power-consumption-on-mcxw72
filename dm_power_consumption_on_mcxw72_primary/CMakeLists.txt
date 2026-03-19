# CROSS COMPILER SETTING
set(CMAKE_SYSTEM_NAME Generic)
cmake_minimum_required(VERSION 3.10.0)

if (NOT DEFINED SdkRootDirPath)
    SET(SdkRootDirPath ${CMAKE_CURRENT_LIST_DIR})
endif()

include(${CMAKE_CURRENT_LIST_DIR}/config.cmake)
include(${SdkRootDirPath}/cmake/toolchain/toolchain.cmake)

# THE VERSION NUMBER
SET (MCUXPRESSO_CMAKE_FORMAT_MAJOR_VERSION 2)
SET (MCUXPRESSO_CMAKE_FORMAT_MINOR_VERSION 0)

include(ide_overrides.cmake OPTIONAL)

if(CMAKE_SCRIPT_MODE_FILE)
  message("${MCUXPRESSO_CMAKE_FORMAT_MAJOR_VERSION}")
  return()
endif()


set(CMAKE_EXECUTABLE_LIBRARY_PREFIX)
set(CMAKE_EXECUTABLE_LIBRARY_SUFFIX)

# CURRENT DIRECTORY
set(ProjDirPath ${CMAKE_CURRENT_SOURCE_DIR})

set(EXECUTABLE_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})
set(LIBRARY_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})


project(dm_power_consumption_primary)

enable_language(ASM)

set(MCUX_BUILD_TYPES debug)

set(EXECUTABLE_OUTPUT_PATH ${ProjDirPath})
set(LIBRARY_OUTPUT_PATH ${ProjDirPath})
set(MCUX_SDK_PROJECT_NAME dm_power_consumption_primary.elf)

include(${ProjDirPath}/flags.cmake)

add_executable(${MCUX_SDK_PROJECT_NAME} 
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/system_MCXW727C_cm33_core0.c"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/gcc/startup_MCXW727C_cm33_core0.S"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/drivers/fsl_clock.c"
"${ProjDirPath}/examples/_boards/frdmmcxw72/board.c"
"${ProjDirPath}/examples/_boards/frdmmcxw72/clock_config.c"
"${ProjDirPath}/examples/_boards/frdmmcxw72/multicore_examples/dm_power_consumption/cm33_core0/pin_mux.c"
"${ProjDirPath}/examples/_boards/frdmmcxw72/multicore_examples/dm_power_consumption/cm33_core0/hardware_init.c"
"${ProjDirPath}/drivers/ccm32k/fsl_ccm32k.c"
"${ProjDirPath}/drivers/ce/fsl_ce.c"
"${ProjDirPath}/drivers/ce/fsl_ce.h"
"${ProjDirPath}/drivers/ce/fsl_ce_basic.c"
"${ProjDirPath}/drivers/ce/fsl_ce_basic.h"
"${ProjDirPath}/drivers/ce/fsl_ce_cmd.c"
"${ProjDirPath}/drivers/ce/fsl_ce_cmd.h"
"${ProjDirPath}/drivers/ce/fsl_ce_cmsis.c"
"${ProjDirPath}/drivers/ce/fsl_ce_cmsis.h"
"${ProjDirPath}/drivers/ce/fsl_ce_if.h"
"${ProjDirPath}/drivers/ce/fsl_ce_matrix.c"
"${ProjDirPath}/drivers/ce/fsl_ce_matrix.h"
"${ProjDirPath}/drivers/ce/fsl_ce_transform.c"
"${ProjDirPath}/drivers/ce/fsl_ce_transform.h"
"${ProjDirPath}/drivers/ce/firmware/ce_kw47_mcxw72.txt"
"${ProjDirPath}/drivers/cmc/fsl_cmc.c"
"${ProjDirPath}/drivers/common/fsl_common.c"
"${ProjDirPath}/drivers/common/fsl_common_arm.c"
"${ProjDirPath}/drivers/crc/fsl_crc.c"
"${ProjDirPath}/drivers/gpio/fsl_gpio.c"
"${ProjDirPath}/drivers/imu/fsl_imu.c"
"${ProjDirPath}/drivers/lptmr/fsl_lptmr.c"
"${ProjDirPath}/drivers/lpuart/fsl_lpuart.c"
"${ProjDirPath}/drivers/mu/fsl_mu.c"
"${ProjDirPath}/drivers/spc/fsl_spc.c"
"${ProjDirPath}/drivers/vbat/fsl_vbat.c"
"${ProjDirPath}/drivers/wuu/fsl_wuu.c"
"${ProjDirPath}/drivers/trdc/fsl_trdc.c"
"${ProjDirPath}/components/assert/fsl_assert.c"
"${ProjDirPath}/components/debug_console_lite/fsl_debug_console.c"
"${ProjDirPath}/components/lists/fsl_component_generic_list.c"
"${ProjDirPath}/components/misc_utilities/fsl_syscall_stub.c"
"${ProjDirPath}/components/misc_utilities/fsl_sbrk.c"
"${ProjDirPath}/components/misc_utilities/fsl_memcpy.S"
"${ProjDirPath}/components/misc_utilities/fsl_incbin.S"
"${ProjDirPath}/components/power_manager/core/fsl_pm_core.c"
"${ProjDirPath}/components/power_manager/devices/KW47B42ZB7/fsl_pm_device.c"
"${ProjDirPath}/components/str/fsl_str.c"
"${ProjDirPath}/components/uart/fsl_adapter_lpuart.c"
"${ProjDirPath}/coremark/coremark.h"
"${ProjDirPath}/coremark/core_list_join.c"
"${ProjDirPath}/coremark/core_main.c"
"${ProjDirPath}/coremark/core_util.c"
"${ProjDirPath}/coremark/core_matrix.c"
"${ProjDirPath}/coremark/core_portme.c"
"${ProjDirPath}/coremark/core_portme.h"
"${ProjDirPath}/coremark/core_state.c"
"${ProjDirPath}/middleware/multicore/mcmgr/src/mcmgr.c"
"${ProjDirPath}/middleware/multicore/mcmgr/src/mcmgr_internal_core_api_mcxw727.c"
"${ProjDirPath}/middleware/multicore/mcmgr/src/mcmgr_internal_core_api_mcxw727_ext.c"
"${ProjDirPath}/middleware/multicore/mcmgr/src/mcmgr_imu_internal.c"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/idd_test_helper.h"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/idd_test_helper.c"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/ce_support.c"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/ce_support.h"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/idd_dcdc_test_cases.c"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/idd_dcdc_test_cases.h"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/idd_ldo_test_cases.c"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/idd_ldo_test_cases.h"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/nbu_power_manager.c"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/nbu_power_manager.h"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/coremark_helper.h"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/coremark_helper.c"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/mat_mult_input_A.txt"
"${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary/main.c"
"${ProjDirPath}/mcux_config.h"
"${ProjDirPath}/mcuxsdk_version.h"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/fsl_device_registers.h"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/MCXW727C_cm33_core0.h"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/MCXW727C_cm33_core0_COMMON.h"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/MCXW727C_cm33_core0_features.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_ADC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_ATX.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_AXBS.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_BLE2_REG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_BRIC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_BTRTU1.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_BTU2_REG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_CAN.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_CCM32K.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_CIU2.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_CMC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_CRC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_DBG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_DBGMB.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_DMA.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_DSB.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_ELEMU.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_EWM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_FLEXIO.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_FMU.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_FRO192M.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_GEN4PHY.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_GENFSK.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_GPIO.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_I3C.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LPCMP.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LPI2C.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LPIT.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LPSPI.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LPTMR.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LPUART.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_LTC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_MCM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_MRCC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_MSCM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_MSF1_B_TEST.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_MU.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_NPX.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_PORT.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RADIO_CTRL.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RBME.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_REGFILE.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RFMC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RF_CMC1.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RF_FMCCFG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RTC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_RX_PACKET_RAM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_SCG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_SEMA42.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_SFA.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_SMSCM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_SPC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_SYSPM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_TPM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_TRDC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_TRGMUX.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_TSTMR.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_TX_PACKET_RAM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_UART.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_UART_PFU.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_VBAT.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_VREF.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_WDOG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_WOR.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_WUU.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_ANALOG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_MISC.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_PLL_DIG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_RX_DIG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_TSM.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_TX_DIG.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_XCVR_ZBDEMOD.h"
"${ProjDirPath}/devices/MCX/MCXW/periph3/PERI_ZLL.h"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/system_MCXW727C_cm33_core0.h"
"${ProjDirPath}/devices/MCX/MCXW/MCXW727C/drivers/fsl_clock.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/cmsis_compiler.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/cmsis_version.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/cmsis_gcc.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/m-profile/cmsis_gcc_m.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/core_cm33.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/m-profile/armv8m_mpu.h"
"${ProjDirPath}/arch/arm/CMSIS/Core/Include/tz_context.h"
"${ProjDirPath}/examples/_boards/frdmmcxw72/board.h"
"${ProjDirPath}/examples/_boards/frdmmcxw72/clock_config.h"
"${ProjDirPath}/examples/_boards/frdmmcxw72/multicore_examples/dm_power_consumption/cm33_core0/pin_mux.h"
"${ProjDirPath}/examples/_boards/frdmmcxw72/multicore_examples/dm_power_consumption/cm33_core0/app.h"
"${ProjDirPath}/drivers/ccm32k/fsl_ccm32k.h"
"${ProjDirPath}/drivers/cmc/fsl_cmc.h"
"${ProjDirPath}/drivers/common/fsl_common.h"
"${ProjDirPath}/drivers/common/fsl_common_arm.h"
"${ProjDirPath}/drivers/crc/fsl_crc.h"
"${ProjDirPath}/drivers/lptmr/fsl_lptmr.h"
"${ProjDirPath}/drivers/gpio/fsl_gpio.h"
"${ProjDirPath}/drivers/imu/fsl_imu.h"
"${ProjDirPath}/drivers/mu/fsl_mu.h"
"${ProjDirPath}/drivers/lpuart/fsl_lpuart.h"
"${ProjDirPath}/drivers/port/fsl_port.h"
"${ProjDirPath}/drivers/spc/fsl_spc.h"
"${ProjDirPath}/drivers/trdc/fsl_trdc.h"
"${ProjDirPath}/drivers/tstmr/fsl_tstmr.h"
"${ProjDirPath}/drivers/vbat/fsl_vbat.h"
"${ProjDirPath}/drivers/wuu/fsl_wuu.h"
"${ProjDirPath}/components/assert/fsl_assert.h"
"${ProjDirPath}/components/debug_console_lite/fsl_debug_console.h"
"${ProjDirPath}/components/lists/fsl_component_generic_list.h"
"${ProjDirPath}/components/power_manager/core/fsl_pm_core.h"
"${ProjDirPath}/components/power_manager/core/fsl_pm_config.h"
"${ProjDirPath}/components/power_manager/devices/KW47B42ZB7/fsl_pm_device.h"
"${ProjDirPath}/components/power_manager/devices/KW47B42ZB7/fsl_pm_device_config.h"
"${ProjDirPath}/components/str/fsl_str.h"
"${ProjDirPath}/components/uart/fsl_adapter_uart.h"
"${ProjDirPath}/middleware/multicore/mcmgr/inc/mcmgr.h"
"${ProjDirPath}/middleware/multicore/mcmgr/inc/mcmgr_internal_core_api.h"
"${ProjDirPath}/middleware/multicore/mcmgr/inc/mcmgr_imu_internal.h"
"${ProjDirPath}/middleware/multicore/mcmgr/inc/platform/mcxw727/mcmgr_platform.h"
)

target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE
    ${ProjDirPath}/devices/MCX/MCXW/MCXW727C
    ${ProjDirPath}/devices/MCX/MCXW/periph3
    ${ProjDirPath}/devices/MCX/MCXW/MCXW727C/drivers
    ${ProjDirPath}/arch/arm/CMSIS/Core/Include
    ${ProjDirPath}/arch/arm/CMSIS/Core/Include/m-profile
    ${ProjDirPath}/examples/_boards/frdmmcxw72
    ${ProjDirPath}/examples/_boards/frdmmcxw72/multicore_examples/dm_power_consumption/cm33_core0
    ${ProjDirPath}/coremark
    ${ProjDirPath}/drivers/ccm32k
    ${ProjDirPath}/drivers/ce
    ${ProjDirPath}/drivers/ce/firmware
    ${ProjDirPath}/drivers/cmc
    ${ProjDirPath}/drivers/common
    ${ProjDirPath}/drivers/crc
    ${ProjDirPath}/drivers/gpio
    ${ProjDirPath}/drivers/imu
    ${ProjDirPath}/drivers/lptmr
    ${ProjDirPath}/drivers/lpuart
    ${ProjDirPath}/drivers/mu
    ${ProjDirPath}/drivers/port
    ${ProjDirPath}/drivers/spc
    ${ProjDirPath}/drivers/trdc
    ${ProjDirPath}/drivers/tstmr
    ${ProjDirPath}/drivers/vbat
    ${ProjDirPath}/drivers/wuu
    ${ProjDirPath}/components/assert
    ${ProjDirPath}/components/debug_console_lite
    ${ProjDirPath}/components/lists
    ${ProjDirPath}/components/power_manager/core
    ${ProjDirPath}/components/power_manager/devices/KW47B42ZB7
    ${ProjDirPath}/components/str
    ${ProjDirPath}/components/uart
    ${ProjDirPath}/middleware/multicore/mcmgr/inc
    ${ProjDirPath}/middleware/multicore/mcmgr/inc/platform/mcxw727
    ${ProjDirPath}/examples/multicore_examples/dm_power_consumption/primary
    ${ProjDirPath}/../dm_power_consumption_on_mcxw72_secondary/
)


IF(NOT DEFINED TARGET_LINK_SYSTEM_LIBRARIES)  
    SET(TARGET_LINK_SYSTEM_LIBRARIES "-lm -lc -lgcc -lnosys")  
ENDIF()  

TARGET_LINK_LIBRARIES(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--start-group)

target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE ${TARGET_LINK_SYSTEM_LIBRARIES})

TARGET_LINK_LIBRARIES(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--end-group)

set_target_properties(${MCUX_SDK_PROJECT_NAME} PROPERTIES ADDITIONAL_CLEAN_FILES "output.map")


