# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## Power consumption measurements guide of different power modes on FRDM-MCXW72

The MCXW72 Data sheet, in chapter 2.2.7, Power consumption operating behaviors, shows LDO and DCDC power consumptions. The goal of this code is to recreate each test case to achieve similar consumption. 

Link to: [MCXW72_DataSheet](https://www.nxp.com/docs/en/data-sheet/MCXW72DS.pdf "MCXW72_DataSheet")

The general idea behind the Data Sheet test cases was to have information that contains IDD data points to estimate the power consumption of most of the customer use cases by adding individual power consumption contributors ( SoC, core and peripherals).

To ensure the coherence of the current consumption contributors, it is required to define how to build a power profile. A hierarchy pyramid defines the guidelines to build any power profile. In this model, the top levels include the defined settings on the previous level in the hierarchy. 

**Level 1: Common system configuration** is the first level of the hierarchy to build any power profile. It includes the definition of the power connection mode, voltage, and other common settings in the system.

**Level 2: Platform configuration** includes the power consumption of the main application and the NBU core, and settings that define the behavior of both cores (for example, power mode, clocking tree, etc). This level also includes the memory configuration with the aim of simplifying the configuration of the next level.

**Level 3: Module adders level** includes all subsystems that can be optionally powered off or clock gated by the main application or NBU cores (except memories)

![Hierarchy_level](images/Hierarchy_level.png)

The test code will try to replicate the same configuration as the Data Sheet test cases however it is important to remark that current consumption will not be exactly the same this is because the hardware and compiler differences.

#### Boards: FRDM-MCXW72
#### Categories: Low Power
#### Peripherals: CLOCKS
#### Toolchains: VS Code

## Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Results](#step4)
5. [Support](#step5) 
6. [Release Notes](#step6)

## 1. Software<a name="step1"></a>
- [VSCode (1.109.0)](https://code.visualstudio.com/)
- [MCUXpresso for VSCode extension (25.11.16)](https://marketplace.visualstudio.com/items?itemName=NXPSemiconductors.mcuxpresso)
- [SDK version 25.12.0](https://github.com/nxp-mcuxpresso/mcuxsdk-core)

## 2. Hardware<a name="step2"></a>
- [FRDM-MCXW72](https://www.nxp.com/design/design-center/development-boards-and-designs/FRDM-MCXW72?tid=vanFRDM-MCXW72)
[<p align="center"><img src="images/2441102-MCX W72 FRDM Board-updt-Top-2048x1152 copy.jpg" height="300"/></p>](FRDM-MCXW72)

## 3. Setup<a name="step3"></a>

### 3.1 Prepare before import code
1. [Install VSCode.](https://www.nxp.com/design/design-center/training/TIP-GETTING-STARTED-WITH-MCUXPRESSO-FOR-VS-CODE)
2. [Install MCUXpresso for VSCode extension.](https://www.nxp.com/design/design-center/training/TIP-GETTING-STARTED-WITH-MCUXPRESSO-FOR-VS-CODE)
3. [Import SDK repository.](https://www.nxp.com/design/design-center/training/TIP-GETTING-STARTED-WITH-MCUXPRESSO-FOR-VS-CODE)
    - Open MCUXpresso for VSCode extension.
    - In Quick Start Panel window click on Import Repository.
    - Select MCUXpresso SDK repository.
    - Select main revision or specific if needed.
    - Select save location.
    - Click import.

### 3.2 Prepare FRDM-MCXW72
In order to measure the current consumption in FRDM-MCXW72 the following options are available:
1.	Measure current in JP4 position 1-2. This will give you the overall consumption of the board and this does not require hardware modifications. 
2.	Measure current in JP1. This is the current for the board's peripheral circuits. For this option JP1 must be populated and SH200 must be cut. 
3.	Measure current in JP2. This is the MCU current consumption. For this option JP2 must be populated and SH201 must be cut.   

![FRDM-MCXW72 schematic](images/SchematicCurrentMeasure.png)

To get the similar results as the data sheet we need to measure in JP2 to get the MCU consumptions.

### 3.3 FRDM-MCXW72 Setup
Follow the connections below to flash and debug code as well to measure the current:
1. Connect ammeter to JP2. Pin 2 is the Input and Pin 1 is the Output of the current.
2. Connect USB cable Type-C on J10 USB connector

<p align="center"><img src="images/SetUp.jpg" height="300"/></p>

### 3.4 Import example from Application Code Hub
1. Open MCUXpresso for VSCode extension.
2. In Quick Start Panel window click on Application Code Hub.
3. In Search text field, type the name of desired example, dm-power-consumption-on-mcxw72. 
4. Select example, enter a name to save the example, and the directory where the example will be saved.
5. Click on Import Project and wait
6. Make sure that primary and secondary core project are imported. 

### 3.5 Load code in the MCU
The next steps describe the process to load the NBU and CPU code for the MCXW72.

Demo code is divided in two projects for primary and secondary cores. The secondary core is linked to the primary. This means that when primary code is compiled the secondary code is compiled as well and when the primary code is loaded using debug tool secondary code will also be loaded. 


Load the Power Consumption test code using VS Code
1. Go to VSCode
2. Select MCUXpresso for VS Code Extension, located in the tools column at the left of the screen.
3. Build primary project (this will also compile secondary project)
4. Click on Debug button to download the primary code and secondary code.
5. Close debug session because we are going to run different test cases and some of them will enter low power modes and the debugging session will be lost. 

### 3.6 Power modes Test Cases
For practical purposes the code divides the test cases in 4 groups: 

- DCDC mode at 48MHz
- DCDC mode at 96MHz
- LDO mode at 48MHz
- LDO mode at 96MHz

These groups can be selected using conditional compilation in code, located in the power_manager_test.c file. Modify **IDD_TEST_POWER_SELECTION** and **CORE_CLOCK_CONFIG** depending on the test case that you want. Only test cases in that group will be available to be selected in the serial terminal.

The low Power modes test cases are included in 96MHz groups. This is because 96MHz is the default configuration and to avoid creating many groups. 

![Test Cases Groups](images/TestingGroups.png)

#### 3.6.1 DCDC mode at 48MHz / LDO mode at 48MHz
| Test Case Symbol   | Description |
|:------------------:|:-------------|
|IDD_ACT_CM2  | CoreMark executing on Main Core and NBU Core from Flash; Cache enabled. Main core clocked at 48 MHz and NBU Core clocked at 32 MHz. All peripheral clocks disabled. |
|IDD_ACT_CM_DS2 | CoreMark executing on Main Core from Flash; Cache enabled. Main core clocked at 48 MHz. NBU Core in Deep Sleep mode, no RAM retained. All peripheral clocks disabled. |

#### 3.6.2 DCDC mode at 96MHz / LDO mode at 96MHz
| Test Case Symbol   | Description |
|:------------------:|:-------------|
|IDD_ACT_CM1         | CoreMark executing on Main Core and NBU Core from Flash, LCE executing matrix multiplication; Cache enabled. Main core clocked at 96 MHz and NBU Core clocked at 64 MHz. All peripheral clocks enabled|
|IDD_ACT_CM_DS1      | CoreMark executing on Main Core from Flash; Cache enabled. Main core clocked at 96 MHz. NBU Core in Deep Sleep mode, no RAM retained. All peripheral clocks disabled.|
|IDD_ACT_DS_CM1      | CoreMark executing on NBU Core from Flash; Cache enabled. NBU core clocked at 64 MHz. Main Core in Deep Sleep mode, no RAM retained. All peripheral clocks disabled. |
|IDD_ACT_DS_CM2      | CoreMark executing on NBU Core from Flash; Cache enabled. NBU core clocked at 32 MHz. Main Core in Deep Sleep mode, all RAM retained. All peripheral clocks disabled.|
|IDD_SLEEP           | Core_Main in Sleep, Core_Wake in Sleep, Core_Radio in Deep Sleep. All RAM retained. Core voltage at 1.0 V. Main core clocked at 96 MHz.|
|IDD_DS1             | Core_Main in Deep Sleep, Core_Wake in Sleep, Core_Radio in Deep Sleep. All RAM retained. Core voltage at 1.0 V.|
|IDD_DS2             |  Core_Main in Deep Sleep, Core_Wake in Deep Sleep, Core_Radio in Deep Sleep. All RAM retained. Core voltage at 1.0 V.|
|IDD_PD_DS1          |  Core_Main in Power Down, Core_Wake in Power Down, Core_Radio in Deep Sleep. No RAM retained. Core voltage at 1.0 V.|
|IDD_PD_DS2          |  Core_Main in Power Down, Core_Wake in Sleep, Core_Radio in Deep Sleep. 48 kB RAM retained. Core voltage at 1.0 V.|
|IDD_DPD1            |  Core_Main in Deep Power Down, Core_Wake in Deep Power Down, Core_Radio in Deep Power Down. No RAM retained. Core voltage at 1.0 V.|

## 4. Results<a name="step4"></a>
To run the demo code make sure to connect the board to a Serial Terminal such as Tera Term or Putty.
- The test cases will be displayed on the terminal. Select the test case by entering its two-digit ID, for example: 01, 07, 11, etc...
![Test Cases in serial terminal](images/Terminal_TestCaseSelection.png)

- Once the test case is selected the terminal will ask for the time the code will remain in this power mode. Select from 1 to 9 seconds by writing the number.
![Time selection in serial terminal](images/Terminal_Time.png)

- Immediately after the time is selected the code will start running the test case. 
![Time selected](images/timeSelected.png)
![Current measurement](images/CurrentTrace.png)

- The previous image shows the current drop during the specified timeout when Sleep mode is selected. To get an appropriate measurement of the test case only the consumption during the specified timeout must be considered, in this case 184uA. Each test case will have different consumption but all of them will be closed to the consumptions shown on Power Consumption tables. For this DCDC mode IDD_SLEEP test case table shows 146uA. 

- When the timeout is completed the code will reset to delete any previous configuration and be ready for the next selection.

## 5. Support<a name="step5"></a>
If support is required go to [NXP Community.](https://community.nxp.com/) 

#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXW72-blue)]()

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-LOW%20POWER-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=low_power)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-CLOCKS-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=clocks)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-VS%20CODE-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=vscode)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)

## 6. Release Notes<a name="step6"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        | May 21<sup>th</sup> 2026 |

## Licensing

Trademarks and Service Marks: There are a number of proprietary logos, service marks, trademarks, slogans and product designations ("Marks") found on this Site. By making the Marks available on this Site, NXP is not granting you a license to use them in any fashion. Access to this Site does not confer upon you any license to the Marks under any of NXP or any third party's intellectual property rights. While NXP encourages others to link to our URL, no NXP trademark or service mark may be used as a hyperlink without NXP’s prior written permission. The following Marks are the property of NXP. This list is not comprehensive; the absence of a Mark from the list does not constitute a waiver of intellectual property rights established by NXP in a Mark.
NXP, the NXP logo, NXP SECURE CONNECTIONS FOR A SMARTER WORLD, Airfast, Altivec, ByLink, CodeWarrior, ColdFire, ColdFire+, CoolFlux, CoolFlux DSP, DESFire, EdgeLock, EdgeScale, EdgeVerse, elQ, Embrace, Freescale, GreenChip, HITAG, ICODE and I-CODE, Immersiv3D, I2C-bus logo , JCOP, Kinetis, Layerscape, MagniV, Mantis, MCCI, MIFARE, MIFARE Classic, MIFARE FleX, MIFARE4Mobile, MIFARE Plus, MIFARE Ultralight, MiGLO, MOBILEGT, NTAG, PEG, Plus X, POR, PowerQUICC, Processor Expert, QorIQ, QorIQ Qonverge, RoadLink wordmark and logo, SafeAssure, SafeAssure logo , SmartLX, SmartMX, StarCore, Symphony, Tower, TriMedia, Trimension, UCODE, VortiQa, Vybrid are trademarks of NXP B.V. All other product or service names are the property of their respective owners. © 2021 NXP B.V.
