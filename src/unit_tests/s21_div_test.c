// s21_div_test.c

#include "s21_decimal_test.h"

// Тест деления целых чисел (10 / 2 = 5)
START_TEST(s21_div_test_1) {
  s21_decimal value_1 = {{10, 0, 0, 0}};  // 10
  s21_decimal value_2 = {{2, 0, 0, 0}};   // 2

  s21_decimal org_res = {{5, 0, 0, 0}};
  s21_decimal s21_res = {{0, 0, 0, 0}};

  int s21_out = s21_div(value_1, value_2, &s21_res);

  ck_assert_int_eq(SUCCESS, s21_out);
  ck_assert_int_eq(org_res.bits[0], s21_res.bits[0]);
  ck_assert_int_eq(org_res.bits[1], s21_res.bits[1]);
  ck_assert_int_eq(org_res.bits[2], s21_res.bits[2]);
  ck_assert_int_eq(org_res.bits[3], s21_res.bits[3]);
}
END_TEST

// Тест деления с остатком (7 / 3 = 2.(3))
START_TEST(s21_div_test_2) {
  s21_decimal value_1 = {{7, 0, 0, 0}};  // 7
  s21_decimal value_2 = {{3, 0, 0, 0}};  // 3

  s21_decimal org_res = {{2, 0, 0, 0}};  // Ожидаемый результат: 2 (целая часть)
  s21_decimal s21_res = {{0, 0, 0, 0}};

  int s21_out = s21_div(value_1, value_2, &s21_res);

  ck_assert_int_eq(SUCCESS, s21_out);
  ck_assert_int_eq(org_res.bits[0], s21_res.bits[0]);
  ck_assert_int_eq(org_res.bits[1], s21_res.bits[1]);
  ck_assert_int_eq(org_res.bits[2], s21_res.bits[2]);
  ck_assert_int_eq(org_res.bits[3], s21_res.bits[3]);
}
END_TEST

// Тест деления на ноль
START_TEST(s21_div_test_3) {
  s21_decimal value_1 = {{10, 0, 0, 0}};  // 10
  s21_decimal value_2 = {{0, 0, 0, 0}};   // 0

  s21_decimal org_res = {{0, 0, 0, 0}};
  s21_decimal s21_res = {{0, 0, 0, 0}};

  int s21_out = s21_div(value_1, value_2, &s21_res);

  ck_assert_int_eq(3, s21_out);
  ck_assert_int_eq(org_res.bits[0], s21_res.bits[0]);
  ck_assert_int_eq(org_res.bits[1], s21_res.bits[1]);
  ck_assert_int_eq(org_res.bits[2], s21_res.bits[2]);
  ck_assert_int_eq(org_res.bits[3], s21_res.bits[3]);
}
END_TEST

// Тест деления отрицательного числа на положительное (-10 / 2 = -5)
START_TEST(s21_div_test_4) {
  s21_decimal value_1 = {{10, 0, 0, 0x80000000}};  // -10
  s21_decimal value_2 = {{2, 0, 0, 0}};            // 2

  s21_decimal org_res = {{5, 0, 0, 0x80000000}};  // -5
  s21_decimal s21_res = {{0, 0, 0, 0}};

  int s21_out = s21_div(value_1, value_2, &s21_res);

  ck_assert_int_eq(SUCCESS, s21_out);
  ck_assert_int_eq(org_res.bits[0], s21_res.bits[0]);
  ck_assert_int_eq(org_res.bits[1], s21_res.bits[1]);
  ck_assert_int_eq(org_res.bits[2], s21_res.bits[2]);
  ck_assert_int_eq(org_res.bits[3], s21_res.bits[3]);
}
END_TEST

// Тест деления положительного числа на отрицательное (10 / -2 = -5)
START_TEST(s21_div_test_5) {
  s21_decimal value_1 = {{10, 0, 0, 0}};          // 10
  s21_decimal value_2 = {{2, 0, 0, 0x80000000}};  // -2

  s21_decimal org_res = {{5, 0, 0, 0x80000000}};  // -5
  s21_decimal s21_res = {{0, 0, 0, 0}};

  int s21_out = s21_div(value_1, value_2, &s21_res);

  ck_assert_int_eq(SUCCESS, s21_out);
  ck_assert_int_eq(org_res.bits[0], s21_res.bits[0]);
  ck_assert_int_eq(org_res.bits[1], s21_res.bits[1]);
  ck_assert_int_eq(org_res.bits[2], s21_res.bits[2]);
  ck_assert_int_eq(org_res.bits[3], s21_res.bits[3]);
}
END_TEST

// Тест деления отрицательного числа на отрицательное (-10 / -2 = 5)
START_TEST(s21_div_test_6) {
  s21_decimal value_1 = {{10, 0, 0, 0x80000000}};  // -10
  s21_decimal value_2 = {{2, 0, 0, 0x80000000}};   // -2

  s21_decimal org_res = {{5, 0, 0, 0x00000000}};  // 5 (положительное)
  s21_decimal s21_res = {{0, 0, 0, 0}};

  int s21_out = s21_div(value_1, value_2, &s21_res);

  ck_assert_int_eq(SUCCESS, s21_out);
  ck_assert_int_eq(org_res.bits[0], s21_res.bits[0]);
  ck_assert_int_eq(org_res.bits[1], s21_res.bits[1]);
  ck_assert_int_eq(org_res.bits[2], s21_res.bits[2]);
  ck_assert_int_eq(org_res.bits[3], s21_res.bits[3]);
}
END_TEST

