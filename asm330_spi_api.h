/*
 * asm330_api_api.h
 *
 *  Created on: 22 June 2023
 *      Author: BENKAT
 */

#ifndef ASM330_SPI_API_H_
#define ASM330_SPI_API_H_

#include <stdint.h>

// Selects DCO as the clock source for SMCLK without frequency divider
void asm330_configure_SMCLK(void);

// Configures the following MSP430 GPIO pins to outputs:
//   P8.0 (LSM_Vdd_IO_EN_R)
//   P8.1 (LSM_Vdd_EN_R)
//   P6.5 (MSP_INT1_A_G)
void asm330_configure_vdd_and_int1_gpios_to_output(void);

// Selects DCO as the clock source for SMCLK and frequency divider
// Configures the relevant SPI pins connected to the asm330 device and initializes
// eUSCI A1 registers for operation with the asm330 device.
// The MSP430 pins that will be configured are:
//   P2.3 (MSP_IMU_SPI_STE)
//   P2.4 (MSP_IMU_SPI_CLK)
//   P2.5 (MSP_IMU_SPI_SIMO)
//   P2.6 (MSP_IMU_SPI_SOMI)
void asm330_spi_init(uint32_t frequency);

// Powers up the asm330 device using the following sequence:
// 1. Set ASM INT1 pin to 0 (MSP430 P6-5).
// 2. Turn on the following two power lines simultaneously: VDD, VDD_IO.
// This function shall be called only after both asm330_spi_init and
// asm330_configure_vdd_and_int1_gpios_to_output have been invoked.
// Important note:
// After calling this function, the user must wait until the device powers-up
// and then must also call the asm330_spi_disable_i2c function.
// For more information, refer to table 4 in ASM330LHH data sheet Rev 4 from May 2020 [1]
// (device turn-on time and application hints, pages 17 and 38).
// [1] http://romcs70:7001/RafaelApp/temp/usr3/MasterIC/IC/SGST/SGST-S-A0010523952/SGST-S-A0010523952-1.pdf
void asm330_spi_power_up(void);

// Disables the i2c interface of the asm330 device according to the application note
// on page 38 of the ASM330LHH data sheet. (A reference to this document is available
// in the documentation of the asm330_spi_power_up function above.
void asm330_spi_disable_i2c(void);

// Powers down the asm330 device by turning off the two power lines simultaneously.
void asm330_spi_power_down(void);

// Writes data to a register of the ASM330 device through the SPI interface.
void asm330_spi_write_register(uint8_t reg_address, uint8_t data);

// Reads data from a register of the ASM330 device through the SPI interface.
uint8_t asm330_spi_read_register(uint8_t reg_address);


#endif /* ASM330_SPI_API_H_ */
