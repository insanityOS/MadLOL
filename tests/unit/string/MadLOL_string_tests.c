#define MADLOL_CREATE_REFERENCE_PIXEL
#include "MadLOL_string.h"
#include "MadLOL_types.h"
#include "MockMadLOL_char.h"
#include "unity.h"

#define TEST_WIDTH_LARGE 320
#define TEST_HEIGHT_LARGE 240

void setUp(void) {
  MockMadLOL_char_Init();
}

void tearDown(void) {
  verifyTest();
  MockMadLOL_char_Destroy();
}

void verifyTest(void) {
  MockMadLOL_char_Verify();
}

void test_printString_success_allIn(void) {
  MadLOL_Status_t status_expected = LOL_SUCCESS;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  for (size_t i = 0; i < 12; i++) {
    MadLOL_Coord coord_expected = coord_test;
    coord_expected.x += i * 8;
    MadLOL_putChar_ExpectAndReturn(fb_test, str_test.str[i], coord_expected, color_test, LOL_SUCCESS);
  }

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString(fb_test, str_test, coord_test, color_test),
                            "Returned status was not success.");
}

void test_printString_success_partiallyIn(void) {
  MadLOL_Status_t status_expected = LOL_SUCCESS;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  for (size_t i = 0; i < 11; i++) {
    MadLOL_Coord coord_expected = coord_test;
    coord_expected.x += i * 8;
    MadLOL_putChar_ExpectAndReturn(fb_test, str_test.str[i], coord_expected, color_test, LOL_BADBOUNDS);
  }

  MadLOL_Coord coord_expected = coord_test;
  coord_expected.x += 11 * 8;
  MadLOL_putChar_ExpectAndReturn(fb_test, str_test.str[11], coord_expected, color_test, LOL_SUCCESS);

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString(fb_test, str_test, coord_test, color_test),
                            "Returned status was not success.");
}

void test_printString_fail_badBounds(void) {
  MadLOL_Status_t status_expected = LOL_BADBOUNDS;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  for (size_t i = 0; i < 12; i++) {
    MadLOL_Coord coord_expected = coord_test;
    coord_expected.x += i * 8;
    MadLOL_putChar_ExpectAndReturn(fb_test, str_test.str[i], coord_expected, color_test, LOL_BADBOUNDS);
  }

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString(fb_test, str_test, coord_test, color_test),
                            "Returned status was not bounds fault.");
}

void test_printString_fail_badStrLen(void) {
  MadLOL_Status_t status_expected = LOL_BADPARAM;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {0, strstr_test};

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString(fb_test, str_test, coord_test, color_test),
                            "Returned status did not flag zero-length string.");
}

void test_printString_fail_badChar(void) {
  MadLOL_Status_t status_expected = LOL_BADCHAR;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "\x96 llo, World!";
  MadLOL_String str_test = {12, strstr_test};

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString(fb_test, str_test, coord_test, color_test),
                            "Returned status did not indicate invalid character.");
}

void test_printString_fail_innerBadParam(void) {
  MadLOL_Status_t status_expected = LOL_BADPARAM | LOL_INNERFAIL;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  MadLOL_putChar_ExpectAndReturn(fb_test, str_test.str[0], coord_test, color_test, LOL_BADPARAM);

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString(fb_test, str_test, coord_test, color_test),
                            "Returned status did not indicate internal error.");
}

void test_printString_fail_innerNullPointer(void) {
  MadLOL_Status_t status_expected = LOL_NULLPTR | LOL_INNERFAIL;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  MadLOL_putChar_ExpectAndReturn(fb_test, str_test.str[0], coord_test, color_test, LOL_NULLPTR);

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString(fb_test, str_test, coord_test, color_test),
                            "Returned status did not indicate internal error.");
}

void test_printString_fail_innerBadChar(void) {
  MadLOL_Status_t status_expected = LOL_BADCHAR | LOL_INNERFAIL;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  MadLOL_putChar_ExpectAndReturn(fb_test, str_test.str[0], coord_test, color_test, LOL_BADCHAR);

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString(fb_test, str_test, coord_test, color_test),
                            "Returned status did not indicate internal error.");
}

void test_printString_fail_nullPointer_fb(void) {
  MadLOL_Status_t status_expected = LOL_NULLPTR;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = NULL};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString(fb_test, str_test, coord_test, color_test),
                            "Returned status did not flag null pointer.");
}

void test_printString_fail_nullPointer_str(void) {
  MadLOL_Status_t status_expected = LOL_NULLPTR;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  MadLOL_String str_test = {12, NULL};

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString(fb_test, str_test, coord_test, color_test),
                            "Returned status did not flag null pointer.");
}

void test_printString_antialias_success_allIn(void) {
  MadLOL_Status_t status_expected = LOL_SUCCESS;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  for (size_t i = 0; i < 12; i++) {
    MadLOL_Coord coord_expected = coord_test;
    coord_expected.x += i * 9;
    MadLOL_putTransChar_ExpectAndReturn(fb_test, str_test.str[i], coord_expected, color_test, LOL_SUCCESS);
  }

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString_antialias(fb_test, str_test, coord_test, color_test),
                            "Returned status was not success.");
}

void test_printString_antialias_success_partiallyIn(void) {
  MadLOL_Status_t status_expected = LOL_SUCCESS;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  for (size_t i = 0; i < 11; i++) {
    MadLOL_Coord coord_expected = coord_test;
    coord_expected.x += i * 9;
    MadLOL_putTransChar_ExpectAndReturn(fb_test, str_test.str[i], coord_expected, color_test, LOL_BADBOUNDS);
  }

  MadLOL_Coord coord_expected = coord_test;
  coord_expected.x += 11 * 9;
  MadLOL_putTransChar_ExpectAndReturn(fb_test, str_test.str[11], coord_expected, color_test, LOL_SUCCESS);

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString_antialias(fb_test, str_test, coord_test, color_test),
                            "Returned status was not success.");
}

void test_printString_antialias_fail_badBounds(void) {
  MadLOL_Status_t status_expected = LOL_BADBOUNDS;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  for (size_t i = 0; i < 12; i++) {
    MadLOL_Coord coord_expected = coord_test;
    coord_expected.x += i * 9;
    MadLOL_putTransChar_ExpectAndReturn(fb_test, str_test.str[i], coord_expected, color_test, LOL_BADBOUNDS);
  }

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString_antialias(fb_test, str_test, coord_test, color_test),
                            "Returned status was not bounds fault.");
}

void test_printString_antialias_fail_badStrLen(void) {
  MadLOL_Status_t status_expected = LOL_BADPARAM;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {0, strstr_test};

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString_antialias(fb_test, str_test, coord_test, color_test),
                            "Returned status did not flag zero-length string.");
}

void test_printString_antialias_fail_badChar(void) {
  MadLOL_Status_t status_expected = LOL_BADCHAR;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "\x96 llo, World!";
  MadLOL_String str_test = {12, strstr_test};

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString_antialias(fb_test, str_test, coord_test, color_test),
                            "Returned status did not indicate invalid character.");
}

void test_printString_antialias_fail_innerBadParam(void) {
  MadLOL_Status_t status_expected = LOL_BADPARAM | LOL_INNERFAIL;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  MadLOL_putTransChar_ExpectAndReturn(fb_test, str_test.str[0], coord_test, color_test, LOL_BADPARAM);

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString_antialias(fb_test, str_test, coord_test, color_test),
                            "Returned status did not indicate internal error.");
}

void test_printString_antialias_fail_innerNullPointer(void) {
  MadLOL_Status_t status_expected = LOL_NULLPTR | LOL_INNERFAIL;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  MadLOL_putTransChar_ExpectAndReturn(fb_test, str_test.str[0], coord_test, color_test, LOL_NULLPTR);

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString_antialias(fb_test, str_test, coord_test, color_test),
                            "Returned status did not indicate internal error.");
}

void test_printString_antialias_fail_innerBadChar(void) {
  MadLOL_Status_t status_expected = LOL_BADCHAR | LOL_INNERFAIL;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  MadLOL_putTransChar_ExpectAndReturn(fb_test, str_test.str[0], coord_test, color_test, LOL_BADCHAR);

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString_antialias(fb_test, str_test, coord_test, color_test),
                            "Returned status did not indicate internal error.");
}

void test_printString_antialias_fail_nullPointer_fb(void) {
  MadLOL_Status_t status_expected = LOL_NULLPTR;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = NULL};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  char strstr_test[16] = "Hello, World!";
  MadLOL_String str_test = {12, strstr_test};

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString_antialias(fb_test, str_test, coord_test, color_test),
                            "Returned status did not flag null pointer.");
}

void test_printString_antialias_fail_nullPointer_str(void) {
  MadLOL_Status_t status_expected = LOL_NULLPTR;

  const MadLOL_Coord coord_test = {0, 0};
  const MadLOL_Size frameSize_test = {.width = TEST_WIDTH_LARGE, .height = TEST_HEIGHT_LARGE};
  MadLOL_Pixel frame_test[TEST_WIDTH_LARGE * TEST_HEIGHT_LARGE] = {0};
  MadLOL_FrameBuffer fb_test = {.size = frameSize_test, .frame = (MadLOL_Pixel*)frame_test};
  const MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  MadLOL_String str_test = {12, NULL};

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_printString_antialias(fb_test, str_test, coord_test, color_test),
                            "Returned status did not flag null pointer.");
}

int main(void) {
  UNITY_BEGIN();

  RUN_TEST(test_printString_success_allIn);
  RUN_TEST(test_printString_success_partiallyIn);
  RUN_TEST(test_printString_fail_badBounds);
  RUN_TEST(test_printString_fail_badStrLen);
  RUN_TEST(test_printString_fail_badChar);
  RUN_TEST(test_printString_fail_innerBadChar);
  RUN_TEST(test_printString_fail_innerBadParam);
  RUN_TEST(test_printString_fail_innerNullPointer);
  RUN_TEST(test_printString_fail_nullPointer_fb);
  RUN_TEST(test_printString_fail_nullPointer_str);

  RUN_TEST(test_printString_antialias_success_allIn);
  RUN_TEST(test_printString_antialias_success_partiallyIn);
  RUN_TEST(test_printString_antialias_fail_badBounds);
  RUN_TEST(test_printString_antialias_fail_badStrLen);
  RUN_TEST(test_printString_antialias_fail_badChar);
  RUN_TEST(test_printString_antialias_fail_innerBadChar);
  RUN_TEST(test_printString_antialias_fail_innerBadParam);
  RUN_TEST(test_printString_antialias_fail_innerNullPointer);
  RUN_TEST(test_printString_antialias_fail_nullPointer_fb);
  RUN_TEST(test_printString_antialias_fail_nullPointer_str);

  return UNITY_END();
}

#define DEF_SIZE ((MadLOL_Size){.width = 8, .height = 8})

