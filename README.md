# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)


## NXP EVSE EMETER

The EVSE-EMETER is an add-on development board that supports EVSE platform development. Usually,
the main CPU of the system is hosted on a separate processor or microcontroller development board, such
as NXP MIMXRT106X-EVK, MCIMX93-EVK, FRDM-IMX9X, or S32G-VNP-RDB3. The EVSE development
platform combined with the host processor/controller board, EVSE-EMETER, secure element, Near Field
Communication (NFC) modules, and HomePlug Green PHY (HPGP) boards (EVSE-SIG-BRD2X/SIGBRDHPGP) can serve as the base for a full electric vehicle charging station for quick system design and prototyping.<br /><br />The main requirements of the EVSE-EMETER software architecture are the metrology, vehicle communication,
and contactor control ensured for Functional Safety (FuSa). In addition, the host communication software
enables the EVSE-EMETER board to be controlled and interrogated from a remote client.<br />

**Related Documentation:**
- [EVSE-EMETER Hardware User Manual](https://docs.nxp.com/bundle/UM12484)
- [EVSE-EMETER User Manual](https://docs.nxp.com/bundle/UM12470)


#### Boards: custom_board
#### Categories: Analog Front End, Sensor, Safety, Power Conversion, Industrial
#### Peripherals: FLASH, I2C, PWM, SPI, UART, TIMER, USB, WATCHDOG, CLOCKS, DMA, GPIO, ADC
#### Toolchains: MCUXpresso IDE, VS Code

## Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Results](#step4)
5. [Release Notes](#step5)
7. [Related Platforms](#step6)

## 1. Software<a name="step1"></a>
The application supports VS Code with the MCUXpresso for VS Code extension version 25.03 or newer.
### IDE Download:
<ul>
    <li><a href="https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-integrated-development-environment-ide:MCUXpresso-IDE">MCUXpresso IDE 25.06+</a></li>
    <li><a href="https://code.visualstudio.com/">VS Code IDE</a></li>
    <li><a href="https://marketplace.visualstudio.com/items?itemName=NXPSemiconductors.mcuxpresso">MCUXpresso for VS Code extension 25.03+</a></li>
    <li><a href="https://www.nxp.com/design/design-center/software/development-software/freemaster-run-time-debugging-tool:FREEMASTER">FreeMASTER 3.2</a></li>
</ul>
The EVSE-EMETER can be downloaded from [EVSE-EMETER](https://github.com/nxp-appcodehub/rd-evse-emeter)

The software of EVSE-EMETER is developed using both Arm CM33 cores of the MCX N947. Both cores run
at a maximum operating frequency of 150 MHz. Each core performs different software tasks. The cores can
communicate with each other when required.

![plot](./images/aaa-064640.svg)

The software deliverables are organized as follows:
<ul>
<li> Primary core S-software 

![plot](./images/aaa-064655.svg)

The primary CM33 CPU software transitions between S and NS operating modes. The S-software running in primary CM33 performs a power meter calibration after the first startup. It calculates all metering quantities,controls the pulsing of active and reactive energy LEDs for accuracy indications. This application also copies the FuSa software of a secondary CM33 CPU from Flash to RAM memory and then triggers the secondary CM33 CPU to run this software. Finally, it jumps to a NS-application for Human-Machine Interface (HMI) and communication tasks, leaving behind the S-metrology application running as a high priority application task in parallel. Whenever needed, the NS-application can seek a service from a S-application through Non-Secure Callable (NSC) veneer services, under controlled API interfaces exported by S-application only.
During initialization, the memory and peripherals controlled by the secondary CM33 are made secure in nature by the primary CM33 TrustZone. </li>
<li> Primary core NS-software:

 The NS-application running in the primary CM33 CPU takes care of the HMI and communication tasks. HMI tasks include driving an external LCD driver to drive LCD glass, showing many electrical and operational parameters in an auto scroll, or manually selected scroll option. A push button is dedicated to scroll through the messages on LCD glass. The serial port driver through FlexComm4/LPUART4 is connected to an external isolated Universal Asynchronous Receive Transmit (UART) interface to communicate to other main host controller CPU hardware. </li>
<li> Secondary core S-software:

The secondary CM33 application executes initial FuSa tests in the beginning.
It ensures that the EVSE-EMETER hardware/software is in working condition to operate, before falling back to a low frequency endless periodic FuSa checks in normal conditions. Any fault or error seen during the initial or periodic FuSa tests result in disallowing the relay contactor to operate or resetting the MCU MCX N947. The FuSa application monitoring and control is performed using the FreeMASTER. The FreeMASTER support for the FuSa application enables non-intrusive monitoring of the FuSa application state running in secondary CM33. The applications running at primary CM33 does not enable the FreeMASTER support and any interactive debugging method with Single Wire Debug (SWD) debugger or other means can be easily
employed.</li>
</ul>


## 2. Hardware<a name="step2"></a>
The board is usually used as an add-on to one of the following host processor/controller boards: MIMXRT106X-EVK, MCIMX93-EVK, FRDM-IMX9X, or S32G-VNP-RDB3, but it can also be used standalone
Mandatory hardware: 
<ul>
    <li>EVSE-EMETER board</li>
</ul>
Optional hardware:
<ul>
<li>NXP MIMXRT106X-EVK, MCIMX93-EVK, FRDM-IMX9X, or S32G-VNP-RDB3 host processor board</li>
</ul>

## 3. Setup<a name="step3"></a>

Before starting, please check the Software UM and Hardware UM for the EVSE-EMETER board.

### 3.1 Software setup and build

1. Clone the repository
2. Import projects in MCUXpresso IDE or VS Code with MCUXpresso extension. File > Open Projects form File System. Go to the root of the cloned repository and select all 3 projects

![plot](./images/Include_Flow.png)

![plot](./images/Include_Files.png)

3. Build sigbrd3x_primary_core_s. This will build all 3 projects in the correct order. After this step it will result 2 axf files, one for secure code and one for non-secure code.
5. Flash the primary core S-software to the MCX N947 using MCUXpresso IDE. Be sure to flash the sigbrd3x_primary_core_s_crc.axf. If not, the FuSa application will not run.


> ⚠️ **Note:** The repository contains the *.proto files which are used for the communication between the E-Meter and the host processor. These can be compiled using the protoc compiler to generate the necessary C/C++ files for message serialization and deserialization.
To regenerate the protobuf files call 
PS rd-evse-emeter\sigbrd3x_primary_core_ns\source\commport\comm\protobuf_messages\proto\generation_tools> .\generate_nanopb.bat


### 3.2 Hardware setup

Check the Hardware User Guide and Schematics for the EVSE-EMETER board to understand the pin connections and peripheral mappings.


## 4. Support<a name="step4"></a>
Questions regarding the content/correctness of this example can be entered as Issues within this [GitHub](https://github.com/nxp-appcodehub/rd-evse-emeter) repository.

#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-CUSTOM_BOARD-blue)]()

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-ANALOG%20FRONT%20END-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=analog_front_end)
[![Category badge](https://img.shields.io/badge/Category-SENSOR-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=sensor)
[![Category badge](https://img.shields.io/badge/Category-SAFETY-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=safety)
[![Category badge](https://img.shields.io/badge/Category-POWER%20CONVERSION-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=power_conversion)
[![Category badge](https://img.shields.io/badge/Category-INDUSTRIAL-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=industrial)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-FLASH-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=flash)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-I2C-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=i2c)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-PWM-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=pwm)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-SPI-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=spi)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-UART-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=uart)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-TIMER-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=timer)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-USB-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=usb)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-WATCHDOG-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=watchdog)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-CLOCKS-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=clocks)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-DMA-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=dma)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-GPIO-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=gpio)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-ADC-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=adc)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-MCUXPRESSO%20IDE-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=mcux)
[![Toolchain badge](https://img.shields.io/badge/Toolchain-VS%20CODE-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=vscode)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)

## 5. Release Notes<a name="step5"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        | March 10<sup>th</sup> 2026 |

## 7. Related Platforms<a name="step6"></a>
- [**KM35**](https://github.com/nxp-appcodehub/dm-nxp-km-metrology) 
- [**EasyEVSE RT106X**](https://github.com/nxp-appcodehub/rd-nxp-easyevse-imxrt106x)
- [**EVSE-RW612-OCPP**](https://github.com/nxp-appcodehub/dm-ocpp-evse-rw612)
- [**EVSE-SIG-BRD2X**](https://github.com/nxp-appcodehub/dm-lpc5536-evse-sigbrd)
- [**SIGBRD-HPGP**](https://github.com/nxp-appcodehub/dm-evse-sigbrd-hpgp/)