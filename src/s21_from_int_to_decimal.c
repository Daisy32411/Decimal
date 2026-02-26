#include "s21_decimal.h"

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  int ret = 0;
  s21_decimal res = {0};
  if (src) {
    if (src < 0) {
      s21_set_sign(&res, 1);
      src *= -1;
    }
    res.bits[0] = src;
  }

  *dst = res;

  return ret;
}