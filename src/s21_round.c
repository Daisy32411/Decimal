#include "s21_decimal.h"

int s21_round(s21_decimal value, s21_decimal *result) {
  int ret = 0;
  if (result) {
    result->bits[0] = value.bits[0];
    result->bits[1] = value.bits[1];
    result->bits[2] = value.bits[2];
    result->bits[3] = value.bits[3];

    int sign = s21_get_sign(value);
    int scale = s21_get_scale(value);

    for (int i = 0; i < scale; ++i)
      s21_div_96bit_by_10(result);

    s21_set_scale(result, 0);
    s21_set_sign(result, sign);
  } else
    ret = 1;

  return ret;
}