/*
 * Unit tests for util/crc.c
 *
 * Uses Google Test: https://github.com/google/googletest
 */

#include "gtest/gtest.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

extern "C" {
#include "crc.h"
}

class CRC16Test : public testing::Test {
protected:
	virtual void SetUp() {}
	virtual void TearDown() {}
};

TEST_F(CRC16Test, EmptyBuffer) {
	unsigned char buf[] = {};
	unsigned short result = crc16(buf, 0);
	EXPECT_EQ(0x0000, result);
}

TEST_F(CRC16Test, SingleByte) {
	unsigned char buf[] = {0x01};
	unsigned short result = crc16(buf, 1);
	EXPECT_NE(0x0000, result);
}

TEST_F(CRC16Test, KnownPattern_AllZeros) {
	unsigned char buf[] = {0x00, 0x00, 0x00, 0x00};
	unsigned short result = crc16(buf, 4);
	EXPECT_EQ(0x0000, result);
}

TEST_F(CRC16Test, KnownPattern_Sequential) {
	unsigned char buf[] = {0x01, 0x02, 0x03, 0x04};
	unsigned short result = crc16(buf, 4);
	EXPECT_NE(0x0000, result);
}

TEST_F(CRC16Test, DifferentDataGivesDifferentCRC) {
	unsigned char buf1[] = {0x01, 0x02, 0x03};
	unsigned char buf2[] = {0x01, 0x02, 0x04};
	unsigned short crc1 = crc16(buf1, 3);
	unsigned short crc2 = crc16(buf2, 3);
	EXPECT_NE(crc1, crc2);
}

TEST_F(CRC16Test, SameDataGivesSameCRC) {
	unsigned char buf1[] = {0xDE, 0xAD, 0xBE, 0xEF};
	unsigned char buf2[] = {0xDE, 0xAD, 0xBE, 0xEF};
	unsigned short crc1 = crc16(buf1, 4);
	unsigned short crc2 = crc16(buf2, 4);
	EXPECT_EQ(crc1, crc2);
}

TEST_F(CRC16Test, OrderMatters) {
	unsigned char buf1[] = {0x01, 0x02};
	unsigned char buf2[] = {0x02, 0x01};
	unsigned short crc1 = crc16(buf1, 2);
	unsigned short crc2 = crc16(buf2, 2);
	EXPECT_NE(crc1, crc2);
}

TEST_F(CRC16Test, LongerBuffer) {
	unsigned char buf[256];
	for (int i = 0; i < 256; i++) {
		buf[i] = (unsigned char)i;
	}
	unsigned short result = crc16(buf, 256);
	// Just verify it produces a consistent result
	unsigned short result2 = crc16(buf, 256);
	EXPECT_EQ(result, result2);
	EXPECT_NE(0x0000, result);
}

//----------------------------------------
// Tests for crc16_rolling
//----------------------------------------

class CRC16RollingTest : public testing::Test {
protected:
	virtual void SetUp() {}
	virtual void TearDown() {}
};

TEST_F(CRC16RollingTest, InitZeroMatchesCRC16) {
	unsigned char buf[] = {0x01, 0x02, 0x03, 0x04, 0x05};
	unsigned short rolling_result = crc16_rolling(0, buf, 5);
	unsigned short direct_result = crc16(buf, 5);
	EXPECT_EQ(direct_result, rolling_result);
}

TEST_F(CRC16RollingTest, CanComputeIncrementally) {
	unsigned char buf[] = {0x10, 0x20, 0x30, 0x40};

	// Compute in one shot
	unsigned short full = crc16(buf, 4);

	// Compute incrementally: first 2 bytes, then next 2
	unsigned short partial = crc16_rolling(0, buf, 2);
	unsigned short incremental = crc16_rolling(partial, buf + 2, 2);

	EXPECT_EQ(full, incremental);
}

TEST_F(CRC16RollingTest, EmptyBufferPreservesInit) {
	unsigned char buf[] = {};
	unsigned short init = 0x1234;
	unsigned short result = crc16_rolling(init, buf, 0);
	EXPECT_EQ(init, result);
}

TEST_F(CRC16RollingTest, IncrementalMultipleChunks) {
	unsigned char buf[] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};

	unsigned short full = crc16(buf, 6);

	// Compute byte-by-byte
	unsigned short rolling = 0;
	for (int i = 0; i < 6; i++) {
		rolling = crc16_rolling(rolling, &buf[i], 1);
	}

	EXPECT_EQ(full, rolling);
}

TEST_F(CRC16RollingTest, NonZeroInitDiffers) {
	unsigned char buf[] = {0x01, 0x02, 0x03};
	unsigned short result_zero = crc16_rolling(0, buf, 3);
	unsigned short result_nonzero = crc16_rolling(0xFFFF, buf, 3);
	EXPECT_NE(result_zero, result_nonzero);
}
