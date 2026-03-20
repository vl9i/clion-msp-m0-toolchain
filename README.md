# CLion Toolchain for TI MSP-M0 microcontrollers

## System requirements
 - [TI ARM CGT CLANG compiler](https://www.ti.com/tool/download/ARM-CGT-CLANG) tested with version 5.1.0
 - [TI SysConfig](https://www.ti.com/tool/SYSCONFIG#downloads) version 1.27.0
 - [TI MSP-M0 SDK](https://github.com/TexasInstruments/mspm0-sdk/tree/main) version 2.1.0, can be obtained by `git submodule update --init`
 - CMake 4.0.0 or later
 - OpenOCD 0.12.0 or later (binaries & scripts bundled)
 - Ninja

## CMake Configuration

```cmake
# set target device family, make sure this matches your device
set(MSP_M0_FAMILY mspm0g310x)

# set path to MSP-M0 SDK, default value works for the submodule
set(MSP_M0_SDK_PATH ${CMAKE_CURRENT_LIST_DIR}/.mspm0_sdk)

# set path to the driverlib, this uses the driverlib inside the SDK
set(DRIVERLIB_PATH ${MSP_M0_SDK_PATH}/source/ti/driverlib)

# path to sysconfig installation, required for automatic sysconfig generation
set(SYSCONFIG_PATH A:/Apps/Sysconfig)
```

## Getting started

1) Clone this repository and install required dependencies
2) If MSP-M0 SDK is not available, initialize the git submodule to obtain it
3) Configure a CLion toolchain with `ninja` as build tool and `tiarmclang`as C compiler
4) Configure the CMake project to use the toolchain from the previous step and use Ninja as generator
5) Configure the `Embedded Development` settings to use the bundled OpenOCD and select `openocd.cfg` as the configuration file
6) Build, run and enjoy life without Code Composer Studio!

This repository already contains a basic sysconfig example, updates are automatically detected by the CMake build system. 