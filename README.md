[English](./README.md) | [简体中文](./README.zh-CN.md)

# ESP32 FM Radio

A portable FM radio project based on **ESP32** and **RDA5807M**, featuring an **OLED display**, **speaker/headphone output**, and **Li-ion battery power management**.

## Features

- FM radio receiver based on **RDA5807M**
- **ESP32** as the main controller
- **1.3-inch I2C OLED** for frequency and status display
- **NS8002** audio power amplifier for speaker output
- **3.5 mm headphone jack** with headphone detection
- Headphone cable can be used as an **FM antenna**
- **Li-ion battery charging** with TP4056
- **Boost converter** for 5 V system power
- Battery voltage monitoring via ESP32 ADC
- Button control for:
  - Seek up
  - Seek down
  - Volume up
  - Volume down
  - Speaker/headphone switching
![Schematic](images/Finished_PCB.jpg)
## Hardware Overview

This project is divided into the following functional blocks:

- **RDA5807M FM module**
- **ESP32 socket / controller interface**
- **OLED display module**
- **Audio amplifier and speaker output**
- **Headphone output and detection**
- **Battery charging and power management**
- **Battery voltage monitor**
- **User input buttons and power switch**

## System Architecture
![Schematic](images/SCH_Schematic1_1-P1_2026-04-23.png)
- **ESP32** controls the FM receiver and user interface
- **RDA5807M** receives FM broadcast signals
- **OLED** displays frequency, volume, and battery information
- **NS8002** drives the speaker
- **Headphone output** is driven from the audio front-end
- **TP4056** charges the single-cell Li-ion battery
- **HT7750-based boost stage** provides 5 V system power
- **ESP32 3.3 V rail** powers low-voltage peripherals such as the FM module and OLED

## Current Functions

- FM tuning
- Volume adjustment
- OLED display output - Testing
- Speaker output
- Headphone output
- Headphone detection
- Battery charging - Testing
- Battery voltage reading - Testing

## Repository Structure

```text
.
├── hardware/        # Schematic, PCB, exported fabrication files
├── firmware/        # ESP32 source code
├── docs/            # Notes, diagrams, images, debug records
└── README.md
```
  
## BOM

> Note: The BOM below does **not** include the external ESP32 development board.

| Item | Qty | Designator | Part / Description | Package / Footprint | Manufacturer Part | LCSC Part No. |
|------|-----:|------------|--------------------|---------------------|-------------------|---------------|
| Battery | 1 | BATT+, BATT- | 3.7V 1000mAh Li-ion polymer battery | Test-Point-0.5mm | FLY.523450.1000 | C5289752 |
| Capacitor | 4 | C1, C8, C12, C13 | 100nF | C0603 | CGA0603X7R104K500JT | C6119867 |
| Capacitor | 3 | C2, C6, C7 | 10uF | C0603 | CGA0603X5R106K100JT | C6119842 |
| Capacitor | 2 | C3, C17 | 390nF | C0603 | 0603B394K160NT | C1322359 |
| Capacitor | 4 | C4, C5, C14, C15 | 1uF | C0603 | CL10B105KO8NNNC | C59782 |
| Capacitor | 1 | C9 | 47uF | C0603 | 0603X476M6R3NT | C178330 |
| Capacitor | 1 | C10 | 10nF | C0603 | CL10B103KB8NNNC | C1589 |
| Capacitor | 1 | C11 | 22uF | C0603 | CL10A226MQ8NRNC | C59461 |
| Capacitor | 1 | C16 | 22pF | C0603 | CL10C220JB81PNC | C170132 |
| Audio Jack | 1 | CN1 | 3.5mm headphone jack | AUDIO-SMD_XUNPU_PJ-327A | PJ-327A | C49284723 |
| Tact Switch | 5 | KEY1, KEY2, KEY3, KEY4, KEY5 | Tactile switch | KEY-TH_4P-L12.0-W12.0-P5.00-LS13.4-EH | B3F-4055 | C84931 |
| Inductor | 1 | L1 | 47uH | IND-SMD_L1.8-W1.3 | WI0603LD470KST-HF | C18221247 |
| LED | 1 | LED1 | Green LED | LED0603-RD_GREEN | XL-1608UGC-04 | C965804 |
| LED | 1 | LED2 | Red LED | LED0603-RD_RED | XL-1608SURC-06 | C965799 |
| OLED Module | 1 | OLED1 | 1.3" I2C OLED | OLED-TH_L35.4-W33.5_HS13L03W2C01 | HS13L03W2C01 | C7465997 |
| Socket Header | 2 | P1, P2 | 2.54mm 1x8 female header | HDR-TH_8P-P2.54-V-F | 2.54-1*8P母环保 | C27438 |
| Transistor | 1 | Q3 | NPN transistor | SOT-23-3_L2.9-W1.3-P0.95-LS2.4-BR | ZXTN25020DFHTA | C508264 |
| Resistor | 4 | R1, R2, R16, R17 | 4.7kΩ | R0603 | 0603WAF4701T5E | C23162 |
| Resistor | 3 | R5, R7, R23 | 20kΩ | R0603 | FRC0603F2002TS | C2907011 |
| Resistor | 1 | R9 | 6kΩ | R0805 | ARG05BTC6001N | C2828725 |
| Resistor | 1 | R11 | 1kΩ | R0603 | FRC0603F1001TS | C2907002 |
| Resistor | 2 | R12, R13 | 5.1kΩ | R0603 | FRC0603F5101TS | C2907044 |
| Resistor | 1 | R14 | 300Ω | R0603 | 0603WAF3000T5E | C23025 |
| Resistor | 1 | R15 | 150mΩ | R0603 | FRL0603FR150TS | C5126016 |
| Resistor | 3 | R18, R19, R21 | 100kΩ | R0603 | RC0603FR-07100KL | C14675 |
| Resistor | 2 | R20, R22 | 10kΩ | R0603 | FRC0603F1002TS | C2906982 |
| Speaker | 1 | SPK1 | 8Ω 1W speaker | SPK-TH_BD23.0-P10.00-D0.8-L-RD | GSPK2307P-8R1W | C530531 |
| Slide Switch | 1 | SW1 | Slide switch | SW-TH_SK12D07VG5-1 | SK12D07VG5 | C431548 |
| FM Module | 1 | U1 | RDA5807M module | RDA5807M_MODULE_11X11 | — | — |
| Audio Amplifier | 1 | U2 | Audio power amplifier | SOP-8_L4.9-W3.9-P1.27-LS6.0-BL | NS8002 | C189960 |
| Header | 1 | U3 | 2.54mm 1x2 header | HDR-TH_2P-P2.54-V-F | ZX-PM2.54-1-2PY | C7499322 |
| Charger IC | 1 | U4 | Li-ion charger IC | SOP-8_L4.9-W3.9-P1.27-LS6.0-TL-EP | TP4056-MS | C7473158 |
| USB-C Connector | 1 | U5 | USB Type-C 6Pin | USB-C-SMD | TYPE-C 6PIN | C7507406 |
| Boost IC | 1 | U6 | DC-DC boost converter | SOT-23-5_L2.9-W1.6-P0.95-LS2.8-BL | HT7750C | C259903 |
| Diode | 1 | U7 | Schottky diode | DO-41_BD2.4-L4.7-P8.70-D0.8-RD | 1N5817 | C2935162 |

### Notes

- The **ESP32 development board is not included** in this BOM.
- The **RDA5807M module (U1)** is treated as a module-level part and is therefore listed without an LCSC code.
- Through-hole and SMD parts are both included because the design uses a mixed assembly approach.
