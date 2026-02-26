#include "s21_decimal.h"

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int ret = 0;

  for (int i = 0; i < 4; i++)
    result->bits[i] = 0;

  if (s21_is_zero(value_1) || s21_is_zero(value_2)) {
    return ret;
  }

  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);
  int scale1 = s21_get_scale(value_1);
  int scale2 = s21_get_scale(value_2);

  int sign_res = sign1 ^ sign2;
  int scale_res = scale1 + scale2;

  unsigned long long tmp[6] = {0};

  for (int i = 0; i < 3; i++) {
    if (value_1.bits[i] == 0)
      continue;

    for (int j = 0; j < 3; j++) {
      if (value_2.bits[j] == 0)
        continue;

      unsigned long long mul =
          (unsigned long long)value_1.bits[i] * value_2.bits[j];
      int idx = i + j;

      unsigned long long sum = tmp[idx] + mul;
      tmp[idx] = sum & 0xFFFFFFFF;

      unsigned long long carry = sum >> 32;

      for (int k = idx + 1; k < 6 && (carry > 0); k++) {
        sum = tmp[k] + carry;
        tmp[k] = sum & 0xFFFFFFFF;
        carry = sum >> 32;
      }
    }
  }

  int overflow = 0;
  for (int i = 3; i < 6; i++) {
    if (tmp[i] != 0) {
      overflow = 1;
      break;
    }
  }

  while (overflow && scale_res > 0) {
    unsigned long long remainder = 0;

    for (int i = 5; i >= 0; i--) {
      unsigned long long value = (remainder << 32) | tmp[i];
      tmp[i] = value / 10;
      remainder = value % 10;
    }
    scale_res--;

    overflow = 0;
    for (int i = 3; i < 6; i++) {
      if (tmp[i] != 0) {
        overflow = 1;
        break;
      }
    }
  }

  if (overflow) {
    ret = sign_res ? 2 : 1;
  } else if (scale_res > 28) {
    while (scale_res > 28) {
      unsigned long long remainder = 0;
      for (int i = 5; i >= 0; i--) {
        unsigned long long value = (remainder << 32) | tmp[i];
        tmp[i] = value / 10;
        remainder = value % 10;
      }
      scale_res--;
    }

    int is_zero = 1;
    for (int i = 0; i < 6; i++) {
      if (tmp[i] != 0) {
        is_zero = 0;
        break;
      }
    }
    if (is_zero) {
      for (int i = 0; i < 4; i++)
        result->bits[i] = 0;
      return 0;
    }
  }

  if (ret == 0) {
    result->bits[0] = (unsigned int)tmp[0];
    result->bits[1] = (unsigned int)tmp[1];
    result->bits[2] = (unsigned int)tmp[2];

    s21_set_sign(result, sign_res);
    s21_set_scale(result, scale_res);
  }

  return ret;
}