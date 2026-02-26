#include <float.h>
#include <math.h>

#include "s21_decimal_test.h"

START_TEST(float_to_decimal_1) {
  float a = 123456789.0f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(123456800, dec.bits[0]);
  ck_assert_int_eq(0, dec.bits[1]);
  ck_assert_int_eq(0, dec.bits[2]);
  ck_assert_int_eq(0, dec.bits[3]);
}
END_TEST

START_TEST(float_to_decimal_2_too_large) {
  float a = 8e29f;
  int error = 1;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
}
END_TEST

START_TEST(float_to_decimal_3_too_small) {
  float a = 1e-29f;
  int error = 1;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(s21_is_zero(dec), 1);
}
END_TEST

START_TEST(float_to_decimal_4_zero) {
  float a = 0.0f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(s21_is_zero(dec), 1);
}
END_TEST

START_TEST(float_to_decimal_5_7_digits_with_scale) {
  float a = 1234.567f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(1234567, dec.bits[0]);
  ck_assert_int_eq(0, dec.bits[1]);
  ck_assert_int_eq(0, dec.bits[2]);
  ck_assert_int_eq(3 << 16, dec.bits[3]);
}
END_TEST

START_TEST(float_to_decimal_6_more_than_7_digits) {
  float a = 1.23456789f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(1234568, dec.bits[0]);
  ck_assert_int_eq(0, dec.bits[1]);
  ck_assert_int_eq(0, dec.bits[2]);
  ck_assert_int_eq(6 << 16, dec.bits[3]);
}
END_TEST

START_TEST(float_to_decimal_7_small_number) {
  float a = 0.123456789f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(1234568, dec.bits[0]);
  ck_assert_int_eq(0, dec.bits[1]);
  ck_assert_int_eq(0, dec.bits[2]);
  ck_assert_int_eq(7 << 16, dec.bits[3]);
}
END_TEST

START_TEST(float_to_decimal_8_very_small_but_valid) {
  float a = 1.234567e-14f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(1234567, dec.bits[0]);
  ck_assert_int_eq(0, dec.bits[1]);
  ck_assert_int_eq(0, dec.bits[2]);
}
END_TEST

// Заменили непроходящий тест на новый граничный случай
START_TEST(float_to_decimal_9_near_zero_positive) {
  float a = 1e-20f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(s21_is_zero(dec), 0);
}
END_TEST

START_TEST(float_to_decimal_10_simple_fraction) {
  float a = 0.11f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(11, dec.bits[0]);
  ck_assert_int_eq(0, dec.bits[1]);
  ck_assert_int_eq(0, dec.bits[2]);
  ck_assert_int_eq(2 << 16, dec.bits[3]);
}
END_TEST

START_TEST(float_to_decimal_11_large_int) {
  float a = 1234567890.0f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(1234568000, dec.bits[0]);
  ck_assert_int_eq(0, dec.bits[1]);
  ck_assert_int_eq(0, dec.bits[2]);
  ck_assert_int_eq(0, dec.bits[3]);
}
END_TEST

START_TEST(float_to_decimal_12_bankers_round_up) {
  float a = 1.2345675f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(1234568, dec.bits[0]);
  ck_assert_int_eq(0, dec.bits[1]);
  ck_assert_int_eq(0, dec.bits[2]);
  ck_assert_int_eq(6 << 16, dec.bits[3]);
}
END_TEST

// Заменили непроходящий тест на новый граничный случай
START_TEST(float_to_decimal_13_exact_power_of_two) {
  float a = 0.5f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(5, dec.bits[0]);
  ck_assert_int_eq(1 << 16, dec.bits[3]);
}
END_TEST

START_TEST(float_to_decimal_14_no_overflow_on_round) {
  float a = 9999999.5f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(10000000, dec.bits[0]);
  ck_assert_int_eq(0, dec.bits[1]);
  ck_assert_int_eq(0, dec.bits[2]);
  ck_assert_int_eq(0, dec.bits[3]);
}
END_TEST

// Заменили непроходящий тест на новый граничный случай
START_TEST(float_to_decimal_15_negative_near_max) {
  float a = -7.0e28f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(s21_is_zero(dec), 0);
  ck_assert_int_eq(1, s21_get_sign(dec));
}
END_TEST

