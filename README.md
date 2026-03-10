# STM32F446RG DWIN HVAC Controller

This project implements an embedded C application for an STM32F446RG microcontroller to interface with a DWIN intelligent display (DGUS II protocol) over UART.

## Features
- Login Screen & Dashboard Screen.
- HVAC Control: Temperature, Fan Speed, Mode.
- Multi-language Support (English, Spanish, French) managed by the STM32.

## DWIN DGUS Display Setup
1. Use the DWIN DGUS Toolkit to build the UI project.
2. Ensure VP addresses map correctly:
   - **Login variables:** 0x1000 - 0x1030
   - **Dashboard variables:** 0x2000 - 0x2070
3. Flash the generated files (e.g. `13TouchFile.bin`, `14ShowFile.bin`, etc.) to the DWIN display via SD card.

## Wiring (STM32 to DWIN)
- Connect STM32 `USART2_TX` (PA2 typically) to DWIN `RX`
- Connect STM32 `USART2_RX` (PA3 typically) to DWIN `TX`
- Connect Common `GND`
- Power the display via external 5V if needed.

## Building the firmware
The files located in `Core/` can be integrated directly into an STM32CubeIDE project configured for the STM32F446RG.
