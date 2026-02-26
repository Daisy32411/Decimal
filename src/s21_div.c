#include <stdio.h>
#include <string.h>

#include "s21_decimal.h"

void s21_shift_left_96(s21_decimal *d) {
  unsigned carry = 0;
  for (int i = 0; i < 3; i++) {
    unsigned temp = d->bits[i];
    d->bits[i] = (temp << 1) | carry;
    carry = (temp >> 31) & 1;
  }
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  memset(result, 0, sizeof(s21_decimal));

  if (s21_is_zero(value_2)) {
    return 3;
  }

  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);
  int result_sign = sign1 ^ sign2;

  int scale1 = s21_get_scale(value_1);
  int scale2 = s21_get_scale(value_2);

  s21_decimal a = value_1;
  s21_decimal b = value_2;

  s21_set_sign(&a, 0);
  s21_set_sign(&b, 0);

  s21_set_scale(&a, 0);
  s21_set_scale(&b, 0);

  int target_scale = scale1 - scale2;

  if (target_scale < 0) {
    int n = -target_scale;
    for (int i = 0; i < n; i++) {
      if (s21_mul_96bit_by_10(&a)) {
        return 1; // Переполнение
      }
    }
    target_scale = 0;
  }

  s21_decimal quotient = {{0}};
  s21_decimal remainder = {{0}};

  for (int i = 0; i < 96; i++) {
    s21_shift_left_96(&remainder);

    unsigned top_bit = (a.bits[2] >> 31) & 1;
    remainder.bits[0] |= top_bit;

    s21_shift_left_96(&a);
    s21_shift_left_96(&quotient);

    if (s21_compare_96(&remainder, &b) >= 0) {
      s21_sub_96(&remainder, &b, &remainder);
      quotient.bits[0] |= 1;
    }
  }

  *result = quotient;
  s21_set_scale(result, target_scale);
  s21_set_sign(result, result_sign);

  return 0;
}