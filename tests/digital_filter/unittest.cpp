/*
 * Unit tests for util/digital_filter.c
 *
 * Uses Google Test: https://github.com/google/googletest
 */

#include "gtest/gtest.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

extern "C" {
#include "digital_filter.h"
}

//----------------------------------------
// Biquad filter tests
//----------------------------------------
class BiquadTest : public testing::Test {
protected:
	Biquad bq;

	virtual void SetUp() {
		memset(&bq, 0, sizeof(Biquad));
	}

	virtual void TearDown() {}
};

TEST_F(BiquadTest, ResetClearsState) {
	bq.z1 = 1.0f;
	bq.z2 = 2.0f;
	biquad_reset(&bq);
	EXPECT_FLOAT_EQ(0.0f, bq.z1);
	EXPECT_FLOAT_EQ(0.0f, bq.z2);
}

TEST_F(BiquadTest, LowpassConfigSetsCoefficients) {
	biquad_config(&bq, BQ_LOWPASS, 0.1f);
	// Coefficients should be non-zero after configuration
	EXPECT_NE(0.0f, bq.a0);
	EXPECT_NE(0.0f, bq.a1);
	EXPECT_NE(0.0f, bq.a2);
}

TEST_F(BiquadTest, HighpassConfigSetsCoefficients) {
	biquad_config(&bq, BQ_HIGHPASS, 0.1f);
	EXPECT_NE(0.0f, bq.a0);
	EXPECT_NE(0.0f, bq.a1);
	EXPECT_NE(0.0f, bq.a2);
}

TEST_F(BiquadTest, LowpassPassesDC) {
	biquad_config(&bq, BQ_LOWPASS, 0.1f);
	biquad_reset(&bq);

	// Feed a constant (DC) signal; output should converge to the input
	float output = 0.0f;
	for (int i = 0; i < 200; i++) {
		output = biquad_process(&bq, 1.0f);
	}
	EXPECT_NEAR(1.0f, output, 0.01f);
}

TEST_F(BiquadTest, HighpassBlocksDC) {
	biquad_config(&bq, BQ_HIGHPASS, 0.1f);
	biquad_reset(&bq);

	// Feed a constant (DC) signal; output should converge to zero
	float output = 0.0f;
	for (int i = 0; i < 200; i++) {
		output = biquad_process(&bq, 1.0f);
	}
	EXPECT_NEAR(0.0f, output, 0.01f);
}

TEST_F(BiquadTest, LowpassAttenuatesHighFreq) {
	biquad_config(&bq, BQ_LOWPASS, 0.05f);
	biquad_reset(&bq);

	// Feed a high-frequency signal (alternating +1/-1)
	float max_output = 0.0f;
	for (int i = 0; i < 200; i++) {
		float input = (i % 2 == 0) ? 1.0f : -1.0f;
		float output = biquad_process(&bq, input);
		if (i > 50) {
			if (fabsf(output) > max_output) {
				max_output = fabsf(output);
			}
		}
	}
	// High-frequency component should be attenuated
	EXPECT_LT(max_output, 0.5f);
}

TEST_F(BiquadTest, ProcessZeroInput) {
	biquad_config(&bq, BQ_LOWPASS, 0.1f);
	biquad_reset(&bq);

	float output = biquad_process(&bq, 0.0f);
	EXPECT_FLOAT_EQ(0.0f, output);
}

//----------------------------------------
// FFT tests
//----------------------------------------
class FFTTest : public testing::Test {
protected:
	virtual void SetUp() {}
	virtual void TearDown() {}
};

TEST_F(FFTTest, DCSignal) {
	// 8-point FFT (m=3, n=8)
	float real[8] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
	float imag[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

	filter_fft(0, 3, real, imag);

	// DC component should be N (=8), all others ~0
	EXPECT_NEAR(8.0f, real[0], 0.001f);
	EXPECT_NEAR(0.0f, imag[0], 0.001f);
	for (int i = 1; i < 8; i++) {
		EXPECT_NEAR(0.0f, real[i], 0.001f);
		EXPECT_NEAR(0.0f, imag[i], 0.001f);
	}
}

TEST_F(FFTTest, SingleFrequency) {
	// 8-point FFT with a single bin1 cosine
	int n = 8;
	float real[8], imag[8];
	for (int i = 0; i < n; i++) {
		real[i] = cosf(2.0f * M_PI * 1.0f * i / n);
		imag[i] = 0.0f;
	}

	filter_fft(0, 3, real, imag);

	// Bin 1 should have magnitude n/2
	float mag1 = sqrtf(real[1] * real[1] + imag[1] * imag[1]);
	EXPECT_NEAR(4.0f, mag1, 0.01f);

	// DC should be ~0
	EXPECT_NEAR(0.0f, real[0], 0.001f);
}

TEST_F(FFTTest, InverseFFTRecovery) {
	// Forward then inverse should recover original signal
	float real_orig[8] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f};
	float real[8], imag[8];

	memcpy(real, real_orig, sizeof(real));
	memset(imag, 0, sizeof(imag));

	// Forward FFT
	filter_fft(0, 3, real, imag);
	// Inverse FFT
	filter_fft(1, 3, real, imag);

	for (int i = 0; i < 8; i++) {
		EXPECT_NEAR(real_orig[i], real[i], 0.001f);
		EXPECT_NEAR(0.0f, imag[i], 0.001f);
	}
}

TEST_F(FFTTest, AllZeros) {
	float real[8] = {0};
	float imag[8] = {0};

	filter_fft(0, 3, real, imag);

	for (int i = 0; i < 8; i++) {
		EXPECT_FLOAT_EQ(0.0f, real[i]);
		EXPECT_FLOAT_EQ(0.0f, imag[i]);
	}
}

