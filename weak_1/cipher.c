#include "cipher.h"



/// IN THIS FILE, IMPLEMENT EVERY FUNCTION THAT'S DECLARED IN cipher.h.

#define ALPHABET_SIZE 26
#define LOWER_A 'a'
#define LOWER_Z 'z'
#define UPPER_A 'A'
#define UPPER_Z 'Z'


// helper function for cipher
char helper_cipher(char s, int m)
{
  if (s >= LOWER_A && s <= LOWER_Z)
  {
    if (s + m > LOWER_Z)
    {
     s =(char)(s + m - ALPHABET_SIZE);
    }
    else
    {
      return (char)(s + m);
    }
  }

  else if (s >= UPPER_A && s <= UPPER_Z)
  {
    if (s + m > UPPER_Z)
    {
      s = (char)(s + m - ALPHABET_SIZE);
    }
    else
    {
      return (char)(s + m);
    }
  }

  return s;
}


// See full documentation in header file
void cipher (char s[], int k)
{
  int m = k;
  while (m < 0)
  {
    m += ALPHABET_SIZE;
  }

  m %= ALPHABET_SIZE;

  for (int i = 0; s[i] != '\0'; i++)
  {
    s[i] = helper_cipher(s[i], m);
  }

}

// See full documentation in header file
void decipher (char s[], int k)
{
  cipher (s, -k);
}

