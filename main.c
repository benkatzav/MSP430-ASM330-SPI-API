#include <msp430.h> 
#include <stdint.h>

#include "asm330_spi_api.h"

uint8_t asm330_id = 0x0;

int main(void)
{
	WDTCTL = WDTPW | WDTHOLD;	// stop watchdog timer
	
    // Disable the GPIO power-on default high-impedance mode to activate
    // previously configured port settings
    PM5CTL0 &= ~LOCKLPM5;

    asm330_configure_vdd_and_int1_gpios_to_output();

    asm330_spi_init();

    asm330_spi_power_up();
    __delay_cycles(35000);

    asm330_spi_disable_i2c();

    // read from register 0x0F (WHO_AM_I) - receive ID
    asm330_id = asm330_spi_read_register(0x0F);

    __bis_SR_register(LPM0_bits);

    while(1)
    {
        __no_operation();
    }
//	return 0;
}
