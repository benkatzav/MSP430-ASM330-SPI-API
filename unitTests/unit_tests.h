/*
 * unit_tests.h
 *
 *  Created on: 27 αιεπι 2023
 *      Author: BENKAT
 */

#ifndef UNIT_TESTS_H_
#define UNIT_TESTS_H_

enum RET_VAL {
    TEST_SUCCESS = 0,
    TEST_FAILURE = 1
};

int test_DCOFreq(uint16_t dcofsel, uint32_t MCLK_freq);

#endif /* UNIT_TESTS_H_ */