MadLOL_FontMap MadLOL_defaultFont = {.char_bitmaps = {
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x08,
                                                                  0x08,
                                                                  0x08,
                                                                  0x08,
                                                                  0x00,
                                                                  0x08,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x14,
                                                                  0x14,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x24,
                                                                  0x24,
                                                                  0xFF,
                                                                  0x24,
                                                                  0x24,
                                                                  0xFF,
                                                                  0x24,
                                                                  0x24,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x10,
                                                                  0x7C,
                                                                  0x50,
                                                                  0x7C,
                                                                  0x14,
                                                                  0x7C,
                                                                  0x10,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x62,
                                                                  0x64,
                                                                  0x08,
                                                                  0x10,
                                                                  0x26,
                                                                  0x46,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x38,
                                                                  0x24,
                                                                  0x28,
                                                                  0x10,
                                                                  0x3A,
                                                                  0x24,
                                                                  0x3A,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x10,
                                                                  0x10,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x10,
                                                                  0x20,
                                                                  0x20,
                                                                  0x20,
                                                                  0x20,
                                                                  0x20,
                                                                  0x10,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x08,
                                                                  0x04,
                                                                  0x04,
                                                                  0x04,
                                                                  0x04,
                                                                  0x04,
                                                                  0x08,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x2A,
                                                                  0x1C,
                                                                  0x3E,
                                                                  0x1C,
                                                                  0x2A,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x08,
                                                                  0x08,
                                                                  0x3E,
                                                                  0x08,
                                                                  0x08,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x08,
                                                                  0x08,
                                                                  0x10,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x3E,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x18,
                                                                  0x18,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x04,
                                                                  0x08,
                                                                  0x08,
                                                                  0x10,
                                                                  0x10,
                                                                  0x20,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x3C,
                                                                  0x46,
                                                                  0x4A,
                                                                  0x4A,
                                                                  0x52,
                                                                  0x62,
                                                                  0x3C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x08,
                                                                  0x18,
                                                                  0x08,
                                                                  0x08,
                                                                  0x08,
                                                                  0x08,
                                                                  0x3E,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x1C,
                                                                  0x22,
                                                                  0x02,
                                                                  0x04,
                                                                  0x08,
                                                                  0x10,
                                                                  0x3E,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x1C,
                                                                  0x22,
                                                                  0x02,
                                                                  0x0C,
                                                                  0x02,
                                                                  0x22,
                                                                  0x1C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x08,
                                                                  0x48,
                                                                  0x48,
                                                                  0x48,
                                                                  0x7E,
                                                                  0x08,
                                                                  0x08,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x7E,
                                                                  0x40,
                                                                  0x7C,
                                                                  0x02,
                                                                  0x02,
                                                                  0x44,
                                                                  0x38,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x04,
                                                                  0x08,
                                                                  0x10,
                                                                  0x2C,
                                                                  0x22,
                                                                  0x22,
                                                                  0x1C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x3E,
                                                                  0x02,
                                                                  0x04,
                                                                  0x3E,
                                                                  0x08,
                                                                  0x10,
                                                                  0x20,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x3C,
                                                                  0x42,
                                                                  0x42,
                                                                  0x3C,
                                                                  0x42,
                                                                  0x42,
                                                                  0x3C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x38,
                                                                  0x44,
                                                                  0x44,
                                                                  0x34,
                                                                  0x08,
                                                                  0x10,
                                                                  0x20,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x18,
                                                                  0x18,
                                                                  0x00,
                                                                  0x00,
                                                                  0x18,
                                                                  0x18,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x18,
                                                                  0x18,
                                                                  0x00,
                                                                  0x00,
                                                                  0x18,
                                                                  0x08,
                                                                  0x08,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x08,
                                                                  0x10,
                                                                  0x20,
                                                                  0x10,
                                                                  0x08,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x3C,
                                                                  0x00,
                                                                  0x00,
                                                                  0x3C,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x20,
                                                                  0x10,
                                                                  0x08,
                                                                  0x10,
                                                                  0x20,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x3C,
                                                                  0x42,
                                                                  0x02,
                                                                  0x0C,
                                                                  0x10,
                                                                  0x00,
                                                                  0x10,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x1C,
                                                                  0x22,
                                                                  0x4E,
                                                                  0x4A,
                                                                  0x2E,
                                                                  0x10,
                                                                  0x0E,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x18,
                                                                  0x3C,
                                                                  0x66,
                                                                  0x66,
                                                                  0x7E,
                                                                  0x66,
                                                                  0x66,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x7C,
                                                                  0x62,
                                                                  0x62,
                                                                  0x7C,
                                                                  0x62,
                                                                  0x62,
                                                                  0x7C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x1C,
                                                                  0x36,
                                                                  0x60,
                                                                  0x60,
                                                                  0x60,
                                                                  0x36,
                                                                  0x1C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x7C,
                                                                  0x66,
                                                                  0x62,
                                                                  0x62,
                                                                  0x62,
                                                                  0x66,
                                                                  0x7C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x7E,
                                                                  0x60,
                                                                  0x60,
                                                                  0x78,
                                                                  0x60,
                                                                  0x60,
                                                                  0x7E,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x7E,
                                                                  0x60,
                                                                  0x60,
                                                                  0x78,
                                                                  0x60,
                                                                  0x60,
                                                                  0x60,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x1C,
                                                                  0x36,
                                                                  0x60,
                                                                  0x6E,
                                                                  0x62,
                                                                  0x36,
                                                                  0x1C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x46,
                                                                  0x46,
                                                                  0x46,
                                                                  0x7E,
                                                                  0x46,
                                                                  0x46,
                                                                  0x46,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x7E,
                                                                  0x18,
                                                                  0x18,
                                                                  0x18,
                                                                  0x18,
                                                                  0x18,
                                                                  0x7E,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x06,
                                                                  0x06,
                                                                  0x06,
                                                                  0x06,
                                                                  0x66,
                                                                  0x7E,
                                                                  0x3C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x62,
                                                                  0x64,
                                                                  0x68,
                                                                  0x70,
                                                                  0x68,
                                                                  0x64,
                                                                  0x62,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x60,
                                                                  0x60,
                                                                  0x60,
                                                                  0x60,
                                                                  0x60,
                                                                  0x60,
                                                                  0x7E,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x42,
                                                                  0x66,
                                                                  0x5A,
                                                                  0x42,
                                                                  0x42,
                                                                  0x42,
                                                                  0x42,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x42,
                                                                  0x62,
                                                                  0x72,
                                                                  0x5A,
                                                                  0x4E,
                                                                  0x46,
                                                                  0x42,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x3C,
                                                                  0x66,
                                                                  0x42,
                                                                  0x42,
                                                                  0x42,
                                                                  0x66,
                                                                  0x3C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x7C,
                                                                  0x66,
                                                                  0x66,
                                                                  0x7C,
                                                                  0x60,
                                                                  0x60,
                                                                  0x60,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x38,
                                                                  0x6C,
                                                                  0x44,
                                                                  0x44,
                                                                  0x44,
                                                                  0x6C,
                                                                  0x3A,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x7C,
                                                                  0x66,
                                                                  0x66,
                                                                  0x7C,
                                                                  0x78,
                                                                  0x6C,
                                                                  0x66,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x3C,
                                                                  0x62,
                                                                  0x40,
                                                                  0x3C,
                                                                  0x02,
                                                                  0x46,
                                                                  0x3C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x7E,
                                                                  0x7E,
                                                                  0x18,
                                                                  0x18,
                                                                  0x18,
                                                                  0x18,
                                                                  0x18,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x66,
                                                                  0x66,
                                                                  0x66,
                                                                  0x66,
                                                                  0x66,
                                                                  0x66,
                                                                  0x3C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x42,
                                                                  0x44,
                                                                  0x44,
                                                                  0x48,
                                                                  0x48,
                                                                  0x50,
                                                                  0x20,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x42,
                                                                  0x42,
                                                                  0x42,
                                                                  0x5A,
                                                                  0x5A,
                                                                  0x5A,
                                                                  0x3C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x42,
                                                                  0x24,
                                                                  0x24,
                                                                  0x18,
                                                                  0x24,
                                                                  0x24,
                                                                  0x42,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x42,
                                                                  0x42,
                                                                  0x24,
                                                                  0x18,
                                                                  0x18,
                                                                  0x18,
                                                                  0x18,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x7E,
                                                                  0x7E,
                                                                  0x04,
                                                                  0x08,
                                                                  0x10,
                                                                  0x20,
                                                                  0x7E,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x38,
                                                                  0x20,
                                                                  0x20,
                                                                  0x20,
                                                                  0x20,
                                                                  0x38,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x20,
                                                                  0x10,
                                                                  0x10,
                                                                  0x08,
                                                                  0x08,
                                                                  0x04,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x1C,
                                                                  0x04,
                                                                  0x04,
                                                                  0x04,
                                                                  0x04,
                                                                  0x1C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x10,
                                                                  0x28,
                                                                  0x44,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0xFF,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x10,
                                                                  0x10,
                                                                  0x08,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x3C,
                                                                  0x02,
                                                                  0x3E,
                                                                  0x66,
                                                                  0x3A,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x40,
                                                                  0x40,
                                                                  0x7C,
                                                                  0x46,
                                                                  0x46,
                                                                  0x7C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x1C,
                                                                  0x22,
                                                                  0x40,
                                                                  0x40,
                                                                  0x22,
                                                                  0x1C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x02,
                                                                  0x02,
                                                                  0x3E,
                                                                  0x62,
                                                                  0x62,
                                                                  0x3C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x3C,
                                                                  0x42,
                                                                  0x7E,
                                                                  0x40,
                                                                  0x42,
                                                                  0x3C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x0C,
                                                                  0x12,
                                                                  0x10,
                                                                  0x7C,
                                                                  0x10,
                                                                  0x10,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x1A,
                                                                  0x26,
                                                                  0x26,
                                                                  0x1A,
                                                                  0x42,
                                                                  0x3C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x40,
                                                                  0x40,
                                                                  0x58,
                                                                  0x64,
                                                                  0x44,
                                                                  0x44,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x18,
                                                                  0x00,
                                                                  0x18,
                                                                  0x18,
                                                                  0x18,
                                                                  0x18,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x02,
                                                                  0x00,
                                                                  0x02,
                                                                  0x02,
                                                                  0x22,
                                                                  0x1C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x20,
                                                                  0x24,
                                                                  0x28,
                                                                  0x38,
                                                                  0x2C,
                                                                  0x22,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x20,
                                                                  0x20,
                                                                  0x20,
                                                                  0x20,
                                                                  0x20,
                                                                  0x18,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x28,
                                                                  0x54,
                                                                  0x54,
                                                                  0x54,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x58,
                                                                  0x64,
                                                                  0x44,
                                                                  0x44,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x18,
                                                                  0x24,
                                                                  0x24,
                                                                  0x18,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x38,
                                                                  0x24,
                                                                  0x38,
                                                                  0x20,
                                                                  0x20,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x38,
                                                                  0x48,
                                                                  0x38,
                                                                  0x08,
                                                                  0x08,
                                                                  0x06,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x58,
                                                                  0x64,
                                                                  0x40,
                                                                  0x40,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x1C,
                                                                  0x20,
                                                                  0x18,
                                                                  0x04,
                                                                  0x38,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x08,
                                                                  0x08,
                                                                  0x1C,
                                                                  0x08,
                                                                  0x08,
                                                                  0x08,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x24,
                                                                  0x24,
                                                                  0x24,
                                                                  0x1A,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x44,
                                                                  0x44,
                                                                  0x28,
                                                                  0x10,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x22,
                                                                  0x22,
                                                                  0x2A,
                                                                  0x14,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x22,
                                                                  0x14,
                                                                  0x08,
                                                                  0x14,
                                                                  0x22,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x24,
                                                                  0x24,
                                                                  0x1C,
                                                                  0x04,
                                                                  0x24,
                                                                  0x18,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x3C,
                                                                  0x08,
                                                                  0x10,
                                                                  0x3C,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x08,
                                                                  0x10,
                                                                  0x10,
                                                                  0x20,
                                                                  0x10,
                                                                  0x10,
                                                                  0x08,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x08,
                                                                  0x08,
                                                                  0x08,
                                                                  0x08,
                                                                  0x08,
                                                                  0x08,
                                                                  0x08,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x10,
                                                                  0x08,
                                                                  0x08,
                                                                  0x04,
                                                                  0x08,
                                                                  0x08,
                                                                  0x10,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x20,
                                                                  0x52,
                                                                  0x0C,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                         (MadLOL_Pattern){.size = DEF_SIZE,
                                                          .bitmap =
                                                              (uint8_t[8]){
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                                  0x00,
                                                              }},
                                     }};
MadLOL_FontMap* fontMap_active = &MadLOL_defaultFont;

