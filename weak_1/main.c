#include "cipher.h"
#include "tests.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024
#define BASE_TEN 10
#define TEST_ARGS 2
#define CIPHER_ARGS 5


// your code goes here


int run_all_tests(void)
{
  if (test_cipher_non_cyclic_lower_case_positive_k() != 0 ||
        test_cipher_cyclic_lower_case_special_char_positive_k() != 0 ||
        test_cipher_non_cyclic_lower_case_special_char_negative_k() != 0 ||
        test_cipher_cyclic_lower_case_negative_k() != 0 ||
        test_cipher_cyclic_upper_case_positive_k() != 0 ||
        test_decipher_non_cyclic_lower_case_positive_k() != 0 ||
        test_decipher_cyclic_lower_case_special_char_positive_k() != 0 ||
        test_decipher_non_cyclic_lower_case_special_char_negative_k() != 0 ||
        test_decipher_cyclic_lower_case_negative_k() != 0 ||
        test_decipher_cyclic_upper_case_positive_k() != 0){
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

void run_cipher(const char *argv , char line[], int m, FILE *f_input, FILE *f_output)
{
  while (fgets(line,MAX_LINE,f_input)) {
    if (strcmp (argv, "cipher") == 0) {
      cipher(line ,m);
    } else {
      decipher(line ,m);
    }
    fputs(line, f_output);
  }
}

int main (int argc, char *argv[]) {
  if (argc == TEST_ARGS) {
    if (strcmp(argv[1], "test") == 0) {
      if (run_all_tests() != 0) {
        return EXIT_FAILURE;
      }
      return EXIT_SUCCESS;
    }
    fprintf(stderr, "Usage: cipher test\n");
    return EXIT_FAILURE;

  }else if (argc == CIPHER_ARGS) {
    if (strcmp(argv[1], "cipher") != 0 && strcmp(argv[1], "decipher") != 0) {
      fprintf(stderr, "The given command is invalid.\n");
      return EXIT_FAILURE;
    }

    char *endptr;
    int m = (int) strtol(argv[2], &endptr, BASE_TEN);
    if (*endptr != '\0') {
      fprintf(stderr, "The given shift value is invalid.\n");
      return EXIT_FAILURE;
    }

    FILE *f_input = fopen (argv[3], "r");
    if (f_input == NULL) {
      fprintf(stderr, "The given file is invalid.\n");
      return EXIT_FAILURE;
    }

    FILE *f_output = fopen (argv[4], "w");
    if (f_output == NULL) {
      fprintf(stderr, "The given file is invalid.\n");
      fclose(f_input);
      return EXIT_FAILURE;
    }

    char line[MAX_LINE] = {0};
    run_cipher(argv[1] , line, m, f_input, f_output);

    fclose(f_input);
    fclose(f_output);

  } else {
    fprintf(stderr, "The program receives 1 or 4 arguments only.\n");
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
