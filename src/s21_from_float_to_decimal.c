#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "s21_decimal.h"

static int count_decimal_digits(unsigned long long n) {
  if (n == 0)
    return 1;
  int count = 0;
  while (n > 0) {
    n /= 10;
    count++;
  }
  return count;
}

static int multiply_by_10_96(unsigned int bits[3]) {
  unsigned long long carry = 0;
  for (int i = 0; i < 3; i++) {
    unsigned long long cur = (unsigned long long)bits[i] * 10ULL + carry;
    bits[i] = (unsigned int)(cur & 0xFFFFFFFFULL);
    carry = cur >> 32;
  }
  return carry > 0;
}

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  int res = 0;
  memset(dst, 0, sizeof(s21_decimal));

  if (src == 0.0f) {
    union {
      float f;
      unsigned int u;
    } fu;
    fu.f = src;
    int sign = (fu.u >> 31) & 1;
    s21_set_sign(dst, sign);
    s21_set_scale(dst, 0);
    return 0;
  }

  if (isnan(src) || isinf(src)) {
    return 1;
  }

  float abs_src = fabsf(src);

  if (abs_src > MAX_FLOAT) {
    return 1;
  }

  if (abs_src < MIN_FLOAT) {
    return 1;
  }

  char buffer[100];
  int written = snprintf(buffer, sizeof(buffer), "%.9e", abs_src);
  if (written <= 0 || written >= (int)sizeof(buffer)) {
    return 1;
  }

  char mantissa[50] = {0};
  int exponent = 0;
  sscanf(buffer, "%[^e]e%d", mantissa, &exponent);

  char *dot_pos = strchr(mantissa, '.');
  int mantissa_len = strlen(mantissa);
  int scale = 0;

  if (dot_pos) {
    scale = mantissa_len - (dot_pos - mantissa) - 1;
    memmove(dot_pos, dot_pos + 1, scale + 1);
    mantissa_len--;
  }

  int start = 0;
  while (mantissa[start] == '0') {
    start++;
  }

  if (start > 0) {
    memmove(mantissa, mantissa + start, mantissa_len - start + 1);
    mantissa_len -= start;
  }

  while (mantissa_len > 0 && mantissa[mantissa_len - 1] == '0') {
    mantissa[mantissa_len - 1] = '\0';
    mantissa_len--;
  }

  if (mantissa_len == 0) {
    union {
      float f;
      unsigned int u;
    } fu;
    fu.f = src;
    int sign = (fu.u >> 31) & 1;
    s21_set_sign(dst, sign);
    s21_set_scale(dst, 0);
    return 0;
  }

  int total_scale = mantissa_len - 1 - exponent;

  unsigned long long int_value = 0;
  for (int i = 0; i < mantissa_len; i++) {
    int_value = int_value * 10 + (mantissa[i] - '0');
  }

  if (mantissa_len > 7) {
    int reduce_by = mantissa_len - 7;

    for (int i = 0; i < reduce_by; i++) {
      int last_digit = int_value % 10;
      int_value /= 10;
      total_scale--;

      if (last_digit > 5) {
        int_value++;
      } else if (last_digit == 5) {
        int has_more_digits = 0;
        unsigned long long temp = int_value;
        while (temp > 0) {
          if (temp % 10 != 0) {
            has_more_digits = 1;
            break;
          }
          temp /= 10;
        }

        if (has_more_digits) {
          int_value++;
        } else if (int_value % 2 == 1) {
          int_value++;
        }
      }
    }

    int new_digits = count_decimal_digits(int_value);
    if (new_digits > 7) {
      int_value /= 10;
      total_scale++;
    }
  }

  while (total_scale > 0 && int_value % 10 == 0) {
    int_value /= 10;
    total_scale--;
  }

  if (total_scale > 28) {
    while (total_scale > 28 && int_value > 0) {
      int last_digit = int_value % 10;
      int_value /= 10;
      total_scale--;

      if (last_digit >= 5) {
        int_value++;
      }
    }
  }

  if (total_scale < 0) {
    unsigned int int_bits[3] = {0, 0, 0};
    int_bits[0] = (unsigned int)(int_value & 0xFFFFFFFF);
    int_bits[1] = (unsigned int)((int_value >> 32) & 0xFFFFFFFF);

    int mul_by = -total_scale;
    for (int i = 0; i < mul_by; i++) {
      if (multiply_by_10_96(int_bits)) {
        return 1;
      }
    }

    dst->bits[0] = int_bits[0];
    dst->bits[1] = int_bits[1];
    dst->bits[2] = int_bits[2];

    s21_set_scale(dst, 0);
    s21_set_sign(dst, (src < 0) ? 1 : 0);
    return 0;
  }

  if (int_value == 0 || total_scale > 28) {
    return 1;
  }

  if (total_scale == 0) {
    const char *max_decimal_str = "79228162514264337593543950335";
    char int_value_str[30];
    snprintf(int_value_str, sizeof(int_value_str), "%llu", int_value);

    if (strlen(int_value_str) > strlen(max_decimal_str)) {
      return 1;
    } else if (strlen(int_value_str) == strlen(max_decimal_str)) {
      if (strcmp(int_value_str, max_decimal_str) > 0) {
        return 1;
      }
    }
  }

  dst->bits[0] = (unsigned int)(int_value & 0xFFFFFFFF);
  dst->bits[1] = (unsigned int)((int_value >> 32) & 0xFFFFFFFF);
  dst->bits[2] = 0;

  s21_set_scale(dst, total_scale);
  s21_set_sign(dst, (src < 0) ? 1 : 0);

  return res;
}