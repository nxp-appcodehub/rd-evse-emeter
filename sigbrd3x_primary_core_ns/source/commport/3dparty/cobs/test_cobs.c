#include <stdio.h>
#include <assert.h>
#include "cobs.h"

#ifdef UNIT_TEST_COBS_BYTE_DECODE
void test_cobs_decode_byte()
{
    cobs_decoder_state_t state = {0, 0, 0};
    uint8_t output_byte;
    status_t status;

   // Test 1: Decode a simple COBS encoded stream
	uint8_t input1[] = {0x03, 0x11, 0x22, 0x01, 0x00};
	uint8_t expected_output1[] = {0x11, 0x22, 0x00};
	size_t input_length1 = sizeof(input1);
	size_t output_index1 = 0;

	cobs_decoder_init(&state);
	for (size_t i = 0; i < input_length1; i++) {
		status = cobs_decode_byte_stream(input1[i], &output_byte, &state);
		if (status == kStatus_Success && state.valid_output == true) {
			assert(output_byte == expected_output1[output_index1++]);
		}
	}
	assert(output_index1 == sizeof(expected_output1));

	// Test 2: Decode a stream with multiple zero bytes
	uint8_t input2[] = {0x02, 0x11, 0x02, 0x22, 0x1, 0x00};
	uint8_t expected_output2[] = {0x11, 0x00, 0x22, 0x00};
	size_t input_length2 = sizeof(input2);
	size_t output_index2 = 0;
	cobs_decoder_init(&state);

	for (size_t i = 0; i < input_length2; i++) {
		status = cobs_decode_byte_stream(input2[i], &output_byte, &state);
		if (status == kStatus_Success && state.valid_output == true) {
			assert(output_byte == expected_output2[output_index2++]);
		}
	}
	assert(output_index2 == sizeof(expected_output2));

	// Test 3: Decode a stream with all zero bytes
	uint8_t input3[] = {0x01, 0x01, 0x01, 0x01, 0x00};
	uint8_t expected_output3[] = {0x00, 0x00, 0x00};
	size_t input_length3 = sizeof(input3);
	size_t output_index3 = 0;
	state = (cobs_decoder_state_t){0, 0, 0}; // Reset state

	for (size_t i = 0; i < input_length3; i++) {
		status = cobs_decode_byte_stream(input3[i], &output_byte, &state);
		if (status == kStatus_Success && state.valid_output == true) {
			assert(output_byte == expected_output3[output_index3++]);
		}
	}
	assert(output_index3 == sizeof(expected_output3));

	printf("All tests passed!\n");
}
#endif /* UNIT_TEST_COBS_BYTE_DECODE */

