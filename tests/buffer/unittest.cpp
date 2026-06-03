/*
 * Unit tests for util/buffer.c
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
#include "buffer.h"
}

//----------------------------------------
// 16-bit integer tests
//----------------------------------------
class Buffer16Test : public testing::Test {
protected:
	uint8_t buf[64];
	int32_t ind;

	virtual void SetUp() {
		memset(buf, 0, sizeof(buf));
		ind = 0;
	}
	virtual void TearDown() {}
};

TEST_F(Buffer16Test, AppendGetInt16_Positive) {
	int16_t val = 12345;
	buffer_append_int16(buf, val, &ind);
	EXPECT_EQ(2, ind);

	ind = 0;
	int16_t result = buffer_get_int16(buf, &ind);
	EXPECT_EQ(val, result);
	EXPECT_EQ(2, ind);
}

TEST_F(Buffer16Test, AppendGetInt16_Negative) {
	int16_t val = -12345;
	buffer_append_int16(buf, val, &ind);

	ind = 0;
	int16_t result = buffer_get_int16(buf, &ind);
	EXPECT_EQ(val, result);
}

TEST_F(Buffer16Test, AppendGetInt16_Zero) {
	int16_t val = 0;
	buffer_append_int16(buf, val, &ind);

	ind = 0;
	int16_t result = buffer_get_int16(buf, &ind);
	EXPECT_EQ(val, result);
}

TEST_F(Buffer16Test, AppendGetInt16_MinMax) {
	buffer_append_int16(buf, INT16_MIN, &ind);
	buffer_append_int16(buf, INT16_MAX, &ind);
	EXPECT_EQ(4, ind);

	ind = 0;
	EXPECT_EQ(INT16_MIN, buffer_get_int16(buf, &ind));
	EXPECT_EQ(INT16_MAX, buffer_get_int16(buf, &ind));
}

TEST_F(Buffer16Test, AppendGetUint16) {
	uint16_t val = 65535;
	buffer_append_uint16(buf, val, &ind);

	ind = 0;
	uint16_t result = buffer_get_uint16(buf, &ind);
	EXPECT_EQ(val, result);
}

TEST_F(Buffer16Test, AppendGetUint16_Zero) {
	uint16_t val = 0;
	buffer_append_uint16(buf, val, &ind);

	ind = 0;
	uint16_t result = buffer_get_uint16(buf, &ind);
	EXPECT_EQ(val, result);
}

//----------------------------------------
// 32-bit integer tests
//----------------------------------------
class Buffer32Test : public testing::Test {
protected:
	uint8_t buf[64];
	int32_t ind;

	virtual void SetUp() {
		memset(buf, 0, sizeof(buf));
		ind = 0;
	}
	virtual void TearDown() {}
};

TEST_F(Buffer32Test, AppendGetInt32_Positive) {
	int32_t val = 123456789;
	buffer_append_int32(buf, val, &ind);
	EXPECT_EQ(4, ind);

	ind = 0;
	int32_t result = buffer_get_int32(buf, &ind);
	EXPECT_EQ(val, result);
	EXPECT_EQ(4, ind);
}

TEST_F(Buffer32Test, AppendGetInt32_Negative) {
	int32_t val = -123456789;
	buffer_append_int32(buf, val, &ind);

	ind = 0;
	int32_t result = buffer_get_int32(buf, &ind);
	EXPECT_EQ(val, result);
}

TEST_F(Buffer32Test, AppendGetInt32_MinMax) {
	buffer_append_int32(buf, INT32_MIN, &ind);
	buffer_append_int32(buf, INT32_MAX, &ind);

	ind = 0;
	EXPECT_EQ(INT32_MIN, buffer_get_int32(buf, &ind));
	EXPECT_EQ(INT32_MAX, buffer_get_int32(buf, &ind));
}

TEST_F(Buffer32Test, AppendGetUint32) {
	uint32_t val = 0xDEADBEEF;
	buffer_append_uint32(buf, val, &ind);

	ind = 0;
	uint32_t result = buffer_get_uint32(buf, &ind);
	EXPECT_EQ(val, result);
}

TEST_F(Buffer32Test, AppendGetUint32_Zero) {
	uint32_t val = 0;
	buffer_append_uint32(buf, val, &ind);

	ind = 0;
	uint32_t result = buffer_get_uint32(buf, &ind);
	EXPECT_EQ(val, result);
}

//----------------------------------------
// 64-bit integer tests
//----------------------------------------
class Buffer64Test : public testing::Test {
protected:
	uint8_t buf[64];
	int32_t ind;

	virtual void SetUp() {
		memset(buf, 0, sizeof(buf));
		ind = 0;
	}
	virtual void TearDown() {}
};

TEST_F(Buffer64Test, AppendGetInt64_Positive) {
	int64_t val = 1234567890123456789LL;
	buffer_append_int64(buf, val, &ind);
	EXPECT_EQ(8, ind);

	ind = 0;
	int64_t result = buffer_get_int64(buf, &ind);
	EXPECT_EQ(val, result);
	EXPECT_EQ(8, ind);
}

TEST_F(Buffer64Test, AppendGetInt64_Negative) {
	int64_t val = -1234567890123456789LL;
	buffer_append_int64(buf, val, &ind);

	ind = 0;
	int64_t result = buffer_get_int64(buf, &ind);
	EXPECT_EQ(val, result);
}

TEST_F(Buffer64Test, AppendGetInt64_MinMax) {
	buffer_append_int64(buf, INT64_MIN, &ind);

	ind = 0;
	EXPECT_EQ(INT64_MIN, buffer_get_int64(buf, &ind));
}

TEST_F(Buffer64Test, AppendGetUint64) {
	uint64_t val = 0xDEADBEEFCAFEBABEULL;
	buffer_append_uint64(buf, val, &ind);

	ind = 0;
	uint64_t result = buffer_get_uint64(buf, &ind);
	EXPECT_EQ(val, result);
}

//----------------------------------------
// Float tests
//----------------------------------------
class BufferFloatTest : public testing::Test {
protected:
	uint8_t buf[64];
	int32_t ind;

	virtual void SetUp() {
		memset(buf, 0, sizeof(buf));
		ind = 0;
	}
	virtual void TearDown() {}
};

TEST_F(BufferFloatTest, Float16_RoundTrip) {
	float val = 12.5f;
	float scale = 100.0f;
	buffer_append_float16(buf, val, scale, &ind);
	EXPECT_EQ(2, ind);

	ind = 0;
	float result = buffer_get_float16(buf, scale, &ind);
	EXPECT_NEAR(val, result, 0.01f);
}

TEST_F(BufferFloatTest, Float16_Negative) {
	float val = -7.25f;
	float scale = 100.0f;
	buffer_append_float16(buf, val, scale, &ind);

	ind = 0;
	float result = buffer_get_float16(buf, scale, &ind);
	EXPECT_NEAR(val, result, 0.01f);
}

TEST_F(BufferFloatTest, Float32_RoundTrip) {
	float val = 3.14159f;
	float scale = 10000.0f;
	buffer_append_float32(buf, val, scale, &ind);
	EXPECT_EQ(4, ind);

	ind = 0;
	float result = buffer_get_float32(buf, scale, &ind);
	EXPECT_NEAR(val, result, 0.001f);
}

TEST_F(BufferFloatTest, Float32_Negative) {
	float val = -999.99f;
	float scale = 100.0f;
	buffer_append_float32(buf, val, scale, &ind);

	ind = 0;
	float result = buffer_get_float32(buf, scale, &ind);
	EXPECT_NEAR(val, result, 0.01f);
}

TEST_F(BufferFloatTest, Float32Auto_Positive) {
	float val = 123.456f;
	buffer_append_float32_auto(buf, val, &ind);
	EXPECT_EQ(4, ind);

	ind = 0;
	float result = buffer_get_float32_auto(buf, &ind);
	EXPECT_NEAR(val, result, 0.001f);
}

TEST_F(BufferFloatTest, Float32Auto_Negative) {
	float val = -987.654f;
	buffer_append_float32_auto(buf, val, &ind);

	ind = 0;
	float result = buffer_get_float32_auto(buf, &ind);
	EXPECT_NEAR(val, result, 0.01f);
}

TEST_F(BufferFloatTest, Float32Auto_Zero) {
	float val = 0.0f;
	buffer_append_float32_auto(buf, val, &ind);

	ind = 0;
	float result = buffer_get_float32_auto(buf, &ind);
	EXPECT_FLOAT_EQ(0.0f, result);
}

TEST_F(BufferFloatTest, Float32Auto_VerySmall) {
	float val = 1.0e-10f;
	buffer_append_float32_auto(buf, val, &ind);

	ind = 0;
	float result = buffer_get_float32_auto(buf, &ind);
	EXPECT_NEAR(val, result, fabsf(val) * 0.01f);
}

TEST_F(BufferFloatTest, Float32Auto_VeryLarge) {
	float val = 1.0e10f;
	buffer_append_float32_auto(buf, val, &ind);

	ind = 0;
	float result = buffer_get_float32_auto(buf, &ind);
	EXPECT_NEAR(val, result, fabsf(val) * 0.001f);
}

TEST_F(BufferFloatTest, Float32Auto_Subnormal) {
	// Subnormal numbers should be treated as zero
	float val = 1.0e-39f;
	buffer_append_float32_auto(buf, val, &ind);

	ind = 0;
	float result = buffer_get_float32_auto(buf, &ind);
	EXPECT_FLOAT_EQ(0.0f, result);
}

TEST_F(BufferFloatTest, Double64_RoundTrip) {
	double val = 123456.789012;
	double scale = 1000000.0;
	buffer_append_double64(buf, val, scale, &ind);
	EXPECT_EQ(8, ind);

	ind = 0;
	double result = buffer_get_double64(buf, scale, &ind);
	EXPECT_NEAR(val, result, 0.000001);
}

TEST_F(BufferFloatTest, Float64Auto_RoundTrip) {
	double val = 12345.6789;
	buffer_append_float64_auto(buf, val, &ind);
	EXPECT_EQ(8, ind);

	ind = 0;
	double result = buffer_get_float64_auto(buf, &ind);
	EXPECT_NEAR(val, result, 0.01);
}

//----------------------------------------
// Sequential/multi-value tests
//----------------------------------------
class BufferSequentialTest : public testing::Test {
protected:
	uint8_t buf[128];
	int32_t ind;

	virtual void SetUp() {
		memset(buf, 0, sizeof(buf));
		ind = 0;
	}
	virtual void TearDown() {}
};

TEST_F(BufferSequentialTest, MultipleValuesSequential) {
	int16_t v16 = -100;
	int32_t v32 = 200000;
	uint16_t vu16 = 50000;
	float vf = 3.14f;

	buffer_append_int16(buf, v16, &ind);
	buffer_append_int32(buf, v32, &ind);
	buffer_append_uint16(buf, vu16, &ind);
	buffer_append_float32_auto(buf, vf, &ind);
	EXPECT_EQ(12, ind);

	ind = 0;
	EXPECT_EQ(v16, buffer_get_int16(buf, &ind));
	EXPECT_EQ(v32, buffer_get_int32(buf, &ind));
	EXPECT_EQ(vu16, buffer_get_uint16(buf, &ind));
	EXPECT_NEAR(vf, buffer_get_float32_auto(buf, &ind), 0.001f);
	EXPECT_EQ(12, ind);
}

TEST_F(BufferSequentialTest, BigEndianByteOrder) {
	// Verify big-endian byte order
	uint32_t val = 0x12345678;
	buffer_append_uint32(buf, val, &ind);

	EXPECT_EQ(0x12, buf[0]);
	EXPECT_EQ(0x34, buf[1]);
	EXPECT_EQ(0x56, buf[2]);
	EXPECT_EQ(0x78, buf[3]);
}

TEST_F(BufferSequentialTest, Uint16_BigEndian) {
	uint16_t val = 0xABCD;
	buffer_append_uint16(buf, val, &ind);

	EXPECT_EQ(0xAB, buf[0]);
	EXPECT_EQ(0xCD, buf[1]);
}
