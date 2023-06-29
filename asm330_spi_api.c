#include <msp430.h>
#include <stdint.h>

#include "asm330_spi_api.h"

#define SLAVE_CS_OUT    P2OUT
#define SLAVE_CS_DIR    P2DIR
#define SLAVE_CS_PIN    BIT3

#define LSM_VOLTAGES_OUT    P8OUT
#define LSM_VOLTAGES_PORT   P8DIR
#define LSM_Vdd_IO_EN_R     BIT0
#define LSM_Vdd_EN_R        BIT1

#define ASM_INT1_OUT   P6OUT
#define ASM_INT1_DIR   P6DIR
#define ASM_INT1_PIN   BIT5

#define DUMMY   0xFF

uint8_t RXData = 0x0;

/* Configures the following MSP430 GPIO pins to outputs:
 *  P8.0 (LSM_Vdd_IO_EN_R)
 *  P8.1 (LSM_Vdd_EN_R)
 *  P6.5 (MSP_INT1_A_G)
 */
void asm330_configure_vdd_and_int1_gpios_to_output(void)
{
    ASM_INT1_DIR |= ASM_INT1_PIN;
    LSM_VOLTAGES_PORT |= (LSM_Vdd_IO_EN_R | LSM_Vdd_EN_R);
}

/* Configures the relevant SPI pins connected to the asm330 device and initializes
 * eUSCI A1 registers for operation with the asm330 device.
 * The MSP430 pins that will be configured are:
 * P2.3 (MSP_IMU_SPI_STE)
 * P2.4 (MSP_IMU_SPI_CLK)
 * P2.5 (MSP_IMU_SPI_SIMO)
 * P2.6 (MSP_IMU_SPI_SOMI)
 */
void asm330_spi_init(void)
{
    CSCTL0_H = CSKEY_H; // Unlock Clock System registers

    // Reset SELS bits of CTL2 (bits 4-6)
    CSCTL2 &= ~(SELS);

    // Select DCO as the clock source for SMCLK (writes 0x3 to SELS bits of CTL2)
    CSCTL2 |= SELS_3;

    // Reset DIVS bits of CTL3 (bits 4-6)
    CSCTL3 &= ~(DIVS);

    // Select no frequency divider (writes 0x0 to DIVS bits of CTL3 - divides the frequency of the SMCLK clock source by 1)
    CSCTL3 |= DIVS_1;

    CSCTL0_H = 0;   // Lock Clock System registers

    UCA1CTLW0 = UCSWRST;    // **Put state machine in reset**

    /*
     * Configure as SPI master mode.
     * UCCKPL_1 = Clock Polarity inactivity high
     * UCCKPH_0 = Data is changed on the first UCLK edge and captured on the following edge
     * UCMSB = MSB First
     * UCSYNC = Synchronous mode
     * UCMST = Master mode
     * UCMODE_2 = 4-pin SPI, STE Active Low
     * UCSSEL__SMCLK = Select clock source SMCLK
     * UCSTEM = set 4-pin functionality - STE pin generate the enable signal for a 4-wire slave
     */
    UCA1CTLW0 |= UCCKPL_1 | UCCKPH_0 | UCMSB | UCSYNC | UCMST | UCMODE_2 | UCSSEL__SMCLK | UCSTEM;

    // Bit clock prescaler setting
    // divided by 2 as MSP430 clock frequency may be set higher than ASM330 maximum SPI clock frequency which is 10Mhz
    // This way we insure that the functions would work properly on all common clock rates of the MSP430 cpu from 1 MHz to 16 MHz inclusive
    UCA1BRW = 0x2;

    // Configure CS pin
    SLAVE_CS_OUT |= SLAVE_CS_PIN;
    SLAVE_CS_DIR |= SLAVE_CS_PIN;

    // Configure SPI ports
    P2SEL0 &= ~(BIT5 | BIT6 | BIT4); // USCI_A1 SCLK, MOSI, MISO
    P2SEL1 |= (BIT5 | BIT6 | BIT4);

    UCA1CTLW0 &= ~UCSWRST;  // **Initialize USCI state machine**

    // necessary delay for the eUSCI module to initialize and stabilize
    __delay_cycles(100);
}