MadLOL_TransFontMap MadLOL_defaultTransFont = {
    .char_bitmaps = {
        [32] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                         }},
        [33] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 28,  0, 0, 0, 0, 0, 0, 0, 9, 238, 47, 0, 0, 0,
                        0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 41,  0, 0, 0, 0, 0, 0, 0, 0, 149, 0,  0, 0, 0,
                        0, 0, 0, 0, 177, 0, 0, 0, 0, 0, 0, 0, 0, 203, 1, 0, 0, 0, 0, 0, 0, 0, 220, 11, 0, 0, 0,
                        0, 0, 0, 0, 68,  0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0,  0, 0, 0,
                    }},
        [34] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,  0,   0,  0,   0,  0, 0, 0, 0, 0,  0,   0,  0,   0,  0, 0,
                                             0, 0, 0,  0,   0,  0,   0,  0, 0, 0, 0, 0,  0,   0,  0,   0,  0, 0,
                                             0, 0, 0,  0,   0,  0,   0,  0, 0, 0, 0, 0,  10,  0,  10,  0,  0, 0,
                                             0, 0, 0,  196, 0,  179, 20, 0, 0, 0, 0, 6,  253, 12, 220, 56, 0, 0,
                                             0, 0, 38, 255, 50, 250, 90, 0, 0, 0, 0, 15, 64,  21, 64,  27, 0, 0,
                                             0, 0, 0,  0,   0,  0,   0,  0, 0, 0, 0, 0,  0,   0,  0,   0,  0, 0,
                                         }},
        [35] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,  0,   0,   0,   0,   0, 0, 0, 0, 0, 78,  21, 57,  0, 0, 0,
                                             0, 0, 0,  124, 19,  105, 0,   0, 0, 0, 0, 0, 124, 2,  120, 0, 0, 0,
                                             0, 0, 94, 189, 128, 190, 89,  0, 0, 0, 0, 0, 114, 10, 128, 0, 0, 0,
                                             0, 0, 63, 176, 141, 191, 117, 1, 0, 0, 0, 0, 78,  45, 123, 0, 0, 0,
                                             0, 0, 0,  61,  63,  122, 0,   0, 0, 0, 0, 0, 26,  49, 74,  0, 0, 0,
                                             0, 0, 0,  0,   0,   0,   0,   0, 0, 0, 0, 0, 0,   0,  0,   0, 0, 0,
                                         }},
        [36] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,  0,   2,   0,   0,   0, 0, 0, 0, 0,   0,   118, 0,   0,   0, 0,
                                             0, 0, 9,  29,  168, 29,  0,   0, 0, 0, 0, 150, 110, 45,  96,  114, 0, 0,
                                             0, 0, 27, 0,   0,   0,   135, 0, 0, 0, 0, 0,   17,  87,  133, 75,  0, 0,
                                             0, 0, 33, 139, 37,  0,   0,   0, 0, 0, 0, 60,  74,  0,   6,   66,  0, 0,
                                             0, 0, 0,  112, 141, 133, 85,  0, 0, 0, 0, 0,   0,   89,  0,   0,   0, 0,
                                             0, 0, 0,  0,   0,   0,   0,   0, 0, 0, 0, 0,   0,   0,   0,   0,   0, 0,
                                         }},
        [37] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,  0,   0,   0,   0,   0, 0, 0, 0, 0,   0,   0,   12, 0,   0, 0,
                                             0, 0, 0,  0,   128, 104, 91,  0, 0, 0, 0, 0,   9,   105, 0,  116, 0, 0,
                                             0, 0, 64, 8,   88,  115, 51,  0, 0, 0, 0, 40,  113, 122, 86, 12,  0, 0,
                                             0, 0, 14, 108, 88,  35,  108, 8, 0, 0, 0, 108, 13,  76,  43, 0,   0, 0,
                                             0, 0, 84, 78,  129, 19,  0,   0, 0, 0, 0, 0,   44,  22,  0,  0,   0, 0,
                                             0, 0, 0,  0,   0,   0,   0,   0, 0, 0, 0, 0,   0,   0,   0,  0,   0, 0,
                                         }},
        [38] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,   0,   0,   0,   0,  0, 0, 0, 0, 0,   20,  17, 0,   0, 0, 0,
                                             0, 0, 59,  133, 126, 163, 70, 0, 0, 0, 0, 123, 0,   62, 176, 0, 0, 0,
                                             0, 0, 107, 54,  136, 71,  91, 0, 0, 0, 0, 0,   152, 28, 0,   0, 0, 0,
                                             0, 0, 0,   130, 0,   0,   0,  0, 0, 0, 0, 0,   135, 95, 89,  0, 0, 0,
                                             0, 0, 0,   0,   37,  9,   0,  0, 0, 0, 0, 0,   0,   0,  0,   0, 0, 0,
                                             0, 0, 0,   0,   0,   0,   0,  0, 0, 0, 0, 0,   0,   0,  0,   0, 0, 0,
                                         }},
        [39] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 0,  0,   0,  0, 0, 0, 0, 0, 0, 0, 0,   0,  0, 0, 0, 0, 0, 0, 0,  0,   0,  0, 0, 0,
                        0, 0, 0, 0,  0,   0,  0, 0, 0, 0, 0, 0, 0, 0,   0,  0, 0, 0, 0, 0, 0, 0,  10,  0,  0, 0, 0,
                        0, 0, 0, 0,  192, 3,  0, 0, 0, 0, 0, 0, 0, 240, 33, 0, 0, 0, 0, 0, 0, 18, 255, 69, 0, 0, 0,
                        0, 0, 0, 10, 64,  22, 0, 0, 0, 0, 0, 0, 0, 0,   0,  0, 0, 0, 0, 0, 0, 0,  0,   0,  0, 0, 0,
                    }},
        [40] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 0, 0,  9,   49, 0, 0, 0, 0, 0, 0, 0,   127, 48, 0, 0, 0, 0, 0, 0, 6,  171, 0,  0, 0,
                        0, 0, 0, 0, 55, 121, 0,  0, 0, 0, 0, 0, 0, 100, 83,  0,  0, 0, 0, 0, 0, 0, 91, 86,  0,  0, 0,
                        0, 0, 0, 0, 44, 122, 0,  0, 0, 0, 0, 0, 0, 0,   157, 0,  0, 0, 0, 0, 0, 0, 0,  89,  70, 0, 0,
                        0, 0, 0, 0, 0,  0,   21, 0, 0, 0, 0, 0, 0, 0,   0,   0,  0, 0, 0, 0, 0, 0, 0,  0,   0,  0, 0,
                    }},
        [41] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 21, 34, 0,   0, 0, 0, 0, 0, 0, 6, 157, 0,   0, 0, 0, 0, 0, 0, 0,  114, 47,  0, 0, 0, 0,
                        0, 0, 0,  41, 122, 0, 0, 0, 0, 0, 0, 0, 11,  170, 0, 0, 0, 0, 0, 0, 0,  25,  157, 0, 0, 0, 0,
                        0, 0, 0,  66, 111, 0, 0, 0, 0, 0, 0, 0, 150, 28,  0, 0, 0, 0, 0, 0, 19, 151, 0,   0, 0, 0, 0,
                        0, 0, 10, 12, 0,   0, 0, 0, 0, 0, 0, 0, 0,   0,   0, 0, 0, 0, 0, 0, 0,  0,   0,   0, 0, 0, 0,
                    }},
        [42] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0, 0,  0,   0,  0, 0, 0, 0, 0, 0,  0,   0,   0,   0,  0, 0,
                                             0, 0, 0, 0,  0,   0,  0, 0, 0, 0, 0, 0,  0,   0,   0,   0,  0, 0,
                                             0, 0, 0, 0,  0,   0,  0, 0, 0, 0, 0, 0,  126, 8,   132, 1,  0, 0,
                                             0, 0, 0, 35, 198, 75, 0, 0, 0, 0, 0, 71, 122, 165, 113, 97, 0, 0,
                                             0, 0, 0, 0,  126, 0,  0, 0, 0, 0, 0, 0,  0,   12,  0,   0,  0, 0,
                                             0, 0, 0, 0,  0,   0,  0, 0, 0, 0, 0, 0,  0,   0,   0,   0,  0, 0,
                                         }},
        [43] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0,   0,   57,  0,   0,   0,  0,
                        0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 3, 121, 127, 191, 127, 127, 21, 0,
                        0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 0,   0,   25,  0,   0,   0,  0,
                        0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,  0,
                    }},
        [44] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 57, 64,  0,   0, 0, 0, 0, 0, 0, 36, 216, 4, 0, 0, 0, 0, 0, 0, 0, 220, 103, 0, 0, 0, 0,
                        0, 0, 0,  116, 163, 1, 0, 0, 0, 0, 0, 0,  0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0, 0, 0, 0,
                        0, 0, 0,  0,   0,   0, 0, 0, 0, 0, 0, 0,  0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0, 0, 0, 0,
                        0, 0, 0,  0,   0,   0, 0, 0, 0, 0, 0, 0,  0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0, 0, 0, 0,
                    }},
        [45] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,  0,
                        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 121, 127, 127, 127, 127, 22, 0,
                        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,  0,
                        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,  0,
                    }},
        [46] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0,   0,  0, 0, 0, 0, 0, 0, 0, 0,  0,  0, 0, 27, 0, 0, 0, 0, 0, 0, 0, 43,
                                             255, 95, 0, 0, 0, 0, 0, 0, 3, 78, 14, 0, 0, 0,  0, 0, 0, 0, 0, 0, 0, 0,
                                             0,   0,  0, 0, 0, 0, 0, 0, 0, 0,  0,  0, 0, 0,  0, 0, 0, 0, 0, 0, 0, 0,
                                             0,   0,  0, 0, 0, 0, 0, 0, 0, 0,  0,  0, 0, 0,  0, 0, 0, 0, 0, 0, 0, 0,
                                             0,   0,  0, 0, 0, 0, 0, 0, 0, 0,  0,  0, 0, 0,  0, 0, 0, 0, 0, 0,
                                         }},
        [47] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0,   0,   0, 0, 0, 0, 0, 0, 0, 105, 13,  0, 0, 0, 0, 0, 0, 0, 26, 110, 0,  0, 0, 0, 0, 0,
                        0, 0, 129, 7,   0, 0, 0, 0, 0, 0, 0, 38,  98,  0, 0, 0, 0, 0, 0, 0, 0,  133, 2,  0, 0, 0, 0, 0,
                        0, 0, 51,  84,  0, 0, 0, 0, 0, 0, 0, 0,   136, 0, 0, 0, 0, 0, 0, 0, 0,  67,  68, 0, 0, 0, 0, 0,
                        0, 0, 0,   123, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0, 0, 0, 0, 0, 0, 0, 0,  0,   0,  0,
                    }},
        [48] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,   0,   0,  0,   0,   0, 0, 0, 0, 0,   0,  31, 4,  0,   0, 0,
                                             0, 0, 6,   147, 98, 148, 27,  0, 0, 0, 0, 94,  44, 0,  11, 140, 0, 0,
                                             0, 0, 124, 0,   0,  0,   143, 0, 0, 0, 0, 124, 0,  0,  0,  124, 0, 0,
                                             0, 0, 135, 1,   0,  0,   125, 0, 0, 0, 0, 113, 43, 0,  2,  134, 0, 0,
                                             0, 0, 18,  144, 38, 125, 51,  0, 0, 0, 0, 0,   23, 91, 38, 0,   0, 0,
                                             0, 0, 0,   0,   0,  0,   0,   0, 0, 0, 0, 0,   0,  0,  0,  0,   0, 0,
                                         }},
        [49] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0,  0,  0,   0, 0, 0, 0, 0, 0, 59, 124, 190, 124, 84, 0, 0,
                        0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 0,  0,  128, 0, 0, 0, 0, 0, 0, 0,  0,   128, 0,   0,  0, 0,
                        0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 65, 55, 128, 0, 0, 0, 0, 0, 0, 1,  139, 171, 0,   0,  0, 0,
                        0, 0, 0, 1, 68,  0, 0, 0, 0, 0, 0, 0,  0,  0,   0, 0, 0, 0, 0, 0, 0,  0,   0,   0,   0,  0, 0,
                    }},
        [50] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,  0,   0,  0,   0,   0, 0,
                                             0, 0, 200, 123, 123, 123, 153, 0, 0, 0, 0, 56, 113, 0,  0,   11,  0, 0,
                                             0, 0, 0,   47,  125, 1,   0,   0, 0, 0, 0, 0,  0,   39, 131, 1,   0, 0,
                                             0, 0, 0,   0,   0,   46,  96,  0, 0, 0, 0, 65, 0,   0,  2,   134, 0, 0,
                                             0, 0, 86,  115, 42,  133, 63,  0, 0, 0, 0, 0,  42,  96, 36,  0,   0, 0,
                                             0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,  0,   0,  0,   0,   0, 0,
                                         }},
        [51] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0,  0,   0,  0,   0, 0,  0,   0,  0,  0,  0,  0,   3,  35, 7,  0,   0,  0, 0,  0,  105, 116,
                        97, 153, 68, 0,   0, 0,  0,   1,  0,  0,  0,  134, 0,  0,  0,  0,   0,  0, 0,  0,  118, 0,
                        0,  0,   0,  0,   0, 70, 134, 52, 0,  0,  0,  0,   0,  0,  56, 114, 64, 0, 0,  0,  0,   0,
                        0,  0,   0,  127, 0, 0,  0,   0,  62, 91, 33, 108, 95, 0,  0,  0,   0,  0, 36, 94, 52,  0,
                        0,  0,   0,  0,   0, 0,  0,   0,  0,  0,  0,  0,   0,  0,  0,  0,   0,  0, 0,  0,
                    }},
        [52] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,   0,   0,   0,   0,  0, 0, 0, 0, 0,  0,  0,   0,   0, 0, 0,
                                             0, 0, 0,   0,   69,  187, 70, 0, 0, 0, 0, 0,  0,  0,   124, 0, 0, 0,
                                             0, 0, 154, 124, 124, 187, 70, 0, 0, 0, 0, 52, 78, 0,   124, 0, 0, 0,
                                             0, 0, 0,   122, 8,   124, 0,  0, 0, 0, 0, 0,  22, 108, 124, 0, 0, 0,
                                             0, 0, 0,   0,   101, 167, 0,  0, 0, 0, 0, 0,  0,  4,   64,  0, 0, 0,
                                             0, 0, 0,   0,   0,   0,   0,  0, 0, 0, 0, 0,  0,  0,   0,   0, 0, 0,
                                         }},
        [53] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,  0,   0,   0,   0,   0, 0, 0, 0, 0,  6,  36, 6,  0,   0, 0,
                                             0, 0, 95, 132, 93,  138, 58,  0, 0, 0, 0, 19, 0,  0,  0,  136, 0, 0,
                                             0, 0, 0,  0,   0,   0,   132, 0, 0, 0, 0, 6,  22, 0,  18, 152, 0, 0,
                                             0, 0, 55, 149, 116, 141, 22,  0, 0, 0, 0, 56, 72, 0,  0,  0,   0, 0,
                                             0, 0, 56, 118, 64,  64,  21,  0, 0, 0, 0, 14, 64, 64, 64, 22,  0, 0,
                                             0, 0, 0,  0,   0,   0,   0,   0, 0, 0, 0, 0,  0,  0,  0,  0,   0, 0,
                                         }},
        [54] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,  0,  0,   0,   0,   0,  0, 0, 0, 0,  0,   15, 23, 0,   0, 0,
                                             0, 0, 0,  88, 135, 110, 103, 0,  0, 0, 0, 14, 129, 0,  0,  146, 7, 0,
                                             0, 0, 70, 93, 0,   0,   131, 15, 0, 0, 0, 86, 120, 80, 81, 133, 0, 0,
                                             0, 0, 50, 76, 44,  71,  1,   0,  0, 0, 0, 3,  142, 1,  0,  0,   0, 0,
                                             0, 0, 0,  44, 143, 54,  38,  2,  0, 0, 0, 0,  0,   12, 73, 83,  0, 0,
                                             0, 0, 0,  0,  0,   0,   0,   0,  0, 0, 0, 0,  0,   0,  0,  0,   0, 0,
                                         }},
        [55] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,   0,  0,   0,   0,   0, 0, 0, 0, 0,  0,  0,  0,   0,   0, 0,
                                             0, 0, 0,   0,  115, 0,   0,   0, 0, 0, 0, 0,  0,  81, 46,  0,   0, 0,
                                             0, 0, 0,   0,  10,  117, 0,   0, 0, 0, 0, 0,  0,  0,  129, 0,   0, 0,
                                             0, 0, 0,   0,  0,   98,  31,  0, 0, 0, 0, 0,  0,  0,  21,  107, 0, 0,
                                             0, 0, 118, 64, 64,  64,  143, 0, 0, 0, 0, 47, 64, 64, 64,  47,  0, 0,
                                             0, 0, 0,   0,  0,   0,   0,   0, 0, 0, 0, 0,  0,  0,  0,   0,   0, 0,
                                         }},
        [56] =
            (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                  .alphamap =
                                      (uint8_t[9 * 12]){
                                          0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,   3,   35,  8,   0,   0, 0,
                                          0, 0, 27,  157, 105, 151, 59,  0, 0, 0, 0, 130, 19,  0,   0,   148, 0, 0,
                                          0, 0, 113, 30,  0,   4,   140, 0, 0, 0, 0, 7,   143, 148, 163, 23,  0, 0,
                                          0, 0, 45,  119, 23,  91,  83,  0, 0, 0, 0, 118, 22,  0,   0,   137, 0, 0,
                                          0, 0, 43,  146, 45,  119, 82,  0, 0, 0, 0, 0,   30,  95,  47,  0,   0, 0,
                                          0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,   0,   0,   0,   0,   0, 0,
                                      }},
        [57] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0,   0,   0, 0,   0,   0,   0,   0,   0,  0,   0,  1,   34, 7,  0, 0, 0,   0,  0,  0,  29,  91,
                        128, 119, 2, 0,   0,   0,   0,   0,   0,  0,   49, 104, 0,  0,  0, 0, 0,   0,  15, 0,  130, 0,
                        0,   0,   0, 1,   141, 120, 130, 126, 16, 0,   0,  0,   66, 86, 0, 1, 175, 12, 0,  0,  0,   78,
                        68,  0,   0, 137, 0,   0,   0,   0,   10, 157, 54, 107, 82, 0,  0, 0, 0,   0,  17, 91, 48,  0,
                        0,   0,   0, 0,   0,   0,   0,   0,   0,  0,   0,  0,   0,  0,  0, 0, 0,   0,  0,  0,
                    }},
        [58] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0, 0,  0,   0,  0, 0, 0, 0, 0, 0, 0,  27,  0,  0, 0, 0,
                                             0, 0, 0, 43, 255, 95, 0, 0, 0, 0, 0, 0, 3,  78,  14, 0, 0, 0,
                                             0, 0, 0, 0,  0,   0,  0, 0, 0, 0, 0, 0, 11, 128, 32, 0, 0, 0,
                                             0, 0, 0, 37, 236, 80, 0, 0, 0, 0, 0, 0, 0,  0,   0,  0, 0, 0,
                                             0, 0, 0, 0,  0,   0,  0, 0, 0, 0, 0, 0, 0,  0,   0,  0, 0, 0,
                                             0, 0, 0, 0,  0,   0,  0, 0, 0, 0, 0, 0, 0,  0,   0,  0, 0, 0,
                                         }},
        [59] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 48, 73,  0,   0,  0, 0, 0, 0, 0, 25, 223, 7, 0, 0, 0, 0, 0, 0, 0, 208, 115, 0, 0, 0, 0,
                        0, 0, 0,  107, 170, 3,  0, 0, 0, 0, 0, 0,  0,   0, 0, 0, 0, 0, 0, 0, 0, 44,  125, 3, 0, 0, 0,
                        0, 0, 0,  101, 233, 20, 0, 0, 0, 0, 0, 0,  0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0, 0, 0, 0,
                        0, 0, 0,  0,   0,   0,  0, 0, 0, 0, 0, 0,  0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0, 0, 0, 0,
                    }},
        [60] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,  0,   0,   0,  0,  0,  0, 0, 0, 0,   0,  0,  0,   0,   0,  0,
                                             0, 0, 0,  0,   0,   0,  52, 22, 0, 0, 0, 0,   0,  31, 133, 88,  1,  0,
                                             0, 0, 15, 120, 109, 7,  0,  0,  0, 0, 2, 162, 86, 0,  0,   0,   0,  0,
                                             0, 0, 0,  72,  137, 43, 0,  0,  0, 0, 0, 0,   0,  3,  97,  129, 14, 0,
                                             0, 0, 0,  0,   0,   0,  11, 9,  0, 0, 0, 0,   0,  0,  0,   0,   0,  0,
                                             0, 0, 0,  0,   0,   0,  0,  0,  0, 0, 0, 0,   0,  0,  0,   0,   0,  0,
                                         }},
        [61] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                             0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                             0, 28, 124, 124, 124, 124, 124, 53, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                             0, 28, 124, 124, 124, 124, 124, 53, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                             0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                             0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                         }},
        [62] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,  0,  0,   0,   0,  0, 0, 0, 0, 0,   0,   0,  0,  0,   0,  0,
                                             0, 1, 71, 0,  0,   0,   0,  0, 0, 0, 0, 61,  137, 52, 0,  0,   0,  0,
                                             0, 0, 0,  1,  87,  132, 31, 0, 0, 0, 0, 0,   0,   0,  49, 186, 16, 0,
                                             0, 0, 0,  23, 128, 97,  3,  0, 0, 0, 1, 113, 117, 12, 0,  0,   0,  0,
                                             0, 0, 20, 0,  0,   0,   0,  0, 0, 0, 0, 0,   0,   0,  0,  0,   0,  0,
                                             0, 0, 0,  0,  0,   0,   0,  0, 0, 0, 0, 0,   0,   0,  0,  0,   0,  0,
                                         }},
        [63] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 0, 0, 0,  0,   0, 0, 0, 0, 0,  0,  37, 4, 0,   0, 0, 0, 0, 0,  33,  248, 82,  0,  0, 0,
                        0, 0, 0, 0, 1, 0,  0,   0, 0, 0, 0, 0,  0,  86, 0, 0,   0, 0, 0, 0, 0,  0,   69,  136, 21, 0, 0,
                        0, 0, 0, 0, 0, 10, 132, 0, 0, 0, 0, 65, 12, 0,  2, 151, 0, 0, 0, 0, 42, 143, 134, 154, 46, 0, 0,
                        0, 0, 0, 0, 0, 0,  0,   0, 0, 0, 0, 0,  0,  0,  0, 0,   0, 0, 0, 0, 0,  0,   0,   0,   0,  0, 0,
                    }},
        [64] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,   88, 128, 119, 24,  0, 0,
                                             0, 0, 69,  87,  0,   6,   17,  0, 0, 0, 0, 127, 0,  0,   44,  39,  0, 0,
                                             0, 0, 123, 0,   132, 80,  135, 0, 0, 0, 0, 124, 7,  137, 0,   127, 0, 0,
                                             0, 0, 124, 0,   98,  140, 129, 0, 0, 0, 0, 122, 7,  0,   7,   124, 0, 0,
                                             0, 0, 34,  128, 20,  122, 59,  0, 0, 0, 0, 0,   35, 109, 56,  0,   0, 0,
                                             0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,   0,  0,   0,   0,   0, 0,
                                         }},
        [65] =
            (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                  .alphamap =
                                      (uint8_t[9 * 12]){
                                          0, 0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0,   0,   0,  0,   0,   0, 0,
                                          0, 102, 175, 50,  0,   32,  162, 143, 0, 0, 0, 123, 0,   0,  0,   126, 5, 0,
                                          0, 0,   106, 140, 128, 134, 132, 0,   0, 0, 0, 22,  103, 0,  86,  47,  0, 0,
                                          0, 0,   0,   125, 0,   134, 0,   0,   0, 0, 0, 0,   84,  68, 106, 0,   0, 0,
                                          0, 0,   80,  130, 172, 18,  0,   0,   0, 0, 0, 0,   0,   0,  0,   0,   0, 0,
                                          0, 0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0,   0,   0,  0,   0,   0, 0,
                                      }},
        [66] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   0,   0,   0,   0,   0,   0,
                        0, 40, 189, 123, 123, 131, 144, 10, 0, 0, 0, 127, 0,   0,   0,   42,  102, 0,
                        0, 0,  127, 0,   0,   0,   76,  60, 0, 0, 0, 129, 123, 127, 198, 87,  0,   0,
                        0, 0,  127, 0,   0,   5,   150, 0,  0, 0, 0, 127, 0,   0,   2,   153, 0,   0,
                        0, 39, 158, 124, 123, 118, 39,  0,  0, 0, 0, 0,   0,   0,   0,   0,   0,   0,
                        0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   0,   0,   0,   0,   0,   0,
                    }},
        [67] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,  0,   0,   0,   0,   0,  0, 0, 0,  0,   0,  28, 18, 0,   0,  0,
                                             0, 0,  34, 139, 95,  111, 139, 9,  0, 0, 2,  143, 2,  0,  0,  25,  37, 0,
                                             0, 42, 87, 0,   0,   0,   0,   0,  0, 0, 63, 64,  0,  0,  0,  0,   0,  0,
                                             0, 37, 96, 0,   0,   0,   7,   4,  0, 0, 0,  144, 16, 0,  0,  125, 59, 0,
                                             0, 0,  18, 128, 124, 143, 100, 35, 0, 0, 0,  0,   0,  0,  0,  0,   0,  0,
                                             0, 0,  0,  0,   0,   0,   0,   0,  0, 0, 0,  0,   0,  0,  0,  0,   0,  0,
                                         }},
        [68] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   0, 0, 0,  0,   0,  0,
                                             0, 39, 187, 124, 123, 137, 33,  0,  0, 0, 0, 124, 0, 0, 4,  142, 1,  0,
                                             0, 0,  124, 0,   0,   0,   85,  36, 0, 0, 0, 124, 0, 0, 0,  64,  58, 0,
                                             0, 0,  124, 0,   0,   0,   106, 25, 0, 0, 0, 124, 0, 0, 29, 139, 0,  0,
                                             0, 39, 156, 124, 127, 118, 6,   0,  0, 0, 0, 0,   0, 0, 0,  0,   0,  0,
                                             0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   0, 0, 0,  0,   0,  0,
                                         }},
        [69] =
            (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                  .alphamap =
                                      (uint8_t[9 * 12]){
                                          0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   0,   0,   0,  0,   0,  0,
                                          0, 39, 190, 124, 124, 124, 157, 60, 0, 0, 0, 128, 0,   0,   0,  63,  59, 0,
                                          0, 0,  128, 0,   32,  23,  6,   5,  0, 0, 0, 129, 124, 161, 56, 0,   0,  0,
                                          0, 0,  128, 0,   34,  24,  10,  0,  0, 0, 0, 128, 0,   0,   0,  122, 0,  0,
                                          0, 39, 158, 124, 124, 124, 155, 0,  0, 0, 0, 0,   0,   0,   0,  0,   0,  0,
                                          0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   0,   0,   0,  0,   0,  0,
                                      }},
        [70] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   0,   0,   0,  0,  0,  0,
                                             0, 39, 190, 124, 99,  0,   0,   0,  0, 0, 0, 128, 0,   0,   0,  0,  0,  0,
                                             0, 0,  128, 0,   33,  22,  0,   0,  0, 0, 0, 129, 124, 161, 56, 0,  0,  0,
                                             0, 0,  128, 0,   34,  24,  6,   4,  0, 0, 0, 128, 0,   0,   0,  63, 59, 0,
                                             0, 39, 158, 124, 124, 124, 141, 45, 0, 0, 0, 0,   0,   0,   0,  0,  0,  0,
                                             0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   0,   0,   0,  0,  0,  0,
                                         }},
        [71] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,   0,   0,   0,   0,   0,   0, 0, 0,  0,   0,  27, 30, 1,  0,  0,
                                             0, 0,  54,  139, 96,  104, 147, 36,  0, 0, 5,  138, 0,  0,  0,  63, 59, 0,
                                             0, 45, 81,  0,   11,  122, 156, 102, 0, 0, 63, 64,  0,  0,  0,  0,  0,  0,
                                             0, 32, 103, 0,   0,   0,   0,   0,   0, 0, 0,  144, 21, 0,  0,  98, 49, 0,
                                             0, 0,  13,  127, 130, 139, 122, 35,  0, 0, 0,  0,   0,  0,  0,  0,  0,  0,
                                             0, 0,  0,   0,   0,   0,   0,   0,   0, 0, 0,  0,   0,  0,  0,  0,  0,  0,
                                         }},
        [72] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,   0,   0, 0,  0,   0,  0, 0, 0, 0,   0,   0,   0,   0,   0, 0,
                                             0, 24, 187, 100, 0, 70, 187, 55, 0, 0, 0, 123, 0,   0,   0,   123, 0, 0,
                                             0, 0,  123, 0,   0, 0,  123, 0,  0, 0, 0, 123, 123, 123, 123, 154, 0, 0,
                                             0, 0,  123, 0,   0, 0,  123, 0,  0, 0, 0, 123, 0,   0,   0,   123, 0, 0,
                                             0, 2,  147, 100, 0, 70, 156, 24, 0, 0, 0, 0,   0,   0,   0,   0,   0, 0,
                                             0, 0,  0,   0,   0, 0,  0,   0,  0, 0, 0, 0,   0,   0,   0,   0,   0, 0,
                                         }},
        [73] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 59, 124, 190, 124, 84, 0, 0,
                        0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 0,  0,   128, 0,   0,  0, 0,
                        0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 59, 124, 158, 124, 84, 0, 0,
                        0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0,  0,   0,   0,   0,  0, 0,
                    }},
        [74] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,   0,   0,   0,   0,   0,   0, 0, 0, 0,   10, 33, 1,  0,   0, 0,
                                             0, 0, 108, 124, 105, 153, 10,  0,   0, 0, 0, 126, 0,  0,  46, 105, 0, 0,
                                             0, 0, 103, 0,   0,   0,   123, 0,   0, 0, 0, 0,   0,  0,  0,  123, 0, 0,
                                             0, 0, 0,   0,   0,   0,   123, 0,   0, 0, 0, 0,   0,  0,  0,  123, 0, 0,
                                             0, 0, 0,   7,   121, 123, 156, 103, 0, 0, 0, 0,   0,  0,  0,  0,   0, 0,
                                             0, 0, 0,   0,   0,   0,   0,   0,   0, 0, 0, 0,   0,  0,  0,  0,   0, 0,
                                         }},
        [75] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   0,   0,   0,   0,   0, 0,
                                             0, 39, 190, 121, 7,   0,   148, 87, 0, 0, 0, 128, 0,   0,   34,  109, 0, 0,
                                             0, 0,  129, 15,  10,  154, 10,  0,  0, 0, 0, 129, 137, 157, 29,  0,   0, 0,
                                             0, 0,  128, 4,   129, 41,  0,   0,  0, 0, 0, 128, 0,   0,   114, 60,  0, 0,
                                             0, 39, 158, 121, 7,   45,  170, 47, 0, 0, 0, 0,   0,   0,   0,   0,   0, 0,
                                             0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   0,   0,   0,   0,   0, 0,
                                         }},
        [76] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,   0,   0,   0,   0,   0,   0, 0, 0, 0, 0,   0, 0, 0, 0,   0,
                                             0, 11, 122, 187, 123, 123, 123, 123, 0, 0, 0, 0, 124, 0, 0, 0, 124, 0,
                                             0, 0,  0,   124, 0,   0,   0,   70,  0, 0, 0, 0, 124, 0, 0, 0, 0,   0,
                                             0, 0,  0,   124, 0,   0,   0,   0,   0, 0, 0, 0, 124, 0, 0, 0, 0,   0,
                                             0, 11, 122, 156, 121, 7,   0,   0,   0, 0, 0, 0, 0,   0, 0, 0, 0,   0,
                                             0, 0,  0,   0,   0,   0,   0,   0,   0, 0, 0, 0, 0,   0, 0, 0, 0,   0,
                                         }},
        [77] =
            (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                  .alphamap =
                                      (uint8_t[9 * 12]){
                                          0, 0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,   0,  0,  0,   0,   0,   0,
                                          0, 106, 171, 51,  0,   19,  138, 167, 0, 0, 36, 92,  0,  0,  0,   28,  100, 0,
                                          0, 36,  92,  1,   188, 33,  28,  100, 0, 0, 36, 92,  77, 65, 123, 28,  100, 0,
                                          0, 36,  92,  134, 0,   117, 43,  100, 0, 0, 36, 144, 80, 0,  23,  138, 100, 0,
                                          0, 84,  163, 2,   0,   0,   120, 132, 0, 0, 0,  0,   0,  0,  0,   0,   0,   0,
                                          0, 0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,   0,  0,  0,   0,   0,   0,
                                      }},
        [78] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,   0,  0,  0,   0,   0,  0, 0, 0, 0,   0,   0,   0,   0,   0, 0,
                                             0, 42, 190, 97, 0,  10,  217, 3,  0, 0, 0, 128, 0,   0,   118, 147, 4, 0,
                                             0, 0,  128, 0,  38, 101, 124, 4,  0, 0, 0, 128, 0,   137, 3,   124, 4, 0,
                                             0, 0,  128, 84, 57, 0,   124, 4,  0, 0, 0, 140, 128, 0,   0,   124, 4, 0,
                                             0, 70, 171, 20, 0,  66,  156, 73, 0, 0, 0, 0,   0,   0,   0,   0,   0, 0,
                                             0, 0,  0,   0,  0,  0,   0,   0,  0, 0, 0, 0,   0,   0,   0,   0,   0, 0,
                                         }},
        [79] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,  0,   0,   0,   0,  0,   0, 0, 0,  0,   1,  33, 5, 0,   0,   0,
                                             0, 0,  51, 142, 91,  132, 83, 0,   0, 0, 7,  142, 0,  0,  0, 114, 34,  0,
                                             0, 66, 63, 0,   0,   0,   12, 117, 0, 0, 89, 38,  0,  0,  0, 0,   127, 0,
                                             0, 50, 85, 0,   0,   0,   34, 100, 0, 0, 0,  146, 18, 0,  4, 146, 10,  0,
                                             0, 0,  14, 127, 124, 133, 33, 0,   0, 0, 0,  0,   0,  0,  0, 0,   0,   0,
                                             0, 0,  0,  0,   0,   0,   0,  0,   0, 0, 0,  0,   0,  0,  0, 0,   0,   0,
                                         }},
        [80] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0,  0, 0,  0,   0,  0,  0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0,   0,  0,  39, 190, 124,
                        99, 0, 0,  0,   0,  0,  0,   128, 0,   0,   0,   0,   0,   0, 0, 0, 128, 59, 56, 18, 0,   0,
                        0,  0, 0,  129, 68, 74, 135, 91,  0,   0,   0,   0,   128, 0, 0, 0, 130, 0,  0,  0,  0,   128,
                        0,  0, 13, 158, 0,  0,  0,   39,  158, 124, 125, 140, 27,  0, 0, 0, 0,   0,  0,  0,  0,   0,
                        0,  0, 0,  0,   0,  0,  0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0,   0,  0,  0,
                    }},
        [81] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0,  0,   15, 67,  28, 50, 76, 8,   0,   0,   0,   3,   139, 183, 83, 49, 49, 0,   0, 0, 52, 144,
                        91, 132, 85, 0,   0,  0,  5,  146, 0,   0,   0,   115, 33,  0,   0,  68, 63, 0,   0, 0, 12, 116,
                        0,  0,   89, 38,  0,  0,  0,  0,   127, 0,   0,   50,  85,  0,   0,  0,  34, 101, 0, 0, 0,  146,
                        18, 0,   4,  146, 10, 0,  0,  0,   14,  127, 124, 132, 32,  0,   0,  0,  0,  0,   0, 0, 0,  0,
                        0,  0,   0,  0,   0,  0,  0,  0,   0,   0,   0,   0,   0,   0,   0,  0,  0,  0,   0, 0,
                    }},
        [82] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0,  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0,   0, 0,  39,  189, 121,
                        7, 0, 59, 139, 0,   0,   0,   128, 0,   0,   6,   147, 1,   0, 0, 0, 128, 0, 17, 149, 30,  0,
                        0, 0, 0,  129, 124, 140, 151, 42,  0,   0,   0,   0,   128, 0, 0, 0, 125, 0, 0,  0,   0,   128,
                        0, 0, 10, 156, 0,   0,   0,   39,  158, 124, 124, 140, 27,  0, 0, 0, 0,   0, 0,  0,   0,   0,
                        0, 0, 0,  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0,   0, 0,  0,
                    }},
        [83] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0,  0,   0,   0,   0,   0,   0,   0,   0,  0,   0,   0,   3,   36, 14, 0, 0, 0, 0, 0,  152, 136,
                        95, 141, 108, 0,   0,   0,   0,   125, 0,  0,   0,   134, 8,   0,  0,  0, 0, 0, 0, 11, 152, 0,
                        0,  0,   0,   4,   104, 124, 115, 24,  0,  0,   0,   0,   113, 50, 0,  0, 3, 0, 0, 0,  0,   128,
                        36, 0,   5,   166, 0,   0,   0,   0,   14, 142, 134, 137, 101, 0,  0,  0, 0, 0, 0, 0,  0,   0,
                        0,  0,   0,   0,   0,   0,   0,   0,   0,  0,   0,   0,   0,   0,  0,  0, 0, 0, 0, 0,
                    }},
        [84] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0,   0,   0,  0,  0,  0,   0, 0,  0,   0,   0,   0,   0,   0,  0,   0, 0, 0, 0,   0, 9,  122,
                        189, 123, 33, 0,  0,  0,   0, 0,  0,   127, 0,   0,   0,   0,  0,   0, 0, 0, 127, 0, 0,  0,
                        0,   0,   0,  0,  0,  127, 0, 0,  0,   0,   0,   0,   0,   0,  127, 0, 0, 0, 0,   0, 25, 73,
                        0,   128, 0,  32, 71, 0,   0, 27, 148, 124, 158, 124, 134, 66, 0,   0, 0, 0, 0,   0, 0,  0,
                        0,   0,   0,  0,  0,  0,   0, 0,  0,   0,   0,   0,   0,   0,  0,   0, 0, 0, 0,   0,
                    }},
        [85] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,   0,   0,  0,   0,   0,  0, 0, 0, 0,   4, 36, 8, 0,   0, 0,
                                             0, 0,  37,  145, 88, 132, 66,  0,  0, 0, 0, 130, 4, 0,  0, 134, 0, 0,
                                             0, 0,  124, 0,   0,  0,   124, 0,  0, 0, 0, 124, 0, 0,  0, 124, 0, 0,
                                             0, 0,  124, 0,   0,  0,   124, 0,  0, 0, 0, 124, 0, 0,  0, 124, 0, 0,
                                             0, 44, 156, 93,  0,  68,  156, 68, 0, 0, 0, 0,   0, 0,  0, 0,   0, 0,
                                             0, 0,  0,   0,   0,  0,   0,   0,  0, 0, 0, 0,   0, 0,  0, 0,   0, 0,
                                         }},
        [86] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0,   0,  0,  0,   0,  0,  0,
                                             0, 0,   0,   11,  204, 27,  0,   0,   0, 0, 0, 0,   96, 49, 112, 0,  0,  0,
                                             0, 0,   0,   133, 0,   121, 2,   0,   0, 0, 0, 37,  95, 0,  50,  73, 0,  0,
                                             0, 0,   121, 11,  0,   0,   124, 0,   0, 0, 3, 128, 0,  0,  0,   97, 26, 0,
                                             0, 100, 148, 50,  0,   24,  133, 136, 0, 0, 0, 0,   0,  0,  0,   0,  0,  0,
                                             0, 0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0,   0,  0,  0,   0,  0,  0,
                                         }},
        [87] =
            (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                  .alphamap =
                                      (uint8_t[9 * 12]){
                                          0, 0,  0,   0,   0,   0,   0,   0,   0, 0, 0,  0,   0,   0,  0,   0,   0,  0,
                                          0, 0,  142, 93,  0,   52,  187, 0,   0, 0, 0,  128, 120, 0,  119, 136, 0,  0,
                                          0, 0,  127, 117, 3,   133, 116, 5,   0, 0, 0,  126, 63,  72, 118, 88,  33, 0,
                                          0, 13, 112, 4,   195, 52,  57,  63,  0, 0, 42, 82,  0,   50, 2,   27,  93, 0,
                                          0, 91, 140, 64,  0,   39,  126, 128, 0, 0, 0,  0,   0,   0,  0,   0,   0,  0,
                                          0, 0,  0,   0,   0,   0,   0,   0,   0, 0, 0,  0,   0,   0,  0,   0,   0,  0,
                                      }},
        [88] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,   0,   0,  0,   0,   0,  0, 0, 0, 0,  0,  0,   0,  0,   0, 0,
                                             0, 44, 203, 66,  0,  43,  200, 74, 0, 0, 0, 59, 94, 0,   60, 99,  0, 0,
                                             0, 0,  0,   107, 70, 137, 0,   0,  0, 0, 0, 0,  5,  224, 28, 0,   0, 0,
                                             0, 0,  0,   124, 53, 142, 1,   0,  0, 0, 0, 78, 82, 0,   47, 109, 0, 0,
                                             0, 28, 166, 51,  0,  32,  165, 48, 0, 0, 0, 0,  0,  0,   0,  0,   0, 0,
                                             0, 0,  0,   0,   0,  0,   0,   0,  0, 0, 0, 0,  0,  0,   0,  0,   0, 0,
                                         }},
        [89] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,  0,  0,   0,  0,   0, 0,
                                             0, 0,  9,   121, 187, 124, 35,  0,  0, 0, 0, 0,  0,  124, 0,  0,   0, 0,
                                             0, 0,  0,   0,   124, 0,   0,   0,  0, 0, 0, 0,  13, 184, 46, 0,   0, 0,
                                             0, 0,  0,   132, 21,  135, 3,   0,  0, 0, 0, 69, 82, 0,   32, 107, 0, 0,
                                             0, 28, 164, 53,  0,   28,  161, 53, 0, 0, 0, 0,  0,  0,   0,  0,   0, 0,
                                             0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,  0,  0,   0,  0,   0, 0,
                                         }},
        [90] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,   0,  0,   0,  0,   0, 0,
                                             0, 0, 167, 124, 123, 123, 186, 0, 0, 0, 0, 54,  94, 0,   0,  127, 0, 0,
                                             0, 0, 0,   111, 37,  0,   44,  0, 0, 0, 0, 0,   2,  142, 5,  0,   0, 0,
                                             0, 0, 39,  0,   31,  119, 0,   0, 0, 0, 0, 124, 0,  0,   87, 64,  0, 0,
                                             0, 0, 100, 124, 124, 124, 116, 0, 0, 0, 0, 0,   0,  0,   0,  0,   0, 0,
                                             0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,   0,  0,   0,  0,   0, 0,
                                         }},
        [91] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 0, 79,  124, 22, 0, 0, 0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 0, 0, 128, 0,  0,  0, 0,
                        0, 0, 0, 0, 128, 0,   0,  0, 0, 0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 0, 0, 128, 0,  0,  0, 0,
                        0, 0, 0, 0, 128, 0,   0,  0, 0, 0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 0, 0, 137, 64, 11, 0, 0,
                        0, 0, 0, 0, 41,  64,  12, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0,  0,  0, 0,
                    }},
        [92] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,  0,   0,   0,  0,  0, 0, 0, 0, 0,   0,   0,   0,   118, 0, 0,
                                             0, 0, 0,  0,   0,   65, 71, 0, 0, 0, 0, 0,   0,   0,   135, 0,   0, 0,
                                             0, 0, 0,  0,   49,  86, 0,  0, 0, 0, 0, 0,   0,   133, 3,   0,   0, 0,
                                             0, 0, 0,  36,  100, 0,  0,  0, 0, 0, 0, 0,   128, 7,   0,   0,   0, 0,
                                             0, 0, 24, 111, 0,   0,  0,  0, 0, 0, 0, 109, 14,  0,   0,   0,   0, 0,
                                             0, 0, 0,  0,   0,   0,  0,  0, 0, 0, 0, 0,   0,   0,   0,   0,   0, 0,
                                         }},
        [93] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 3, 117, 104, 0, 0, 0, 0, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 0, 0,  127, 0, 0, 0, 0,
                        0, 0, 0, 0,   127, 0, 0, 0, 0, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 0, 0,  127, 0, 0, 0, 0,
                        0, 0, 0, 0,   127, 0, 0, 0, 0, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 1, 60, 149, 0, 0, 0, 0,
                        0, 0, 1, 60,  53,  0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0,  0,   0, 0, 0, 0,
                    }},
        [94] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0,  0,  0,  0, 0,  0, 0, 0, 0, 0,  0,   0, 0,   0,  0, 0, 0, 0, 0, 0,  0,   0,  0, 0, 0,
                        0, 0, 0,  0,  0,  0, 0,  0, 0, 0, 0, 0,  0,   0, 0,   0,  0, 0, 0, 0, 0, 0,  0,   0,  0, 0, 0,
                        0, 0, 83, 16, 0,  2, 97, 0, 0, 0, 0, 13, 139, 1, 116, 39, 0, 0, 0, 0, 0, 39, 162, 75, 0, 0, 0,
                        0, 0, 0,  0,  28, 0, 0,  0, 0, 0, 0, 0,  0,   0, 0,   0,  0, 0, 0, 0, 0, 0,  0,   0,  0, 0, 0,
                    }},
        [95] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 128, 128, 128, 128, 128, 128, 128, 0, 0, 24, 24, 24, 24, 24, 24, 24, 0,
                                             0, 0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,  0,  0,  0,  0,  0,  0,
                                             0, 0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,  0,  0,  0,  0,  0,  0,
                                             0, 0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,  0,  0,  0,  0,  0,  0,
                                             0, 0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,  0,  0,  0,  0,  0,  0,
                                             0, 0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,  0,  0,  0,  0,  0,  0,
                                         }},
        [96] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 26, 0, 0, 0, 0, 0, 0, 0, 0,  4,   0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0,
                                             0, 0,  0, 0, 0, 0, 0, 0, 0, 0,  0,   0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0,
                                             0, 0,  0, 0, 0, 0, 0, 0, 0, 0,  0,   0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0,
                                             0, 7,  0, 0, 0, 0, 0, 0, 0, 69, 113, 0, 0, 0, 0, 0, 0, 8, 93, 0, 0, 0,
                                             0, 0,  0, 0, 0, 0, 0, 0, 0, 0,  0,   0, 0, 0, 0, 0, 0, 0, 0,  0,
                                         }},
        [97] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,   0,   0,   0,   0,   0,  0, 0, 0,  0,   25, 10, 0,  0,   0, 0,
                                             0, 3, 146, 96,  115, 116, 185, 40, 0, 0, 19, 117, 0,  0,  18, 126, 0, 0,
                                             0, 0, 111, 147, 111, 112, 127, 0,  0, 0, 0,  0,   2,  14, 4,  123, 0, 0,
                                             0, 0, 52,  124, 93,  137, 50,  0,  0, 0, 0,  0,   6,  30, 0,  0,   0, 0,
                                             0, 0, 0,   0,   0,   0,   0,   0,  0, 0, 0,  0,   0,  0,  0,  0,   0, 0,
                                             0, 0, 0,   0,   0,   0,   0,   0,  0, 0, 0,  0,   0,  0,  0,  0,   0, 0,
                                         }},
        [98] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0,  0,   0,   0,  0,   0,   0,   0, 0, 0,  0,   0,  22, 18, 0,  0,  0,
                                             0, 70, 162, 120, 94, 113, 117, 0,   0, 0, 0,  180, 19, 0,  0,  73, 62, 0,
                                             0, 0,  139, 0,   0,  0,   12,  112, 0, 0, 0,  181, 21, 0,  0,  77, 65, 0,
                                             0, 0,  132, 117, 97, 117, 121, 0,   0, 0, 0,  128, 0,  18, 15, 0,  0,  0,
                                             0, 36, 143, 0,   0,  0,   0,   0,   0, 0, 37, 47,  0,  0,  0,  0,  0,  0,
                                             0, 0,  0,   0,   0,  0,   0,   0,   0, 0, 0,  0,   0,  0,  0,  0,  0,  0,
                                         }},
        [99] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                     .alphamap =
                                         (uint8_t[9 * 12]){
                                             0, 0, 0,   0,   0,  0,   0,   0,  0, 0, 0, 0,   3, 35, 18, 0,  0,  0,
                                             0, 0, 49,  141, 89, 110, 140, 23, 0, 0, 0, 137, 0, 0,  0,  6,  23, 0,
                                             0, 0, 123, 0,   0,  0,   0,   0,  0, 0, 0, 133, 0, 0,  0,  77, 16, 0,
                                             0, 0, 40,  136, 94, 128, 179, 24, 0, 0, 0, 0,   1, 29, 14, 0,  0,  0,
                                             0, 0, 0,   0,   0,  0,   0,   0,  0, 0, 0, 0,   0, 0,  0,  0,  0,  0,
                                             0, 0, 0,   0,   0,  0,   0,   0,  0, 0, 0, 0,   0, 0,  0,  0,  0,  0,
                                         }},
        [100] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0,  0,  0,   0,  0,   0,   0,   0, 0, 0,  0,   9, 30, 0,  0,   0, 0,
                                              0, 0,  81, 128, 89, 125, 147, 107, 0, 0, 15, 124, 0, 0,  0,  190, 7, 0,
                                              0, 51, 75, 0,   0,  0,   132, 7,   0, 0, 14, 125, 0, 0,  0,  193, 7, 0,
                                              0, 0,  76, 130, 92, 124, 144, 7,   0, 0, 0,  0,   6, 26, 0,  120, 8, 0,
                                              0, 0,  0,  0,   0,  17,  154, 8,   0, 0, 0,  0,   0, 0,  18, 64,  2, 0,
                                              0, 0,  0,  0,   0,  0,   0,   0,   0, 0, 0,  0,   0, 0,  0,  0,   0, 0,
                                          }},
        [101] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0,  0,   3, 35, 9, 0,   0,  0,
                                              0, 0,  64,  129, 87,  107, 145, 13, 0, 0, 10, 130, 0, 0,  0, 0,   0,  0,
                                              0, 50, 164, 124, 124, 124, 133, 28, 0, 0, 17, 147, 0, 0,  0, 119, 11, 0,
                                              0, 0,  80,  148, 101, 150, 77,  0,  0, 0, 0,  0,   5, 32, 5, 0,   0,  0,
                                              0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0,  0,   0, 0,  0, 0,   0,  0,
                                              0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0,  0,   0, 0,  0, 0,   0,  0,
                                          }},
        [102] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0, 0,  0,   0,   0,   0,  0,  0, 0, 0, 0, 0,  0,  0,  0,  0, 0,
                                              0, 0, 71, 154, 156, 123, 68, 0,  0, 0, 0, 0, 59, 63, 0,  0,  0, 0,
                                              0, 0, 0,  59,  63,  0,   0,  0,  0, 0, 0, 0, 59, 63, 0,  0,  0, 0,
                                              0, 0, 57, 154, 156, 123, 84, 0,  0, 0, 0, 0, 55, 68, 0,  0,  0, 0,
                                              0, 0, 0,  2,   142, 77,  79, 37, 0, 0, 0, 0, 0,  0,  46, 42, 8, 0,
                                              0, 0, 0,  0,   0,   0,   0,  0,  0, 0, 0, 0, 0,  0,  0,  0,  0, 0,
                                          }},
        [103] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0,  0,  51,  69,  138, 77,  0,  0, 0, 0,  0,   0,  0,  0,  141, 0, 0,
                                              0, 0,  45, 134, 118, 92,  123, 0,  0, 0, 9,  140, 1,  0,  41, 176, 0, 0,
                                              0, 50, 77, 0,   0,   0,   137, 0,  0, 0, 21, 118, 0,  0,  11, 173, 0, 0,
                                              0, 0,  91, 124, 94,  124, 163, 72, 0, 0, 0,  0,   10, 23, 0,  0,   0, 0,
                                              0, 0,  0,  0,   0,   0,   0,   0,  0, 0, 0,  0,   0,  0,  0,  0,   0, 0,
                                              0, 0,  0,  0,   0,   0,   0,   0,  0, 0, 0,  0,   0,  0,  0,  0,   0, 0,
                                          }},
        [104] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0,  0,   0,  0,  0, 0,   0, 0,
                                              0, 28, 189, 85,  0,   57,  187, 55, 0, 0, 0,  127, 0,  0,  0, 123, 0, 0,
                                              0, 0,  127, 0,   0,   0,   123, 0,  0, 0, 0,  129, 22, 0,  0, 134, 0, 0,
                                              0, 0,  128, 116, 101, 127, 80,  0,  0, 0, 0,  128, 0,  21, 4, 0,   0, 0,
                                              0, 20, 159, 0,   0,   0,   0,   0,  0, 0, 21, 63,  0,  0,  0, 0,   0, 0,
                                              0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0,  0,   0,  0,  0, 0,   0, 0,
                                          }},
        [105] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0,  0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 91, 124, 190, 124, 113, 1, 0,
                        0, 0, 0,  0,   128, 0, 0, 0, 0, 0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 0,  0,   128, 0,   0,   0, 0,
                        0, 0, 28, 124, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0,  0,   137, 0,   0,   0, 0,
                        0, 0, 0,  0,   87,  0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0,  0,   0,   0,   0,   0, 0,
                    }},
        [106] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 29, 68,  95,  148, 0,  0, 0, 0, 0, 0, 0, 0, 113, 26, 0, 0, 0, 0, 0, 0, 0,  92,  36, 0, 0,
                        0, 0, 0,  0,   0,   92,  36, 0, 0, 0, 0, 0, 0, 0, 92,  36, 0, 0, 0, 0, 0, 0, 0,  92,  36, 0, 0,
                        0, 0, 51, 124, 124, 171, 36, 0, 0, 0, 0, 0, 0, 0, 0,   0,  0, 0, 0, 0, 0, 0, 18, 119, 0,  0, 0,
                        0, 0, 0,  0,   11,  75,  0,  0, 0, 0, 0, 0, 0, 0, 0,   0,  0, 0, 0, 0, 0, 0, 0,  0,   0,  0, 0,
                    }},
        [107] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,  0,  0,   0,   0, 0, 0,
                                              0, 11, 157, 55,  0,   114, 171, 40, 0, 0, 0, 67, 55, 45,  129, 1, 0, 0,
                                              0, 0,  67,  161, 129, 1,   0,   0,  0, 0, 0, 67, 81, 138, 18,  0, 0, 0,
                                              0, 0,  67,  55,  27,  209, 94,  0,  0, 0, 0, 67, 55, 0,   0,   0, 0, 0,
                                              0, 5,  114, 55,  0,   0,   0,   0,  0, 0, 6, 63, 13, 0,   0,   0, 0, 0,
                                              0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,  0,  0,   0,   0, 0, 0,
                                          }},
        [108] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0,  0,  0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 91, 124, 190, 124, 113, 1, 0,
                        0, 0, 0,  0,  128, 0, 0, 0, 0, 0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 0,  0,   128, 0,   0,   0, 0,
                        0, 0, 0,  0,  128, 0, 0, 0, 0, 0, 0, 0, 0, 128, 0, 0, 0, 0, 0, 0, 13, 64,  150, 0,   0,   0, 0,
                        0, 0, 14, 64, 54,  0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0,  0,   0,   0,   0,   0, 0,
                    }},
        [109] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0,   0,   0,   0,   0,  0,   0,   0,   0,   0,   0,   0,   0,  0,  0,
                                              0, 0,   0,   107, 157, 1,  137, 53,  24,  167, 0,   0,   36,  88, 0,  120,
                                              0, 24,  100, 0,   0,   36, 88,  0,   120, 0,   24,  100, 0,   0,  35, 97,
                                              0, 130, 2,   25,  99,  0,  0,   106, 184, 109, 150, 136, 137, 35, 0,  0,
                                              0, 0,   24,  0,   7,   13, 0,   0,   0,   0,   0,   0,   0,   0,  0,  0,
                                              0, 0,   0,   0,   0,   0,  0,   0,   0,   0,   0,   0,   0,   0,  0,  0,
                                              0, 0,   0,   0,   0,   0,  0,   0,   0,   0,   0,   0,
                                          }},
        [110] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0,  0,   0,   0,  0,   0,   0,  0, 0, 0, 0,   0,  0,  0, 0,   0, 0,
                                              0, 25, 187, 88,  0,  37,  189, 40, 0, 0, 0, 123, 0,  0,  0, 127, 0, 0,
                                              0, 0,  123, 0,   0,  0,   127, 0,  0, 0, 0, 123, 22, 0,  0, 139, 0, 0,
                                              0, 9,  185, 109, 97, 127, 88,  0,  0, 0, 0, 0,   0,  21, 6, 0,   0, 0,
                                              0, 0,  0,   0,   0,  0,   0,   0,  0, 0, 0, 0,   0,  0,  0, 0,   0, 0,
                                              0, 0,  0,   0,   0,  0,   0,   0,  0, 0, 0, 0,   0,  0,  0, 0,   0, 0,
                                          }},
        [111] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0,  0,   0,   0,  0,   0,  0,  0, 0, 0, 0,   4, 35, 9, 0,   0,  0,
                                              0, 0,  60,  134, 88, 126, 90, 0,  0, 0, 1, 138, 0, 0,  0, 110, 31, 0,
                                              0, 23, 104, 0,   0,  0,   52, 75, 0, 0, 1, 137, 0, 0,  0, 110, 28, 0,
                                              0, 0,  55,  134, 92, 126, 84, 0,  0, 0, 0, 0,   2, 31, 6, 0,   0,  0,
                                              0, 0,  0,   0,   0,  0,   0,  0,  0, 0, 0, 0,   0, 0,  0, 0,   0,  0,
                                              0, 0,  0,   0,   0,  0,   0,  0,  0, 0, 0, 0,   0, 0,  0, 0,   0,  0,
                                          }},
        [112] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 39, 162, 67,  6,   0,   0,   0,   0, 0, 0, 128, 0,  0,  0,  0,   0,  0,
                                              0, 0,  128, 93,  118, 129, 73,  0,   0, 0, 0, 179, 49, 0,  0,  105, 44, 0,
                                              0, 0,  141, 0,   0,   0,   13,  110, 0, 0, 0, 177, 16, 0,  0,  63,  73, 0,
                                              0, 70, 166, 127, 97,  112, 121, 0,   0, 0, 0, 0,   0,  21, 15, 0,   0,  0,
                                              0, 0,  0,   0,   0,   0,   0,   0,   0, 0, 0, 0,   0,  0,  0,  0,   0,  0,
                                              0, 0,  0,   0,   0,   0,   0,   0,   0, 0, 0, 0,   0,  0,  0,  0,   0,  0,
                                          }},
        [113] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0,  0,  0,   0,   55,  156, 63,  0, 0, 0,  0,   0, 0,  0,  119, 7, 0,
                                              0, 0,  39, 131, 121, 117, 126, 7,   0, 0, 8,  139, 2, 0,  15, 207, 7, 0,
                                              0, 50, 77, 0,   0,   0,   134, 7,   0, 0, 20, 119, 0, 0,  0,  184, 7, 0,
                                              0, 0,  85, 126, 91,  128, 155, 107, 0, 0, 0,  0,   7, 29, 0,  0,   0, 0,
                                              0, 0,  0,  0,   0,   0,   0,   0,   0, 0, 0,  0,   0, 0,  0,  0,   0, 0,
                                              0, 0,  0,  0,   0,   0,   0,   0,   0, 0, 0,  0,   0, 0,  0,  0,   0, 0,
                                          }},
        [114] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0, 0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0,   0,  0, 0,  0, 0,
                                              0, 0, 102, 187, 124, 124, 35,  0,  0, 0, 0, 0, 124, 0,  0, 0,  0, 0,
                                              0, 0, 0,   124, 0,   0,   0,   0,  0, 0, 0, 0, 129, 93, 0, 0,  0, 0,
                                              0, 0, 71,  184, 55,  133, 123, 58, 0, 0, 0, 0, 0,   0,  0, 11, 0, 0,
                                              0, 0, 0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0,   0,  0, 0,  0, 0,
                                              0, 0, 0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0,   0,  0, 0,  0, 0,
                                          }},
        [115] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,  6,  35, 3, 0,   0, 0,
                                              0, 0, 149, 128, 91,  119, 121, 0, 0, 0, 0, 71, 0,  0,  0, 154, 0, 0,
                                              0, 0, 1,   65,  115, 126, 65,  0, 0, 0, 0, 89, 87, 2,  0, 45,  0, 0,
                                              0, 0, 55,  147, 95,  128, 135, 0, 0, 0, 0, 0,  0,  29, 8, 0,   0, 0,
                                              0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,  0,  0,  0, 0,   0, 0,
                                              0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,  0,  0,  0, 0,   0, 0,
                                          }},
        [116] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0,  0,   0,   0,   0,   0,   0, 0, 0, 0, 0,  0,  31, 10, 0, 0, 0,
                                              0, 0,  17,  153, 91,  109, 123, 0, 0, 0, 0, 65, 66, 0,  0,  0, 0, 0,
                                              0, 0,  68,  60,  0,   0,   0,   0, 0, 0, 0, 68, 60, 0,  0,  0, 0, 0,
                                              0, 38, 159, 154, 124, 121, 7,   0, 0, 0, 0, 68, 60, 0,  0,  0, 0, 0,
                                              0, 0,  40,  35,  0,   0,   0,   0, 0, 0, 0, 0,  0,  0,  0,  0, 0, 0,
                                              0, 0,  0,   0,   0,   0,   0,   0, 0, 0, 0, 0,  0,  0,  0,  0, 0, 0,
                                          }},
        [117] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   8, 24, 0, 0,   0, 0,
                                              0, 0,  44,  137, 101, 130, 177, 40, 0, 0, 0, 122, 5, 0,  4, 146, 0, 0,
                                              0, 0,  128, 0,   0,   0,   128, 0,  0, 0, 0, 128, 0, 0,  0, 128, 0, 0,
                                              0, 39, 188, 0,   0,   97,  160, 0,  0, 0, 0, 0,   0, 0,  0, 0,   0, 0,
                                              0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   0, 0,  0, 0,   0, 0,
                                              0, 0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0,   0, 0,  0, 0,   0, 0,
                                          }},
        [118] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0,   0,  0, 0,  0,  0, 0, 0,   0,   0,  0,   0,  0,   0,  0, 0,  0,   0,   0, 0,  0,  19,
                        184, 66, 0, 0,  0,  0, 0, 0,   116, 23, 128, 0,  0,   0,  0, 0,  6,   133, 0, 91, 38, 0,
                        0,   0,  0, 95, 44, 0, 6, 124, 0,   0,  0,   59, 196, 82, 0, 58, 191, 84,  0, 0,  0,  0,
                        0,   0,  0, 0,  0,  0, 0, 0,   0,   0,  0,   0,  0,   0,  0, 0,  0,   0,   0, 0,  0,  0,
                        0,   0,  0, 0,  0,  0, 0, 0,   0,   0,  0,   0,  0,   0,  0, 0,  0,   0,   0, 0,
                    }},
        [119] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0,   0,   0,   0, 0,   0, 0,   0,   0,  0,   0,   0,   0,  0, 0, 0,   0,   0,   0,  49,  172,
                        0, 117, 104, 0,   0, 0,   0, 105, 130, 17, 128, 125, 0,   0,  0, 0, 121, 34,  148, 80, 126, 0,
                        0, 0,   0,   120, 0, 152, 7, 110, 17,  0,  0,   64,  180, 22, 0, 3, 153, 113, 0,   0,  0,   0,
                        0, 0,   0,   0,   0, 0,   0, 0,   0,   0,  0,   0,   0,   0,  0, 0, 0,   0,   0,   0,  0,   0,
                        0, 0,   0,   0,   0, 0,   0, 0,   0,   0,  0,   0,   0,   0,  0, 0, 0,   0,   0,   0,
                    }},
        [120] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0,  0,   0,   0,   0,  0,   0,  0, 0, 0, 0,  0,   0,  0,   0,  0, 0,
                                              0, 28, 204, 94,  0,   59, 213, 56, 0, 0, 0, 21, 142, 12, 131, 48, 0, 0,
                                              0, 0,  0,   21,  218, 58, 0,   0,  0, 0, 0, 3,  134, 51, 142, 17, 0, 0,
                                              0, 2,  172, 121, 0,   71, 200, 18, 0, 0, 0, 0,  0,   0,  0,   0,  0, 0,
                                              0, 0,  0,   0,   0,   0,  0,   0,  0, 0, 0, 0,  0,   0,  0,   0,  0, 0,
                                              0, 0,  0,   0,   0,   0,  0,   0,  0, 0, 0, 0,  0,   0,  0,   0,  0, 0,
                                          }},
        [121] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 10, 67,  121, 105, 1,  0,   0,  0, 0, 0, 0,  2,  125, 0,   0,   0, 0,
                                              0, 0,  0,   3,   187, 37, 0,   0,  0, 0, 0, 0,  92, 50,  122, 0,   0, 0,
                                              0, 0,  3,   136, 0,   94, 32,  0,  0, 0, 0, 93, 49, 0,   5,   121, 0, 0,
                                              0, 28, 197, 59,  0,   27, 187, 55, 0, 0, 0, 0,  0,  0,   0,   0,   0, 0,
                                              0, 0,  0,   0,   0,   0,  0,   0,  0, 0, 0, 0,  0,  0,   0,   0,   0, 0,
                                              0, 0,  0,   0,   0,   0,  0,   0,  0, 0, 0, 0,  0,  0,   0,   0,   0, 0,
                                          }},
        [122] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = 9, .height = 12},
                                      .alphamap =
                                          (uint8_t[9 * 12]){
                                              0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,  0,   0,  0,   0,  0, 0,
                                              0, 0, 123, 160, 124, 124, 174, 0, 0, 0, 0, 2,  137, 22, 0,   41, 0, 0,
                                              0, 0, 0,   8,   143, 11,  0,   0, 0, 0, 0, 39, 0,   18, 141, 4,  0, 0,
                                              0, 0, 129, 124, 124, 156, 137, 0, 0, 0, 0, 0,  0,   0,  0,   0,  0, 0,
                                              0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,  0,   0,  0,   0,  0, 0,
                                              0, 0, 0,   0,   0,   0,   0,   0, 0, 0, 0, 0,  0,   0,  0,   0,  0, 0,
                                          }},
        [123] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 0, 14,  79, 0, 0, 0, 0, 0, 0, 0,   117, 23, 0, 0, 0, 0, 0, 0, 0,  123, 0,  0, 0, 0,
                        0, 0, 0, 0, 128, 0,  0, 0, 0, 0, 0, 2, 115, 99,  0,  0, 0, 0, 0, 0, 0, 59, 128, 0,  0, 0, 0,
                        0, 0, 0, 0, 124, 0,  0, 0, 0, 0, 0, 0, 0,   124, 0,  0, 0, 0, 0, 0, 0, 0,  102, 74, 0, 0, 0,
                        0, 0, 0, 0, 0,   32, 0, 0, 0, 0, 0, 0, 0,   0,   0,  0, 0, 0, 0, 0, 0, 0,  0,   0,  0, 0, 0,
                    }},
        [124] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 0, 39,  0, 0, 0, 0, 0, 0, 0, 0, 124, 0, 0, 0, 0, 0, 0, 0, 0, 124, 0, 0, 0, 0,
                        0, 0, 0, 0, 124, 0, 0, 0, 0, 0, 0, 0, 0, 124, 0, 0, 0, 0, 0, 0, 0, 0, 124, 0, 0, 0, 0,
                        0, 0, 0, 0, 124, 0, 0, 0, 0, 0, 0, 0, 0, 124, 0, 0, 0, 0, 0, 0, 0, 0, 122, 0, 0, 0, 0,
                        0, 0, 0, 0, 11,  0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0,
                    }},
        [125] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 65, 27,  0, 0, 0, 0, 0, 0, 0, 9, 131, 0,   0,  0, 0, 0, 0, 0, 0,  124, 0,  0, 0, 0,
                        0, 0, 0, 0,  127, 0, 0, 0, 0, 0, 0, 0, 0, 67,  131, 18, 0, 0, 0, 0, 0, 0,  97,  86, 4, 0, 0,
                        0, 0, 0, 0,  124, 0, 0, 0, 0, 0, 0, 0, 0, 124, 0,   0,  0, 0, 0, 0, 0, 48, 127, 0,  0, 0, 0,
                        0, 0, 0, 30, 1,   0, 0, 0, 0, 0, 0, 0, 0, 0,   0,   0,  0, 0, 0, 0, 0, 0,  0,   0,  0, 0, 0,
                    }},
        [126] =
            (MadLOL_TransPattern){
                .size = (MadLOL_Size){.width = 9, .height = 12},
                .alphamap =
                    (uint8_t[9 * 12]){
                        0, 0, 0, 0,  0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0,  0,  0, 0, 0, 0, 0,   0,   0,   0,  0,   0, 0,
                        0, 0, 0, 0,  0, 0, 0, 0, 0, 0, 0, 21, 0, 9, 87, 20, 0, 0, 0, 0, 109, 104, 143, 42, 126, 4, 0,
                        0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0,  0,  0, 0, 0, 0, 0,   0,   0,   0,  0,   0, 0,
                        0, 0, 0, 0,  0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0,  0,  0, 0, 0, 0, 0,   0,   0,   0,  0,   0, 0,
                    }},
    }};
MadLOL_TransFontMap* transFontMap_active = &MadLOL_defaultTransFont;
