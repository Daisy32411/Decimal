#include "s21_decimal_test.h"

START_TEST(s21_from_decimal_to_float_test_1) {
  s21_decimal src = {{0x0, 0x0, 0x0, 0x0}};
  float dst = 0.0f;
  float expected = 0.0f;

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-6);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_2) {
  s21_decimal src = {{0x1, 0x0, 0x0, 0x0}};
  float dst = 0.0f;
  float expected = 1.0f;

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-6);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_3) {
  s21_decimal src = {{0x1, 0x0, 0x0, 0x80000000}};
  float dst = 0.0f;
  float expected = -1.0f;

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-6);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_4) {
  s21_decimal src = {{0xA, 0x0, 0x0, 0x10000}};  // 10 со scale=1
  float dst = 0.0f;
  float expected = 1.0f;  // 10/10 = 1.0

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-6);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_5) {
  s21_decimal src = {{0x64, 0x0, 0x0, 0x20000}};  // 100 со scale=2
  float dst = 0.0f;
  float expected = 1.0f;  // 100/100 = 1.0

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-6);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_6) {
  s21_decimal src = {{0x3E8, 0x0, 0x0, 0x30000}};  // 1000 со scale=3
  float dst = 0.0f;
  float expected = 1.0f;  // 1000/1000 = 1.0

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-6);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_7) {
  s21_decimal src = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  float dst = 0.0f;
  float expected = 79228162514264337593543950335.0f;

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e6);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_8) {
  s21_decimal src = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  float dst = 0.0f;
  float expected = -79228162514264337593543950335.0f;

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e6);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_9) {
  s21_decimal src = {{0x2, 0x0, 0x0, 0x10000}};  // 2 со scale=1
  float dst = 0.0f;
  float expected = 0.2f;  // 2/10 = 0.2

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-6);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_10) {
  s21_decimal src = {{0x5, 0x0, 0x0, 0x10000}};  // 5 со scale=1
  float dst = 0.0f;
  float expected = 0.5f;  // 5/10 = 0.5

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-6);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_11) {
  s21_decimal src = {{0x1, 0x0, 0x0, 0x1C0000}};  // 1 со scale=28
  float dst = 0.0f;
  float expected = 1e-28f;

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-30);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_12) {
  s21_decimal src = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x1C0000}};
  // 79228162514264337593543950335 со scale=28
  float dst = 0.0f;
  float expected = 7.9228162514264337593543950335f;

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-6);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_13) {
  s21_decimal src = {{0x0, 0x0, 0x0, 0x0}};

  int result = s21_from_decimal_to_float(src, NULL);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_14) {
  s21_decimal src = {{0x0, 0x0, 0x0, 0x80000000}};
  float dst = 0.0f;
  float expected = -0.0f;

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-6);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_15) {
  s21_decimal src = {{0x7FFFFFFF, 0x0, 0x0, 0x0}};
  float dst = 0.0f;
  float expected = 2147483647.0f;

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-3);
}
END_TEST

START_TEST(s21_from_decimal_to_float_test_16) {
  s21_decimal src = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x801C0000}};
  float dst = 0.0f;
  float expected = -7.9228162514264337593543950335f;

  int result = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, expected, 1e-6);
}
END_TEST

Suite *suite_from_decimal_to_float(void) {
  Suite *suite = suite_create("\033[30;43m S21_FROM_DECIMAL_TO_FLOAT \033[0m");
  TCase *tcase = tcase_create("tcase_from_decimal_to_float");

  tcase_add_test(tcase, s21_from_decimal_to_float_test_1);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_2);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_3);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_4);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_5);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_6);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_7);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_8);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_9);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_10);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_11);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_12);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_13);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_14);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_15);
  tcase_add_test(tcase, s21_from_decimal_to_float_test_16);
  suite_add_tcase(suite, tcase);
  return suite;
}