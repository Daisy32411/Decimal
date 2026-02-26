#include "s21_decimal.h"

int s21_is_greater(s21_decimal value_1, s21_decimal value_2) {
  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);

  if (sign1 != sign2) {
    return sign2;
  }

  int scale1 = s21_get_scale(value_1);
  int scale2 = s21_get_scale(value_2);

  if (scale1 == scale2) {
    int cmp = s21_compare_96(&value_1, &value_2);
    if (sign1 == 0) {
      return (cmp == 1);
    } else {
      return (cmp == -1);
    }
  }

  s21_decimal v1 = value_1;
  s21_decimal v2 = value_2;

  if (scale1 > scale2) {
    int diff = scale1 - scale2;
    for (int i = 0; i < diff; i++) {
      s21_div_96bit_by_10(&v1);
    }
  } else if (scale2 > scale1) {
    int diff = scale2 - scale1;
    for (int i = 0; i < diff; i++) {
      s21_div_96bit_by_10(&v2);
    }
  }

  int cmp = s21_compare_96(&v1, &v2);

  if (sign1 == 0) {
    return (cmp == 1);
  } else {
    return (cmp == -1);
  }
}