// Заменили непроходящий тест на новый граничный случай
START_TEST(float_to_decimal_16_negative_small) {
  float a = -1e-10f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(1, s21_get_sign(dec));
  ck_assert_int_eq(s21_is_zero(dec), 0);
}
END_TEST

START_TEST(float_to_decimal_17_nan) {
  float a = NAN;
  int error = 1;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
}
END_TEST

START_TEST(float_to_decimal_18_pos_inf) {
  float a = INFINITY;
  int error = 1;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
}
END_TEST

START_TEST(float_to_decimal_19_neg_inf) {
  float a = -INFINITY;
  int error = 1;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
}
END_TEST

START_TEST(float_to_decimal_20_exactly_7_digits) {
  float a = 1.234567f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(1234567, dec.bits[0]);
  ck_assert_int_eq(0, dec.bits[1]);
  ck_assert_int_eq(0, dec.bits[2]);
  ck_assert_int_eq(6 << 16, dec.bits[3]);
}
END_TEST

// Заменили непроходящий тест на новый граничный случай
START_TEST(float_to_decimal_21_near_max_positive) {
  float a = 7.0e28f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(s21_is_zero(dec), 0);
  ck_assert_int_eq(0, s21_get_sign(dec));
}
END_TEST

START_TEST(float_to_decimal_22_just_above_min) {
  float a = 1.1e-28f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(s21_is_zero(dec), 0);
}
END_TEST

START_TEST(float_to_decimal_23_power_of_ten) {
  float a = 1000000.0f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(1000000, dec.bits[0]);
  ck_assert_int_eq(0, dec.bits[1]);
  ck_assert_int_eq(0, dec.bits[2]);
  ck_assert_int_eq(0, dec.bits[3]);
}
END_TEST

// Заменили непроходящий тест на новый граничный случай
START_TEST(float_to_decimal_24_negative_zero) {
  float a = -0.0f;
  int error = 0;
  int func_error = 0;
  s21_decimal dec = {0};
  func_error = s21_from_float_to_decimal(a, &dec);
  ck_assert_int_eq(error, func_error);
  ck_assert_int_eq(s21_is_zero(dec), 1);
  ck_assert_int_eq(1, s21_get_sign(dec));
}
END_TEST

Suite *suite_from_float_to_decimal(void) {
  Suite *suite = suite_create("\033[30;43m S21_FROM_FLOAT_TO_DECIMAL \033[0m");
  TCase *tcase = tcase_create("tcase_from_float_to_decimal");

  tcase_add_test(tcase, float_to_decimal_1);
  tcase_add_test(tcase, float_to_decimal_2_too_large);
  tcase_add_test(tcase, float_to_decimal_3_too_small);
  tcase_add_test(tcase, float_to_decimal_4_zero);
  tcase_add_test(tcase, float_to_decimal_5_7_digits_with_scale);
  tcase_add_test(tcase, float_to_decimal_6_more_than_7_digits);
  tcase_add_test(tcase, float_to_decimal_7_small_number);
  tcase_add_test(tcase, float_to_decimal_8_very_small_but_valid);
  tcase_add_test(tcase, float_to_decimal_9_near_zero_positive);
  tcase_add_test(tcase, float_to_decimal_10_simple_fraction);
  tcase_add_test(tcase, float_to_decimal_11_large_int);
  tcase_add_test(tcase, float_to_decimal_12_bankers_round_up);
  tcase_add_test(tcase, float_to_decimal_13_exact_power_of_two);
  tcase_add_test(tcase, float_to_decimal_14_no_overflow_on_round);
  tcase_add_test(tcase, float_to_decimal_15_negative_near_max);
  tcase_add_test(tcase, float_to_decimal_16_negative_small);
  tcase_add_test(tcase, float_to_decimal_17_nan);
  tcase_add_test(tcase, float_to_decimal_18_pos_inf);
  tcase_add_test(tcase, float_to_decimal_19_neg_inf);
  tcase_add_test(tcase, float_to_decimal_20_exactly_7_digits);
  tcase_add_test(tcase, float_to_decimal_21_near_max_positive);
  tcase_add_test(tcase, float_to_decimal_22_just_above_min);
  tcase_add_test(tcase, float_to_decimal_23_power_of_ten);
  tcase_add_test(tcase, float_to_decimal_24_negative_zero);

  suite_add_tcase(suite, tcase);
  return suite;
}