#include "s21_decimal.h"

void print_decimal_bits(s21_decimal d) {
  for (int i = 3; i >= 0; --i) {
    for (int j = 31; j >= 0; j--) {
      printf("%d", (d.bits[i] >> j) & 1);
    }
    printf(" ");
  }
  printf("\n");
}

int s21_is_zero(s21_decimal d) {
  return d.bits[0] == 0 && d.bits[1] == 0 && d.bits[2] == 0;
}

int s21_get_scale(s21_decimal d) { return (d.bits[3] >> 16) & 0xFF; }

void s21_set_scale(s21_decimal *d, int scale) {
  unsigned int sign = d->bits[3] & 0x80000000u;
  d->bits[3] = sign | ((unsigned int)scale << 16);
}

int s21_get_sign(s21_decimal d) { return (d.bits[3] >> 31) & 1; }

void s21_set_sign(s21_decimal *d, int sign) {
  unsigned int scale = d->bits[3] & 0x00FF0000u;
  d->bits[3] = scale | ((unsigned int)sign << 31);
}

int s21_compare_96(const s21_decimal *a, const s21_decimal *b) {
  for (int i = 2; i >= 0; i--) {
    if (a->bits[i] > b->bits[i])
      return 1;
    if (a->bits[i] < b->bits[i])
      return -1;
  }
  return 0;
}

int s21_add_96(const s21_decimal *a, const s21_decimal *b, s21_decimal *res) {
  unsigned long long carry = 0;
  for (int i = 0; i < 3; i++) {
    unsigned long long cur =
        (unsigned long long)a->bits[i] + (unsigned long long)b->bits[i] + carry;

    res->bits[i] = (unsigned int)(cur & 0xFFFFFFFFULL);
    carry = cur >> 32;
  }

  int ret = 0;
  if (carry > 0)
    ret = 1;

  return ret;
}

void s21_sub_96(const s21_decimal *a, const s21_decimal *b, s21_decimal *res) {
  long long borrow = 0;
  for (int i = 0; i < 3; i++) {
    long long cur = (long long)a->bits[i] - (long long)b->bits[i] - borrow;

    if (cur < 0) {
      cur += (1LL << 32);
      borrow = 1;
    } else {
      borrow = 0;
    }

    res->bits[i] = (unsigned int)(cur & 0xFFFFFFFFu);
  }
}

void s21_add_one(s21_decimal *a) {
  s21_decimal one = {{1, 0, 0, 0}};
  unsigned long long remainder = 0;

  for (int i = 0; i < 2; ++i) {
    unsigned long long value = (unsigned long long)a->bits[i] +
                               (unsigned long long)one.bits[i] + remainder;

    a->bits[i] = (unsigned int)(value & 0xFFFFFFFFULL);
    remainder = value >> 32;
  }
}

void s21_div_96bit_by_10(s21_decimal *decimal) {
  unsigned long long remainder = 0;

  for (int i = 2; i >= 0; i--) {
    unsigned long long value =
        ((unsigned long long)remainder << 32) | decimal->bits[i];

    decimal->bits[i] = (unsigned int)(value / 10);
    remainder = value % 10;
  }

  if (remainder > 5) {
    s21_add_one(decimal);
  } else if (remainder == 5) {
    unsigned int last_digit = decimal->bits[0] % 10;
    if (last_digit % 2 == 1) {
      s21_add_one(decimal);
    }
  }
}

bool s21_mul_96bit_by_10(s21_decimal *decimal) {
  unsigned long long carry = 0;

  for (int i = 0; i < 3; i++) {
    unsigned long long cur =
        (unsigned long long)decimal->bits[i] * 10ULL + carry;

    decimal->bits[i] = (unsigned int)(cur & 0xFFFFFFFFULL);
    carry = cur >> 32;
  }

  bool ret = 0;
  if (carry > 0)
    ret = 1;

  return ret;
}

int s21_normalization(s21_decimal *value_1, s21_decimal *value_2, int scale1,
                      int scale2) {
  bool valid = 0;
  s21_decimal tmp = *value_1;
  while (scale1 < scale2 && !valid) {
    valid = s21_mul_96bit_by_10(&tmp);
    if (!valid)
      scale1++;
  }

  if (!valid)
    memcpy(value_1->bits, tmp.bits, sizeof(value_1->bits));

  while (scale1 < scale2) {
    s21_div_96bit_by_10(value_2);
    scale2--;
  }

  return scale2;
}

bool s21_get_bit(s21_decimal value, unsigned index) {
  int byte = index / 32;
  index %= 32;
  return (value.bits[byte]) & (1 << index);
}