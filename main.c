#include <stdint.h>
#include <msp430.h>

#include "unitTests/unit_tests.h"

int main(void)
{
    test_DCOFreq(DCOFSEL_0, 1000000);    // 1 Mhz frequency test

    test_DCOFreq(DCOFSEL_3, 8000000);    // 8 Mhz frequency test

    test_DCOFreq(DCOFSEL_4, 16000000);    // 16 Mhz frequency test

    __bis_SR_register(LPM0_bits);   // cpu off

    while(1)
    {
        __no_operation();
    }

//	return 0;
}
