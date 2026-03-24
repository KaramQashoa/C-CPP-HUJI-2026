#include "tests.h"

#define K_1 3
#define K_2 2
#define K_3 (-1)
#define K_4 (-3)
#define K_5 29

//include
#include <string.h>


// See full documentation in header file
int test_cipher_non_cyclic_lower_case_positive_k (void)
{
  char in[] = "abc";
  char out[] = "def";
  cipher (in, K_1);
  return strcmp (in, out) != 0;
}

// See full documentation in header file
int test_cipher_cyclic_lower_case_special_char_positive_k (void)
{
  char in[] = "2 eye.exiting";
  char out[] = "2 gag.gzkvkpi";
  cipher (in, K_2);
  return strcmp (in, out) != 0;
}

// See full documentation in header file
int test_cipher_non_cyclic_lower_case_special_char_negative_k (void)
{
  char in[] = "lmn_nml";
  char out[] = "klm_mlk";
  cipher (in, K_3);
  return strcmp (in, out) != 0;
}
// See full documentation in header file

int test_cipher_cyclic_lower_case_negative_k (void)
{
  char in[] = "akb";
  char out[] = "xhy";
  cipher (in, K_4);
  return strcmp (in, out) != 0;
}

// See full documentation in header file
int test_cipher_cyclic_upper_case_positive_k (void)
{
  char in[] = "VWX";
  char out[] = "YZA";
  cipher (in, K_5);
  return strcmp (in, out) != 0;
}

// See full documentation in header file
int test_decipher_non_cyclic_lower_case_positive_k (void)
{
  char in[] = "def";
  char out[] = "abc";
  decipher (in, K_1);
  return strcmp (in, out) != 0;
}

// See full documentation in header file
int test_decipher_cyclic_lower_case_special_char_positive_k (void)
{
  char in[] = "2 gag.gzkvkpi";
  char out[] = "2 eye.exiting";
  decipher (in, K_2);
  return strcmp (in, out) != 0;
}

// See full documentation in header file
int test_decipher_non_cyclic_lower_case_special_char_negative_k (void)
{
  char in[] = "klm_mlk";
  char out[] = "lmn_nml";
  decipher (in, K_3);
  return strcmp (in, out) != 0;
}

// See full documentation in header file
int test_decipher_cyclic_lower_case_negative_k (void)
{
  char in[] = "xhy";
  char out[] = "akb";
  decipher (in, K_4);
  return strcmp (in, out) != 0;
}

// See full documentation in header file
int test_decipher_cyclic_upper_case_positive_k (void)
{
  char in[] = "YZA";
  char out[] = "VWX";
  decipher (in, K_5);
  return strcmp (in, out) != 0;
}
