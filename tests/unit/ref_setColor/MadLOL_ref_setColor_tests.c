#define MADLOL_CREATE_REFERENCE_PIXEL
#include "MadLOL_frame_buffer.h"
#include "MadLOL_types.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

void test_setColor_fail_rejectsNull(void) {
  MadLOL_Status_t status_expected = LOL_NULLPTR;
  MadLOL_Color color_test = {0};

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_setColor(NULL, color_test), "FUT did not reject null pointer");
}

void test_setColor_success(void) {
  static MadLOL_Pixel pixel_test = {.color = {.R = 0, .G = 0, .B = 0}};
  MadLOL_Status_t status_expected = LOL_SUCCESS;
  MadLOL_Color color_test = {.R = 15, .G = 33, .B = 5};

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_setColor(&pixel_test, color_test),
                            "FUT returned non-success status");
  TEST_ASSERT_EQUAL_MESSAGE(color_test.R, pixel_test.color.R, "R channel did not match expected");
  TEST_ASSERT_EQUAL_MESSAGE(color_test.G, pixel_test.color.G, "G channel did not match expected");
  TEST_ASSERT_EQUAL_MESSAGE(color_test.B, pixel_test.color.B, "B channel did not match expected");
}

void test_setAlpha_fail_rejectsNull(void) {
  MadLOL_Status_t status_expected = LOL_NULLPTR;
  MadLOL_Color color_test = {0};
  MadLOL_Alpha alpha_test = 0;

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_setAlpha(NULL, color_test, alpha_test),
                            "FUT did not reject null pointer");
}

void test_setAlpha_success_transparent(void) {
  static MadLOL_Pixel pixel_test = {.color = {.R = 0, .G = 0, .B = 0}};
  MadLOL_Status_t status_expected = LOL_SUCCESS;
  MadLOL_Color color_expected = {.R = 0, .G = 0, .B = 0};
  MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  MadLOL_Alpha alpha_test = 0;

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_setAlpha(&pixel_test, color_test, alpha_test),
                            "FUT returned non-success status");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.R, pixel_test.color.R, "R channel did not match expected");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.G, pixel_test.color.G, "G channel did not match expected");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.B, pixel_test.color.B, "B channel did not match expected");
}

void test_setAlpha_success_opaque(void) {
  static MadLOL_Pixel pixel_test = {.color = {.R = 0, .G = 0, .B = 0}};
  MadLOL_Status_t status_expected = LOL_SUCCESS;
  MadLOL_Color color_expected = {.R = 31, .G = 63, .B = 31};
  MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  MadLOL_Alpha alpha_test = 255;

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_setAlpha(&pixel_test, color_test, alpha_test),
                            "FUT returned non-success status");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.R, pixel_test.color.R, "R channel did not match expected");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.G, pixel_test.color.G, "G channel did not match expected");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.B, pixel_test.color.B, "B channel did not match expected");
}

void test_setAlpha_success_25(void) {
  static MadLOL_Pixel pixel_test = {.color = {.R = 0, .G = 0, .B = 0}};
  MadLOL_Status_t status_expected = LOL_SUCCESS;
  MadLOL_Color color_expected = {.R = 7, .G = 15, .B = 7};
  MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  MadLOL_Alpha alpha_test = 64;

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_setAlpha(&pixel_test, color_test, alpha_test),
                            "FUT returned non-success status");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.R, pixel_test.color.R, "R channel did not match expected");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.G, pixel_test.color.G, "G channel did not match expected");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.B, pixel_test.color.B, "B channel did not match expected");
}

void test_setAlpha_success_50(void) {
  static MadLOL_Pixel pixel_test = {.color = {.R = 0, .G = 0, .B = 0}};
  MadLOL_Status_t status_expected = LOL_SUCCESS;
  MadLOL_Color color_expected = {.R = 15, .G = 31, .B = 15};
  MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  MadLOL_Alpha alpha_test = 128;

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_setAlpha(&pixel_test, color_test, alpha_test),
                            "FUT returned non-success status");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.R, pixel_test.color.R, "R channel did not match expected");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.G, pixel_test.color.G, "G channel did not match expected");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.B, pixel_test.color.B, "B channel did not match expected");
}

void test_setAlpha_success_75(void) {
  static MadLOL_Pixel pixel_test = {.color = {.R = 0, .G = 0, .B = 0}};
  MadLOL_Status_t status_expected = LOL_SUCCESS;
  MadLOL_Color color_expected = {.R = 23, .G = 47, .B = 23};
  MadLOL_Color color_test = {.R = 31, .G = 63, .B = 31};
  MadLOL_Alpha alpha_test = 192;

  TEST_ASSERT_EQUAL_MESSAGE(status_expected, MadLOL_setAlpha(&pixel_test, color_test, alpha_test),
                            "FUT returned non-success status");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.R, pixel_test.color.R, "R channel did not match expected");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.G, pixel_test.color.G, "G channel did not match expected");
  TEST_ASSERT_EQUAL_MESSAGE(color_expected.B, pixel_test.color.B, "B channel did not match expected");
}

int main(void) {
  UNITY_BEGIN();

  RUN_TEST(test_setColor_fail_rejectsNull);
  RUN_TEST(test_setColor_success);

  RUN_TEST(test_setAlpha_fail_rejectsNull);
  RUN_TEST(test_setAlpha_success_transparent);
  RUN_TEST(test_setAlpha_success_opaque);
  RUN_TEST(test_setAlpha_success_25);
  RUN_TEST(test_setAlpha_success_50);
  RUN_TEST(test_setAlpha_success_75);

  return UNITY_END();
}
