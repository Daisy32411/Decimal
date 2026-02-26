#include "s21_decimal.h"

int s21_negate(s21_decimal value, s21_decimal *result) {
  int ret = 0;
  if (result) {
    for (int i = 0; i < 4; i++) {
      result->bits[i] = value.bits[i];
    }

    int current_sign = s21_get_sign(value);
    s21_set_sign(result, !current_sign);
  } else {
    ret = 1;
  }

  return ret;
}