#include "s21_decimal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  for (int i = 0; i < 4; i++)
    result->bits[i] = 0;

  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);
  int scale1 = s21_get_scale(value_1);
  int scale2 = s21_get_scale(value_2);

  int scale_res;
  if (scale1 < scale2)
    scale_res = s21_normalization(&value_1, &value_2, scale1, scale2);
  else
    scale_res = s21_normalization(&value_2, &value_1, scale2, scale1);

  s21_set_scale(result, scale_res);

  int ret = 0;

  if (sign1 == sign2) {
    int overflow = s21_add_96(&value_1, &value_2, result);
    if (overflow) {
      if (sign1 == 1)
        ret = 2;
      else
        ret = 1;
    } else
      s21_set_sign(result, sign1);
  } else {
    int cmp = s21_compare_96(&value_1, &value_2);

    if (cmp != 0) {
      if (cmp > 0) {
        s21_sub_96(&value_1, &value_2, result);
        s21_set_sign(result, sign1);
      } else {
        s21_sub_96(&value_2, &value_1, result);
        s21_set_sign(result, sign2);
      }
    }
  }
  return ret;
}