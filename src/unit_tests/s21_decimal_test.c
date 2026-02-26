#include "s21_decimal_test.h"

void run_tests(void) {
  printf("\n\033[30;43m =====S21_DECIMAL_TESTS===== \033[0m\n");
  Suite *case_list[] = {suite_add(),
                        suite_sub(),
                        suite_mul(),
                        suite_div(),
                        suite_is_less(),
                        suite_is_greater(),
                        suite_is_greater_or_equal(),
                        suite_is_less_or_equal(),
                        suite_is_equal(),
                        suite_is_not_equal(),
                        suite_negate(),
                        suite_truncate(),
                        suite_round(),
                        suite_floor(),
                        suite_from_int_to_decimal(),
                        suite_from_decimal_to_int(),
                        suite_from_float_to_decimal(),
                        suite_from_decimal_to_float(),
                        NULL};

  for (Suite **test = case_list; *test != NULL; ++test) {
    printf("\n");
    SRunner *suite_runner = srunner_create(*test);
    srunner_run_all(suite_runner, CK_NORMAL);
    srunner_free(suite_runner);
  }
}

int main(void) {
  run_tests();
  return 0;
}