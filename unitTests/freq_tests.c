#include <msp430.h>
#include <stdint.h>
#include "asm330_spi_api.h"
#include "unit_tests.h"

uint8_t asm330_id = 0x0;

int test_1MhzFreq(void)
{
    WDTCTL = WDTPW | WDTHOLD;   // stop watchdog timer

    // Disable the GPIO power-on default high-impedance mode to activate
    // previously configured port settings
    PM5CTL0 &= ~LOCKLPM5;

    // insuring asm330 power is off before configuring ports and initializing SPI master
    asm330_spi_power_down();

    asm330_configure_vdd_and_int1_gpios_to_output();

    // turn off delay 200ms
    __delay_cycles(200000);

    CSCTL0_H = CSKEY_H; // Unlock Clock System registers

    // Set DCO frequency to 1Mhz
    CSCTL1 = DCOFSEL_0;

    // Delay by ~10us to let DCO settle
    __delay_cycles(23);

    CSCTL0_H = 0; // Unlock Clock System registers

    asm330_spi_init();

    asm330_spi_power_up();

    // delay for 35ms (asm330 turn on time - initiate and obtain stable sensitivity) assumes clock freq is 1Mhz
    __delay_cycles(35000);

    asm330_spi_disable_i2c();

    // read from register 0x0F (WHO_AM_I) - receive ID
    asm330_id = asm330_spi_read_register(0x0F);

    __bis_SR_register(LPM0_bits);   // cpu off

    while(1)
    {
        __no_operation();
    }
//  return 0;
}

int test_8MhzFreq(void)
{
    WDTCTL = WDTPW | WDTHOLD;   // stop watchdog timer

    // Disable the GPIO power-on default high-impedance mode to activate
    // previously configured port settings
    PM5CTL0 &= ~LOCKLPM5;

    // insuring asm330 power is off before configuring ports and initializing SPI master
    asm330_spi_power_down();

    asm330_configure_vdd_and_int1_gpios_to_output();

    // turn off delay 200ms
    __delay_cycles(200000);

    CSCTL0_H = CSKEY_H; // Unlock Clock System registers

    // Set DCO frequency to 8Mhz
    CSCTL1 = DCOFSEL_0 + DCOFSEL_3;

    // Delay by ~10us to let DCO settle
    __delay_cycles(40);

    CSCTL0_H = 0; // Unlock Clock System registers

    asm330_spi_init();

    asm330_spi_power_up();

    // delay for 35ms (asm330 turn on time - initiate and obtain stable sensitivity) assumes clock freq is 8Mhz
    __delay_cycles(280000);

    asm330_spi_disable_i2c();

    // read from register 0x0F (WHO_AM_I) - receive ID
    asm330_id = asm330_spi_read_register(0x0F);

    __bis_SR_register(LPM0_bits);   // cpu off

    while(1)
    {
        __no_operation();
    }
//  return 0;
}

int test_16MhzFreq(void)
{
    WDTCTL = WDTPW | WDTHOLD;   // stop watchdog timer

    // Disable the GPIO power-on default high-impedance mode to activate
    // previously configured port settings
    PM5CTL0 &= ~LOCKLPM5;

    // insuring asm330 power is off before configuring ports and initializing SPI master
    asm330_spi_power_down();

    asm330_configure_vdd_and_int1_gpios_to_output();

    // turn off delay 200ms
    __delay_cycles(200000);

    CSCTL0_H = CSKEY_H; // Unlock Clock System registers

    // Set DCO frequency to 16Mhz
    CSCTL1 = DCOFSEL_0 + DCOFSEL_4;

    // Delay by ~10us to let DCO settle
    __delay_cycles(60);

    CSCTL0_H = 0; // Unlock Clock System registers

    asm330_spi_init();

    asm330_spi_power_up();

    // delay for 35ms (asm330 turn on time - initiate and obtain stable sensitivity) assumes clock freq is 16Mhz
    __delay_cycles(560000);

    asm330_spi_disable_i2c();

    // read from register 0x0F (WHO_AM_I) - receive ID
    asm330_id = asm330_spi_read_register(0x0F);

    __bis_SR_register(LPM0_bits);   // cpu off

    while(1)
    {
        __no_operation();
    }
//  return 0;
}
