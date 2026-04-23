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
