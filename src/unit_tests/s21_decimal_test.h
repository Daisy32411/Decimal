#ifndef S21_DECIMAL_TEST_H
#define S21_DECIMAL_TEST_H

#include <check.h>
#include <limits.h>
#include <stdio.h>

#include "../s21_decimal.h"

#define SUCCESS 0
#define FALSE 0
#define TRUE 1

Suite *suite_add();
Suite *suite_sub();
Suite *suite_mul();
Suite *suite_div();
Suite *suite_is_less();
Suite *suite_is_greater();
Suite *suite_is_greater_or_equal();
Suite *suite_is_less_or_equal();
Suite *suite_is_equal();
Suite *suite_is_not_equal();
Suite *suite_negate();
Suite *suite_truncate();
Suite *suite_round();
Suite *suite_floor();
Suite *suite_from_int_to_decimal();
Suite *suite_from_decimal_to_int();
Suite *suite_from_float_to_decimal();
Suite *suite_from_decimal_to_float();

#endif  // S21_DECIMAL_TEST_H