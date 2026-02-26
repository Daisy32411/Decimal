#include "s21_decimal.h"

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int ret = 0, res = 0, sign = 0;
  if (!s21_is_zero(src)) {
    sign = s21_get_sign(src);
    s21_truncate(src, &src);
    if (src.bits[1] == 0 && src.bits[2] == 0) {
      for (int i = 0; i < 32; ++i)
        if (s21_get_bit(src, i))
          res += pow(2, i);
    } else
      ret = 1;
  }
  if (ret == 0) {
    *dst = res;
    if (sign)
      *dst *= -1;
  }
  return ret;
}