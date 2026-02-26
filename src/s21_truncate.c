#include "s21_decimal.h"

void s21_div_96bit_by_10_truncate(s21_decimal *decimal) {
  unsigned long long remainder = 0;

  for (int i = 2; i >= 0; i--) {
    unsigned long long value =
        ((unsigned long long)remainder << 32) | decimal->bits[i];

    decimal->bits[i] = (unsigned int)(value / 10);
    remainder = value % 10;
  }
}

int s21_truncate(s21_decimal value, s21_decimal *result) {
  int ret = 0;
  if (result) {
    result->bits[0] = value.bits[0];
    result->bits[1] = value.bits[1];
    result->bits[2] = value.bits[2];
    result->bits[3] = value.bits[3];

    int scale = s21_get_scale(value);
    int sign = s21_get_sign(value);

    for (int i = 0; i < scale; ++i)
      s21_div_96bit_by_10_truncate(result);

    s21_set_sign(result, sign);
    s21_set_scale(result, 0);
  } else
    ret = 1;

  return ret;
}