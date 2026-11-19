# Workspace Overview

Workspace Dir: c:/Users/jacky/Documents/eecs373/samplesentry/Samples_Sentry

This is a ModusToolbox C/C++ Workspace for Infineon MCU Device (XMC4700-F144x2048).

## Target Board Support Package (BSP) Features
This target board support package (APP_KIT_XMC47_RELAX_V1) used in this project provides:
- On-board debugging and programming capabilities
- Various peripherals and connectivity options
- Please refer to the official Infineon documentation for detailed specifications

## FW Project Structure
In this workspace, the project(s) are: Samples_Sentry
The following are generic install, build instructions that apply to anu ModusToolbox workspace/project

## Buidling Projects using CLI

While builds can be done with the IDEs, you can also build from the command line. **For Windows Users**, it is important to use `modus-shell`. It will provide necessary command-line utilities such as `make`, `bash`, etc. It has just a subset of Unix tools that are required by the `Makefiles` and custom tools that are required by ModusToolbox. You can also start a `ModusToolbox Shell` within the VSCode Terminal on any platform but **especially on Windows**. The `Makefile`s in a ModusToolbox workspace will automatically detect and use the latest ModusToolbox CLI tools but you can set the environment variable `CY_TOOLS_PATHS` to force a specific tools version (use forward slashes regarless of platform). The *default* location of the tools installation is (3.6 could be some other version)
- **Widnows:** %USERPROFILE%/ModusToolsbox/tools_3.6
    - bash location: %USERPROFILE%/ModusToolsbox/tools_3.6/modus-shell/bin/bash.exe
- **Mac:** /Applications/ModusToolsbox/tools_3.6
- **Linux:** $HOME/ModusToolsbox/tools_3.6

Hopefully AI agents will use the 'ModusToolbox Shell' on Windows even if MSYS or Git Bash are installed which are also helpful to provide additional tools

ModusToolbos uses `make` for virtually all build tasks. The most important target is `make help` to get a list of all available targets. It will also list the rarely needed but useful configuration parameter overrides such as toolchains, targets, etc.

**For Windows Users**, it is important to use the `Modus Shell`. The following `make` targets are the most useful


## Important make targets for the workspace (top) level Makefile
### The targets for each project below the workspace will be project specific
---
```
make [target]
 help                Prints this help documentation. Use the CY_HELP=<Name of make target or variable> to see the verbose documentation
                     for a particular make target or variable. For example, `make CY_HELP=build help`
 all                 Same as build.
 getlibs             Updates all dependencies for the application.
 build               Builds the application.
 build_proj          Build the current project.
 qbuild              Builds the application using the previous build's source list.
 qbuild_proj         Builds the current project using the previous build's source list. In single-core applications, this target is the same as the "qbuild" target.
 program             Builds the application and programs it to the target device. In multi-core applications, this will program the combined hex file.
 program_proj        Builds the current project and programs it to the target device." In single-core applications, this target is the same as the "program" target.
 qprogram            Programs a built application to the target device without rebuilding.
 qprogram_proj       Programs the current built project to the target device without rebuilding. In single-core applications, this target is the same as the "qprogram" target.
 clean               Cleans the application and project "build" directories.
 clean_proj          Clean the current project's "build" directory. In signle-core applications, this target is the same as the "clean" target.
 prebuild            Generates code for the application.
```

**IMPORTANT** If ModusToolbox workspace repository was recently cloned or if `../mtb_shared` or other libraries are missing, you can use the command `make getlibs` to refresh the libraries (it is safe to use it since it will restore the exact versions that were previously used). Or you can also use the `ModusToolbox Library Manager` (do `make library-manager`) GUI tool.


## BSP KIT_XMC47_RELAX_V1: Middleware/Firmware Libraries

Libraries available for this MCU/board. The projects column lists the projects using the middleware. If the Local URI is empty, the middleware is not yet downloaded/used.

