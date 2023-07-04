#include <stdint.h>
#include <msp430.h>

#include "unit_tests.h"
#include "asm330_spi_api.h"

#define MCLK_FREQ 16000000

int test_DCOFreq(uint16_t dcofsel)
{
    WDTCTL = WDTPW | WDTHOLD;   // stop watchdog timer

    // Variables declared as volatile to bypass debugger optimization
    // Now variables value will show up under Expressions window
    volatile uint8_t asm330_id = 0x0;


    // Disable the GPIO power-on default high-impedance mode to activate
    // previously configured port settings
    PM5CTL0 &= ~LOCKLPM5;

    // insuring asm330 power is off before configuring ports and initializing SPI master
    asm330_spi_power_down();

    asm330_configure_vdd_and_int1_gpios_to_output();

    // turn off delay 200ms
    __delay_cycles(200000);

    // --------------------------- MSP430 Clock System Configurations ---------------------------

    // Configure one FRAM waitstate as required by the device datasheet for MCLK
    // operation beyond 8MHz _before_ configuring the clock system.
    FRCTL0 = FRCTLPW | NWAITS_1;

    // Clock System Setup
    CSCTL0_H = CSKEY_H;                     // Unlock CS registers

    CSCTL1 = DCOFSEL_0;                     // Set DCO to 1MHz

    // Set SMCLK = MCLK = DCO, ACLK = VLOCLK
    CSCTL2 = SELA__VLOCLK | SELS__DCOCLK | SELM__DCOCLK;

    // Per Device Errata set divider to 4 before changing frequency to
    // prevent out of spec operation from overshoot transient
    CSCTL3 = DIVA__4 | DIVS__4 | DIVM__4;   // Set all corresponding clk sources to divide by 4 for errata

    CSCTL1 = dcofsel | DCORSEL;           // Set DCO to 16MHz

    // Delay by ~10us to let DCO settle. 60 cycles = 20 cycles buffer + (10us / (1/4MHz))
    __delay_cycles(60);

    CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;   // Set all dividers to 1 for 16MHz operation

    CSCTL0_H = 0;                           // Lock CS registers                      // Lock CS registers

    // ----------------------------------------------------------------------------------------------


    asm330_configure_SMCLK();

    asm330_spi_init(MCLK_FREQ);

    asm330_spi_power_up();

    // delay for 35ms (asm330 turn on time - initiate and obtain stable sensitivity)
    if(dcofsel == DCOFSEL_0)
        __delay_cycles(35000);
    else if(dcofsel == DCOFSEL_3)
        __delay_cycles(229000);
    else if(dcofsel == DCOFSEL_4)
        __delay_cycles(458000);
    else
        __delay_cycles(686000);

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