// Тест деления чисел с разными масштабами (1.0 / 0.1 = 10.0)
START_TEST(s21_div_test_7) {
  s21_decimal value_1 = {{10, 0, 0, 0x00010000}};  // 1.0
  s21_decimal value_2 = {{1, 0, 0, 0x00010000}};   // 0.1

  s21_decimal org_res = {{10, 0, 0, 0x00000000}};  // 10.0
  s21_decimal s21_res = {{0, 0, 0, 0}};

  int s21_out = s21_div(value_1, value_2, &s21_res);

  ck_assert_int_eq(SUCCESS, s21_out);
  ck_assert_int_eq(org_res.bits[0], s21_res.bits[0]);
  ck_assert_int_eq(org_res.bits[1], s21_res.bits[1]);
  ck_assert_int_eq(org_res.bits[2], s21_res.bits[2]);
  ck_assert_int_eq(org_res.bits[3], s21_res.bits[3]);
}
END_TEST

// Тест деления самого на себя (42 / 42 = 1)
START_TEST(s21_div_test_8) {
  s21_decimal value_1 = {{42, 0, 0, 0}};
  s21_decimal value_2 = {{42, 0, 0, 0}};

  s21_decimal org_res = {{1, 0, 0, 0}};
  s21_decimal s21_res = {{0, 0, 0, 0}};

  int s21_out = s21_div(value_1, value_2, &s21_res);

  ck_assert_int_eq(SUCCESS, s21_out);
  ck_assert_int_eq(org_res.bits[0], s21_res.bits[0]);
  ck_assert_int_eq(org_res.bits[1], s21_res.bits[1]);
  ck_assert_int_eq(org_res.bits[2], s21_res.bits[2]);
  ck_assert_int_eq(org_res.bits[3], s21_res.bits[3]);
}
END_TEST
// Тест деления 123.45 / 0.12345
START_TEST(s21_div_test_9) {
  s21_decimal value_1 = {{12345, 0, 0, 0x00020000}};  // 123.45
  s21_decimal value_2 = {{12345, 0, 0, 0x00050000}};  // 0.12345

  s21_decimal org_res = {{1000, 0, 0, 0x00000000}};  // 1000 (масштаб 0)
  s21_decimal s21_res = {{0, 0, 0, 0}};

  int s21_out = s21_div(value_1, value_2, &s21_res);

  ck_assert_int_eq(SUCCESS, s21_out);
  ck_assert_int_eq(org_res.bits[0], s21_res.bits[0]);
  ck_assert_int_eq(org_res.bits[1], s21_res.bits[1]);
  ck_assert_int_eq(org_res.bits[2], s21_res.bits[2]);
  ck_assert_int_eq(org_res.bits[3], s21_res.bits[3]);
}
END_TEST
// Тест деления 0 / 1
// 0 / 1 = 0
START_TEST(s21_div_test_10) {
  s21_decimal value_1 = {{0, 0, 0, 0x00000000}};  // 0
  s21_decimal value_2 = {{1, 0, 0, 0x00000000}};  // 1

  s21_decimal org_res = {{0, 0, 0, 0x00000000}};  // 0
  s21_decimal s21_res = {{0, 0, 0, 0}};

  int s21_out = s21_div(value_1, value_2, &s21_res);

  ck_assert_int_eq(SUCCESS, s21_out);
  ck_assert_int_eq(org_res.bits[0], s21_res.bits[0]);
  ck_assert_int_eq(org_res.bits[1], s21_res.bits[1]);
  ck_assert_int_eq(org_res.bits[2], s21_res.bits[2]);
  ck_assert_int_eq(org_res.bits[3], s21_res.bits[3]);
}
END_TEST
// Тест: переполнение при умножении делимого
START_TEST(s21_div_test_11) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000}};
  s21_decimal value_2 = {{1, 0, 0, 0x00050000}};
  s21_decimal s21_res = {{0, 0, 0, 0}};

  int s21_out = s21_div(value_1, value_2, &s21_res);
  ck_assert_int_eq(1, s21_out);
}
END_TEST

Suite *suite_div() {
  Suite *suite = suite_create("\033[30;43m S21_DIV \033[0m");
  TCase *tcase = tcase_create("tcase_div");

  tcase_add_test(tcase, s21_div_test_1);
  tcase_add_test(tcase, s21_div_test_2);
  tcase_add_test(tcase, s21_div_test_3);
  tcase_add_test(tcase, s21_div_test_4);
  tcase_add_test(tcase, s21_div_test_5);
  tcase_add_test(tcase, s21_div_test_6);
  tcase_add_test(tcase, s21_div_test_7);
  tcase_add_test(tcase, s21_div_test_8);
  tcase_add_test(tcase, s21_div_test_9);
  tcase_add_test(tcase, s21_div_test_10);
  tcase_add_test(tcase, s21_div_test_11);
  suite_add_tcase(suite, tcase);
  return suite;
}