| Middleware ID|Category|Projects |Versions|Dependencies|Remote URI<br>Local URI |
|:-------------|:-------|:--------|-------:|:-----------|:-----------------------|
|QCBOR|Middleware||**v1.2**||https://github.com/laurencelundblade/QCBOR|
|TF-PSA-Crypto|Middleware||**v1.1.0**||https://github.com/Mbed-TLS/TF-PSA-Crypto|
|abstraction-rtos|Utilities||**release-v1.13.0**<br>(+24 more)||https://github.com/cypresssemiconductorco/abstraction-rtos|
|afx|Middleware||**release-v1.0.0**<br>(+1 more)||https://github.com/Infineon/afx|
|aws-iot-device-sdk-embedded-C|Middleware||**202103.00**<br>(+2 more)||https://github.com/aws/aws-iot-device-sdk-embedded-C|
|aws-iot-device-sdk-port|Middleware||**release-v2.8.0**<br>(+17 more)||https://github.com/cypresssemiconductorco/aws-iot-device-sdk-port|
|ble-mesh|Bluetooth||**release-v4.0.0**<br>(+3 more)||https://github.com/Infineon/ble-mesh|
|block-storage|Middleware||**release-v1.4.0**<br>(+8 more)||https://github.com/Infineon/block-storage|
|bmi160|Peripheral||**bmi160_v3.9.1**<br>(+1 more)||https://github.com/BoschSensortec/BMI160_driver|
|bmi270|Peripheral||**v2.86.1**||https://github.com/BoschSensortec/BMI270_SensorAPI|
|bmm150|Peripheral||**bmm150_v2.0.0**||https://github.com/BoschSensortec/BMM150-Sensor-API|
|bmm350|Peripheral||**v1.4.0**||https://github.com/BoschSensortec/BMM350_SensorAPI|
|cJSON|Utilities||**v1.7.15**||https://github.com/DaveGamble/cJSON|
|camera-dvp-ov7675|Peripheral||**release-v0.5.1**<br>(+2 more)||https://github.com/Infineon/camera-dvp-ov7675|
|capsense|Middleware||**release-v11.10.0**<br>(+21 more)||https://github.com/cypresssemiconductorco/capsense|
|capsense-touchpad-host|Middleware||**release-v1.0.0**<br>(+1 more)||https://github.com/Infineon/capsense-touchpad-host|
|clib-support|Utilities||**release-v1.9.0**<br>(+12 more)||https://github.com/cypresssemiconductorco/clib-support|
|cmsis|Core|Samples_Sentry|**release-v6.1.1**<br>release-v5.8.0<br>(+5 more)||https://github.com/Infineon/cmsis<br>mtb_shared/cmsis/release-v5.8.0|
|connectivity-utilities|Utilities||**release-v4.6.0**<br>(+23 more)||https://github.com/cypresssemiconductorco/connectivity-utilities|
|core-lib|Core|Samples_Sentry|**release-v1.8.0**<br>(+20 more)||https://github.com/cypresssemiconductorco/core-lib<br>mtb_shared/core-lib/release-v1.8.0|
|core-make|Core|Samples_Sentry|**release-v3.10.0**<br>(+30 more)||https://github.com/cypresssemiconductorco/core-make<br>mtb_shared/core-make/release-v3.10.0|
|csdadc|Middleware||**release-v2.10.0**<br>(+2 more)||https://github.com/cypresssemiconductorco/csdadc|
|csdidac|Middleware||**release-v2.10.0**<br>(+2 more)||https://github.com/cypresssemiconductorco/csdidac|
|device-db|Core|Samples_Sentry|**release-v4.41.0**<br>(+36 more)||https://github.com/Infineon/device-db<br>C:/Users/jacky/.modustoolbox/global/device-db/release-v4.41.0<br>- [README.md](C:/Users/jacky/.modustoolbox/global/device-db/release-v4.41.0/README.md)|
|dfu|Middleware||**release-v6.2.100**<br>(+11 more)||https://github.com/cypresssemiconductorco/dfu|
|display-tft-st7735s|Peripheral||**release-v1.0.0**<br>(+3 more)||https://github.com/Infineon/display-tft-st7735s|
|emeeprom|Middleware||**release-v2.80.0**<br>(+10 more)||https://github.com/cypresssemiconductorco/emeeprom|
|emfile|Middleware||**release-v3.0.1**<br>(+6 more)||https://github.com/cypresssemiconductorco/emfile|
|emusb-device|Middleware||**release-v2.2.1**<br>(+9 more)||https://github.com/Infineon/emusb-device|
|emusb-host|Middleware||**release-v2.3.0**<br>(+9 more)||https://github.com/Infineon/emusb-host|
|ethernet-connection-manager|Ethernet||**release-v2.3.0**<br>(+8 more)||https://github.com/Infineon/ethernet-connection-manager|
|ethernet-core-freertos-lwip-mbedtls|Ethernet||**release-v4.0.0**<br>(+12 more)||https://github.com/Infineon/ethernet-core-freertos-lwip-mbedtls|
|ethernet-phy-driver|Ethernet||**release-v1.4.0**<br>(+5 more)||https://github.com/Infineon/ethernet-phy-driver|
|ethernet-xmclib-freertos-lwip-mbedtls|Ethernet||**release-v1.1.0**<br>(+1 more)||https://github.com/Infineon/ethernet-xmclib-freertos-lwip-mbedtls|
|freertos|Core||**release-v10.6.203**<br>(+18 more)||https://github.com/cypresssemiconductorco/freertos|
|freertos-posix|Core||**release-v1.0.2**<br>(+3 more)||https://github.com/Infineon/freertos-posix|
|ifx-mbedtls|Middleware||**release-v3.6.606**<br>(+5 more)|cy-mbedtls-acceleration|https://github.com/Infineon/ifx-mbedtls|
|ifx-tf-m-ns|Middleware||**release-v2.3.500**<br>(+7 more)|mtb-srf|https://github.com/Infineon/ifx-tf-m-ns|
|ifx-tf-m-pse84epc2|Middleware||**release-v2.1.600**<br>(+4 more)|ifx-mbedtls<br>mtb-srf<br>mtb-ipc<br>t_cose<br>QCBOR<br>tf-m-extras|https://github.com/Infineon/ifx-tf-m-pse84epc2|
|ifx-tf-m-pse84epc4|Middleware||**release-v2.1.600**<br>(+4 more)|ifx-mbedtls<br>mtb-srf<br>mtb-ipc<br>t_cose<br>QCBOR<br>tf-m-extras|https://github.com/Infineon/ifx-tf-m-pse84epc4|
|image-jpeg-codec|Middleware||**release-v1.0.0**<br>(+1 more)||https://github.com/Infineon/image-jpeg-codec|
|kv-store|Utilities||**release-v2.2.1**<br>(+9 more)||https://github.com/cypresssemiconductorco/kv-store|
|littlefs|Middleware||**v2.4.0**||https://github.com/littlefs-project/littlefs|
|lwip|Core||**STABLE-2_1_2_RELEASE**||https://github.com/lwip-tcpip/lwip|
|lwip-freertos-integration|Middleware||**release-v1.4.0**<br>(+5 more)||https://github.com/Infineon/lwip-freertos-integration|
|lwip-network-interface-integration|Middleware||**release-v1.8.0**<br>(+15 more)||https://github.com/Infineon/lwip-network-interface-integration|
|mbedtls|Core||**mbedtls-4.2.0**<br>(+8 more)||https://github.com/ARMmbed/mbedtls|
|mbedtls-pal|Middleware||**release-v1.0.0**<br>(+1 more)||https://github.com/Infineon/mbedtls-pal|
|motor-ctrl-lib|Middleware||**release-v3.3.0**<br>(+9 more)||https://github.com/Infineon/motor-ctrl-lib|
|mtb-ipc|Middleware||**release-v1.2.0**<br>(+3 more)||https://github.com/Infineon/mtb-ipc|
|mtb-littlefs|Middleware||**release-v3.0.0**<br>(+7 more)|littlefs<br>serial-memory|https://github.com/cypresssemiconductorco/mtb-littlefs|
|mtb-mw-pctrl|Middleware||**release-v1.0.0**||https://github.com/Infineon/mtb-mw-pctrl|
|mtb-oscilloscope|Middleware||**release-v0.5.0**<br>(+1 more)||https://github.com/Infineon/mtb-oscilloscope|
|mtb-pmbus|Middleware||**release-v1.4.0**<br>(+4 more)||https://github.com/Infineon/mtb-pmbus|
|mtb-srf|Middleware||**release-v1.2.1**<br>(+4 more)||https://github.com/Infineon/mtb-srf|
|mtb-stl|Middleware||**release-v3.7.0**<br>(+17 more)||https://github.com/Infineon/mtb-stl|
|mtb-template-cat3|Core||**release-v1.3.0**<br>(+6 more)||https://github.com/Infineon/mtb-template-cat3|
|mtb-xmc-ecat|Middleware||**release-v1.4.0**<br>(+5 more)||https://github.com/Infineon/mtb-xmc-ecat|
|mtb-xmc-emeeprom|Middleware||**release-v1.0.0**<br>(+1 more)||https://github.com/Infineon/mtb-xmc-emeeprom|
|mtb-xmclib-cat3|Core|Samples_Sentry|**release-v4.7.0**<br>(+12 more)|cmsis<br>device-db|https://github.com/cypresssemiconductorco/mtb-xmclib-cat3<br>mtb_shared/mtb-xmclib-cat3/release-v4.7.0|
|netxduo-network-interface-integration|Middleware||**release-v1.5.1**<br>(+8 more)||https://github.com/Infineon/netxduo-network-interface-integration|
|nonrtos-lwip-mbedtls|Middleware||**release-v1.0.1**<br>(+2 more)||https://github.com/Infineon/nonrtos-lwip-mbedtls|
|recipe-make-cat3|Core|Samples_Sentry|**release-v2.5.0**<br>(+14 more)|core-make|https://github.com/cypresssemiconductorco/recipe-make-cat3<br>mtb_shared/recipe-make-cat3/release-v2.5.0|
|retarget-io|Peripheral||**release-v1.11.0**<br>(+14 more)||https://github.com/cypresssemiconductorco/retarget-io|
|retarget-io-cat3|Peripheral||**release-v1.2.0**<br>(+3 more)||https://github.com/Infineon/retarget-io-cat3|
|sensor-humidity-sht4x|Peripheral||**release-v1.1.0**<br>(+2 more)|sht4x|https://github.com/Infineon/sensor-humidity-sht4x|
|sensor-orientation-bmm350|Peripheral||**release-v1.1.0**<br>(+7 more)|bmm350|https://github.com/Infineon/sensor-orientation-bmm350|
|sensor-xensiv-bgt60cutrxx|Peripheral||**release-v1.1.7**<br>(+3 more)||https://github.com/Infineon/sensor-xensiv-bgt60cutrxx|
|sensor-xensiv-bgt60trxx|Peripheral||**release-v2.0.0**<br>(+4 more)||https://github.com/Infineon/sensor-xensiv-bgt60trxx|
|sht3x|Peripheral||**2.0.0**||https://github.com/Sensirion/embedded-i2c-sht3x|
|sht4x|Peripheral||**1.1.0**||https://github.com/Sensirion/embedded-i2c-sht4x|
|t_cose|Middleware||**v2.0-alpha-2**||https://github.com/laurencelundblade/t_cose|
|tf-m-extras|Middleware||**804aa17**<br>(+1 more)||https://github.com/TrustedFirmware-M/tf-m-extras|
|usbdev|Middleware||**release-v2.10.0**<br>(+2 more)||https://github.com/cypresssemiconductorco/usbdev|
|usbfxstack|Middleware||**release-v1.3.4**<br>(+9 more)||https://github.com/Infineon/usbfxstack|
|xensiv-cmos-radar-sensing|Peripheral||**release-v1.4.2**<br>(+3 more)||https://github.com/Infineon/xensiv-cmos-radar-sensing|