#ifdef UNIT_TEST_COBS_ENCODE
void test_cobs_encode() {
    // Test 1: Basic valid input
    uint8_t input1[] = {0x00, 0x11, 0x00};
    uint8_t output1[5];
    size_t output_length1 = sizeof(output1);
    status_t status1 = cobs_encode(input1, sizeof(input1), output1, &output_length1);
    assert(status1 == kStatus_Success);
    assert(output_length1 == 5);
    assert(output1[0] == 0x01);
    assert(output1[1] == 0x02);
    assert(output1[2] == 0x11);
    assert(output1[3] == 0x01);
    assert(output1[4] == 0x00);

    // Test 2: Input with no zero bytes
    uint8_t input2[] = {0x11, 0x22, 0x33};
    uint8_t output2[5];
    size_t output_length2 = sizeof(output2);
    status_t status2 = cobs_encode(input2, sizeof(input2), output2, &output_length2);
    assert(status2 == kStatus_Success);
    assert(output_length2 == 5);
    assert(output2[0] == 0x04);
    assert(output2[1] == 0x11);
    assert(output2[2] == 0x22);
    assert(output2[3] == 0x33);
    assert(output2[4] == 0x00);

    // Test 3: Input with multiple zero bytes
    uint8_t input3[] = {0x00, 0x00, 0x00};
    uint8_t output3[5];
    size_t output_length3 = sizeof(output3);
    status_t status3 = cobs_encode(input3, sizeof(input3), output3, &output_length3);
    assert(status3 == kStatus_Success);
    assert(output_length3 == 5);
    assert(output3[0] == 0x01);
    assert(output3[1] == 0x01);
    assert(output3[2] == 0x01);
    assert(output3[3] == 0x01);
    assert(output3[4] == 0x00);

    // Test 4: Input with maximum code byte
    uint8_t input4[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    uint8_t output4[17];
    size_t output_length4 = sizeof(output4);
    status_t status4 = cobs_encode(input4, sizeof(input4), output4, &output_length4);
    assert(status4 == kStatus_Success);
    assert(output_length4 == 17);
    assert(output4[0] == 0x10);
    for (int i = 0; i < 15; i++) {
        assert(output4[i + 1] == input4[i]);
    }
    assert(output4[16] == 0x00);

    printf("All tests passed!\n");
}
#endif /* UNIT_TEST_COBS_ENCODE */

#ifdef UNIT_TEST_COBS_DECODE
void test_cobs_decode() {
    uint8_t input1[] = {0x03, 0x11, 0x22, 0x01, 0x00};
    uint8_t output1[4];
    size_t output_length1 = sizeof(output1);
    status_t status1 = cobs_decode(input1, sizeof(input1), output1, &output_length1);
    assert(status1 == kStatus_Success);
    assert(output_length1 == 3);
    assert(output1[0] == 0x11);
    assert(output1[1] == 0x22);
    assert(output1[2] == 0x00);

    uint8_t input2[] = {0x02, 0x11, 0x01, 0x22, 0x00};
    uint8_t output2[5];
    size_t output_length2 = sizeof(output2);
    status_t status2 = cobs_decode(input2, sizeof(input2), output2, &output_length2);
    assert(status2 != kStatus_Success);

    uint8_t input3[] = {0x01, 0x00};
    uint8_t output3[2];
    size_t output_length3 = sizeof(output3);
    status_t status3 = cobs_decode(input3, sizeof(input3), output3, &output_length3);
    assert(status3 != kStatus_Success);

    uint8_t input4[] = {0x04, 0x11, 0x22, 0x33, 0x01, 0x00};
    uint8_t output4[5];
    size_t output_length4 = sizeof(output4);
    status_t status4 = cobs_decode(input4, sizeof(input4), output4, &output_length4);
    assert(status4 == kStatus_Success);
    assert(output_length4 == 4);
    assert(output4[0] == 0x11);
    assert(output4[1] == 0x22);
    assert(output4[2] == 0x33);
    assert(output4[3] == 0x00);

    // Test 7: Input with all zero bytes
    uint8_t input7[] = {0x01, 0x01, 0x01, 0x01, 0x01, 0x00};
    uint8_t output7[5];
    size_t output_length7 = sizeof(output7);
    status_t status7 = cobs_decode(input7, sizeof(input7), output7, &output_length7);
    assert(status7 == kStatus_Success);
    assert(output_length7 == 4);
    assert(output7[0] == 0x00);
    assert(output7[1] == 0x00);
    assert(output7[2] == 0x00);
    assert(output7[3] == 0x00);

    uint8_t input8[] = {0x02, 0x11, 0x01, 0x01, 0x01, 0x00};
    output_length7 = sizeof(output7);
    status7 = cobs_decode(input8, sizeof(input8), output7, &output_length7);
    assert(status7 == kStatus_Success);
    assert(output_length7 == 4);
    assert(output7[0] == 0x11);
    assert(output7[1] == 0x00);
    assert(output7[2] == 0x00);
    assert(output7[3] == 0x00);

    output_length7 = 3;
    status7 = cobs_decode(input8, sizeof(input8), output7, &output_length7);
    assert(status7 != kStatus_Success);

    printf("All tests passed!\n");
}
#endif /* UNIT_TEST_COBS_DECODE */