//----------------------------------------
// FFTShift tests
//----------------------------------------
class FFTShiftTest : public testing::Test {
protected:
	virtual void SetUp() {}
	virtual void TearDown() {}
};

TEST_F(FFTShiftTest, EvenLength) {
	float data[4] = {1.0f, 2.0f, 3.0f, 4.0f};
	filter_fftshift(data, 4);
	EXPECT_FLOAT_EQ(3.0f, data[0]);
	EXPECT_FLOAT_EQ(4.0f, data[1]);
	EXPECT_FLOAT_EQ(1.0f, data[2]);
	EXPECT_FLOAT_EQ(2.0f, data[3]);
}

TEST_F(FFTShiftTest, DoubleShiftRestores) {
	float data[8] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f};
	float orig[8];
	memcpy(orig, data, sizeof(data));

	filter_fftshift(data, 8);
	filter_fftshift(data, 8);

	for (int i = 0; i < 8; i++) {
		EXPECT_FLOAT_EQ(orig[i], data[i]);
	}
}

//----------------------------------------
// Hamming window tests
//----------------------------------------
class HammingTest : public testing::Test {
protected:
	virtual void SetUp() {}
	virtual void TearDown() {}
};

TEST_F(HammingTest, SymmetricEvenLength) {
	float data[8];
	for (int i = 0; i < 8; i++) {
		data[i] = 1.0f;
	}
	filter_hamming(data, 8);

	// Hamming window is symmetric
	for (int i = 0; i < 4; i++) {
		EXPECT_FLOAT_EQ(data[i], data[7 - i]);
	}
}

TEST_F(HammingTest, EndpointsSmaller) {
	float data[8];
	for (int i = 0; i < 8; i++) {
		data[i] = 1.0f;
	}
	filter_hamming(data, 8);

	// Endpoints should be smaller than center
	EXPECT_LT(data[0], data[3]);
	EXPECT_LT(data[0], data[4]);
}

TEST_F(HammingTest, CenterLargest) {
	float data[8];
	for (int i = 0; i < 8; i++) {
		data[i] = 1.0f;
	}
	filter_hamming(data, 8);

	float max_val = 0.0f;
	for (int i = 0; i < 8; i++) {
		if (data[i] > max_val) {
			max_val = data[i];
		}
	}
	// Maximum should be <= 1.0 (since input was 1.0 and hamming coeffs are <= 1)
	EXPECT_LE(max_val, 1.0f);
	EXPECT_GT(max_val, 0.5f);
}

//----------------------------------------
// ZeroPad tests
//----------------------------------------
class ZeroPadTest : public testing::Test {
protected:
	virtual void SetUp() {}
	virtual void TearDown() {}
};

TEST_F(ZeroPadTest, PadsWithZeros) {
	float data[4] = {1.0f, 2.0f, 3.0f, 4.0f};
	float result[8];

	filter_zeroPad(data, result, 4, 8);

	EXPECT_FLOAT_EQ(1.0f, result[0]);
	EXPECT_FLOAT_EQ(2.0f, result[1]);
	EXPECT_FLOAT_EQ(3.0f, result[2]);
	EXPECT_FLOAT_EQ(4.0f, result[3]);
	EXPECT_FLOAT_EQ(0.0f, result[4]);
	EXPECT_FLOAT_EQ(0.0f, result[5]);
	EXPECT_FLOAT_EQ(0.0f, result[6]);
	EXPECT_FLOAT_EQ(0.0f, result[7]);
}

TEST_F(ZeroPadTest, SameLengthNoPadding) {
	float data[4] = {1.0f, 2.0f, 3.0f, 4.0f};
	float result[4];

	filter_zeroPad(data, result, 4, 4);

	for (int i = 0; i < 4; i++) {
		EXPECT_FLOAT_EQ(data[i], result[i]);
	}
}

//----------------------------------------
// FIR filter tests
//----------------------------------------
class FIRTest : public testing::Test {
protected:
	virtual void SetUp() {}
	virtual void TearDown() {}
};

TEST_F(FIRTest, AddSampleWraps) {
	float buffer[4] = {0};
	uint32_t offset = 0;

	// bits=2 means size=4
	filter_add_sample(buffer, 1.0f, 2, &offset);
	EXPECT_FLOAT_EQ(1.0f, buffer[0]);
	EXPECT_EQ(1u, offset);

	filter_add_sample(buffer, 2.0f, 2, &offset);
	filter_add_sample(buffer, 3.0f, 2, &offset);
	filter_add_sample(buffer, 4.0f, 2, &offset);
	EXPECT_EQ(0u, offset); // Should wrap around

	filter_add_sample(buffer, 5.0f, 2, &offset);
	EXPECT_FLOAT_EQ(5.0f, buffer[0]); // Overwrites first
	EXPECT_EQ(1u, offset);
}

TEST_F(FIRTest, RunFIRIteration) {
	// Simple averaging filter with size 4 (bits=2)
	float filter[4] = {0.25f, 0.25f, 0.25f, 0.25f};
	float vector[4] = {1.0f, 2.0f, 3.0f, 4.0f};

	float result = filter_run_fir_iteration(vector, filter, 2, 0);
	EXPECT_NEAR(2.5f, result, 0.001f);
}

TEST_F(FIRTest, RunFIRIterationWithOffset) {
	float filter[4] = {1.0f, 0.0f, 0.0f, 0.0f};
	float vector[4] = {10.0f, 20.0f, 30.0f, 40.0f};

	// With offset=2, it should start reading from index 2
	float result = filter_run_fir_iteration(vector, filter, 2, 2);
	EXPECT_NEAR(30.0f, result, 0.001f);
}
