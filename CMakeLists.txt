cmake_minimum_required(VERSION 4.0)

# ================================================
#          set device family here
#
set(MSP_M0_FAMILY mspm0g310x)
# ================================================

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(MSP_M0_SDK_PATH ${CMAKE_CURRENT_LIST_DIR}/.mspm0_sdk)
set(DRIVERLIB_PATH ${MSP_M0_SDK_PATH}/source/ti/driverlib)
set(SYSCONFIG_PATH A:/Apps/Sysconfig)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_COMPILER_WORKS 1)
set(CMAKE_C_FLAGS "@${CMAKE_CURRENT_BINARY_DIR}/sysconfig/device.opt -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -gdwarf-3")

include_directories(
        ${MSP_M0_SDK_PATH}/source/third_party/CMSIS/Core/Include
        ${CMAKE_CURRENT_BINARY_DIR}/sysconfig
        ${MSP_M0_SDK_PATH}/source
)

project(CLion_MSP_M0 C)

add_custom_command(
    OUTPUT
        ${CMAKE_CURRENT_BINARY_DIR}/sysconfig/ti_msp_dl_config.c
    COMMAND
        ${SYSCONFIG_PATH}/nodejs/node ${SYSCONFIG_PATH}/dist/cli.js
        --product ${MSP_M0_SDK_PATH}/.metadata/product.json
        --script ${CMAKE_CURRENT_SOURCE_DIR}/project.syscfg
        --output ${CMAKE_CURRENT_BINARY_DIR}/sysconfig
    DEPENDS
        ${CMAKE_CURRENT_SOURCE_DIR}/project.syscfg
)

file(GLOB_RECURSE M0_SDK_SOURCES CONFIGURE_DEPENDS
        "${MSP_M0_SDK_PATH}/source/ti/devices/msp/m0p/startup_system_files/ticlang/startup_${MSP_M0_FAMILY}_ticlang.c"
        "${MSP_M0_SDK_PATH}/source/ti/driverlib/*.c"
)

add_executable(${PROJECT_NAME}
        ${CMAKE_CURRENT_BINARY_DIR}/sysconfig/ti_msp_dl_config.c
        ${M0_SDK_SOURCES}
        src/main.c
)

target_link_options(${PROJECT_NAME} PUBLIC
        -Wl,-i"${MSP_M0_SDK_PATH}/source"
        -Wl,-i"${CMAKE_CURRENT_BINARY_DIR}/sysconfig"
        -Wl,--diag_wrap=off
        -Wl,--display_error_number
        -Wl,--warn_sections
        -Wl,--rom_model
        -Wl,-l${CMAKE_CURRENT_BINARY_DIR}/sysconfig/device_linker.cmd
)