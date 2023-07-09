#include <stdio.h>
#include <stdint.h>
#include <msp430.h>

#include "unitTests/unit_tests.h"

int main(void)
{
    volatile uint8_t retval = 0x0;

    retval = test_DCOFreq(DCOFSEL_0, 1000000);    // 1 Mhz frequency test

    printf("1Mhz test %s\n", retval ? "FAIL" : "SUCCESS");

    retval = test_DCOFreq(DCOFSEL_3, 8000000);    // 8 Mhz frequency test

    printf("8Mhz test %s\n", retval ? "FAIL" : "SUCCESS");

    retval = test_DCOFreq(DCOFSEL_4, 16000000);    // 16 Mhz frequency test

    printf("16Mhz test %s\n", retval ? "FAIL" : "SUCCESS");

    __bis_SR_register(LPM0_bits);   // cpu off

    while(1)
    {
        __no_operation();
    }

//	return 0;
}
