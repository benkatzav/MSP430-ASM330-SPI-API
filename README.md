# ASM330 SPI API

API used to initiate and run the SPI comminication of MSP430 Microcontroller with ASM330 (accelerometer and gyroscope sensor)

## SOURCE FILES

asm330_spi_api.c <br />
asm330_spi_api.h

## Unit tests
Inside unitTests folder you'll find samples for unit tests functions <br />
for example reading asm330 ID (WHOAMI Register) using different clock frequencies. <br />
main.c calls those functions.

**_NOTE_**: 
If you have some issues with printf and you cant see debugger prints, please make sure to increase heap size (try setting it to 768). <br />
Right click on your project --> properties --> MSP430 Linker --> Base Options