/* Powers up the asm330 device using the following sequence:
 * 1. Set ASM INT1 pin to 0 (MSP430 P6-5).
 * 2. Turn on the following two power lines simultaneously: VDD, VDD_IO.
 * This function shall be called only after both asm330_spi_init and
 * asm330_configure_vdd_and_int1_gpios_to_output have been invoked.
 * Important note:
 * After calling this function, the user must wait until the device powers-up
 * and then must also call the asm330_spi_disable_i2c function.
 * For more information, refer to table 4 in ASM330LHH data sheet Rev 4 from May 2020 [1]
 * (device turn-on time and application hints, pages 17 and 38).
 * [1] http://romcs70:7001/RafaelApp/temp/usr3/MasterIC/IC/SGST/SGST-S-A0010523952/SGST-S-A0010523952-1.pdf
 */
void asm330_spi_power_up(void)
{
   // Reset ASM INT1 pin
   ASM_INT1_OUT &= ~ASM_INT1_PIN;

   // Set VDD and VDD_IO pins to 1
   LSM_VOLTAGES_OUT |= (LSM_Vdd_IO_EN_R | LSM_Vdd_EN_R);
}

/* Disables the i2c interface of the asm330 device according to the application note
 * on page 38 of the ASM330LHH data sheet. (A reference to this document is available
 * in the documentation of the asm330_spi_power_up function above.
 */
void asm330_spi_disable_i2c(void)
{
    // write 0x4 to register 0x13 (CTRL4_C) – sets i2c_disable to 1
    asm330_spi_write_register(0x13, 0x4);

    // write 0xE1 to register 0x18 (CTRL9_XL) – sets DEVICE_CONF to 1, other
    // fields are set to their default value.
    asm330_spi_write_register(0x18, 0xE1);

    __delay_cycles(30);
}

// Powers down the asm330 device by turning off the two power lines simultaneously.
void asm330_spi_power_down(void)
{
    // Set VDD and VDD_IO pins to 0
    LSM_VOLTAGES_OUT &= ~(LSM_Vdd_IO_EN_R | LSM_Vdd_EN_R);
}

// Writes data to a register of the ASM330 device through the SPI interface.
void asm330_spi_write_register(uint8_t reg_address, uint8_t data)
{
    // CS <-- 0
    SLAVE_CS_OUT &= ~(SLAVE_CS_PIN);

    while (!(UCA1IFG & UCTXIFG));              // USCI_A1 TX buffer ready?
    UCA1TXBUF = reg_address;

    // Dummy read to initiate the receive
    while (!(UCA1IFG & UCRXIFG));              // Wait for RX complete
    RXData = UCA1RXBUF;

    while (!(UCA1IFG & UCTXIFG));              // USCI_A1 TX buffer ready?
    UCA1TXBUF = data;

    // Dummy read to initiate the receive
    while (!(UCA1IFG & UCRXIFG));              // Wait for RX complete
    RXData = UCA1RXBUF;

    // wait an additional cpu cycle to satisfy ASM330 CS hold time requirement (20 ns).
    __delay_cycles(1);

    // CS <-- 1
    SLAVE_CS_OUT |= SLAVE_CS_PIN;
}

// Reads data from a register of the ASM330 device through the SPI interface.
uint8_t asm330_spi_read_register(uint8_t reg_address)
{
    // CS <-- 0
    SLAVE_CS_OUT &= ~(SLAVE_CS_PIN);

    // Dummy read to reset UCRXIFG flag and insure proper data receive
    RXData = UCA1RXBUF;

    // Send register address to read from
    while (!(UCA1IFG & UCTXIFG));              // USCI_A1 TX buffer ready?
    UCA1TXBUF = (reg_address | 0x80);

    // Dummy read to initiate the receive
    while (!(UCA1IFG & UCRXIFG));              // Wait for RX complete
    RXData = UCA1RXBUF;

    // Dummy transmit byte (to generate clock pulses for the slave)
    while (!(UCA1IFG & UCTXIFG));              // USCI_A1 TX buffer ready?
    UCA1TXBUF = DUMMY;

    // Read received data
    while (!(UCA1IFG & UCRXIFG));              // Wait for RX complete
    RXData = UCA1RXBUF;

    // wait an additional cpu cycle to satisfy ASM330 CS hold time requirement (20 ns).
    __delay_cycles(1);

    // CS <-- 1
    SLAVE_CS_OUT |= SLAVE_CS_PIN;

    return RXData;
}
