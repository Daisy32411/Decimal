#include "s21_decimal.h"

int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
  return (s21_compare_96(&value_1, &value_2) == 0 &&
          s21_get_sign(value_1) == s21_get_sign(value_2) &&
          s21_get_scale(value_1) == s21_get_scale(value_2));
}