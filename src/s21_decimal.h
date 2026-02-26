#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

typedef struct {
  unsigned bits[4];
} s21_decimal;

#define DECIMAL_MAX                                                            \
  (s21_decimal) {                                                              \
    { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0 }                                \
  }
#define DECIMAL_MIN                                                            \
  (s21_decimal) {                                                              \
    { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000 }                         \
  }

#define MAX_FLOAT 79228162514264337593543950335.f
#define MIN_FLOAT 1.e-28

void print_decimal_bits(s21_decimal d);
int s21_is_zero(s21_decimal d);
int s21_get_scale(s21_decimal d);
void s21_set_scale(s21_decimal *d, int scale);
int s21_get_sign(s21_decimal d);
void s21_set_sign(s21_decimal *d, int sign);
int s21_compare_96(const s21_decimal *a, const s21_decimal *b);
int s21_add_96(const s21_decimal *a, const s21_decimal *b, s21_decimal *res);
void s21_sub_96(const s21_decimal *a, const s21_decimal *b, s21_decimal *res);
void s21_add_one(s21_decimal *a);
void s21_div_96bit_by_10(s21_decimal *decimal);
bool s21_mul_96bit_by_10(s21_decimal *decimal);
int s21_normalization(s21_decimal *value_1, s21_decimal *value_2, int scale1,
                      int scale2);
bool s21_get_bit(s21_decimal value, unsigned index);

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_is_less(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater(s21_decimal value_1, s21_decimal value_2);
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_not_equal(s21_decimal, s21_decimal);
int s21_negate(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_floor(s21_decimal value, s21_decimal *result);
int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

#endif // S21_DECIMAL_H

/*
run:
gcc ./s21_decimal.c ./s21_add.c ./s21_mul.c ./s21_sub.c ./s21_is_less.c
./s21_is_greater.c ./s21_is_less_or_equal.c ./s21_is_greater_or_equal.c
./s21_is_equal.c ./s21_is_not_equal.c ./unit_tests/s21_decimal_test.c
./unit_tests/s21_add_test.c ./unit_tests/s21_sub_test.c
./unit_tests/s21_mul_test.c ./unit_tests/s21_is_less_test.c
./unit_tests/s21_is_greater_test.c ./unit_tests/s21_is_less_or_equal_test.c
./unit_tests/s21_is_greater_or_equal_test.c ./unit_tests/s21_is_equal_test.c
./unit_tests/s21_is_not_equal_test.c -lcheck -lsubunit -pthread -lrt -lm -o test

*/