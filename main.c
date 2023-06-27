#include <stdint.h>
#include <msp430.h>

#include "unitTests/unit_tests.h"

int main(void)
{
//    test_DCOFreq(DCOFSEL_0);    // 1 Mhz frequency test

//    test_DCOFreq(DCOFSEL_3);    // 8 Mhz frequency test

    test_DCOFreq(DCOFSEL_4);    // 16 Mhz frequency test

	return 0;
}
