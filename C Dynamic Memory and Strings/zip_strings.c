#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char *zipStrings(const char *s1, const char *s2) {
  // Takes two string parameters s1 and s2 of the same length
  // and returns a new heap allocated string that is the result of
  // "zipping" the two strings together.
  // e.g. zipStrings("abc", "xyz") -> "axbycz"
  size_t newsize = (((2 * strlen(s1)) + 1) * sizeof(char));
  char *p = malloc(newsize);

  int index  = 0;

  for (int i = 0; i < (strlen(s1) * 2) ; i++) {
    if (i == 0) {
      p[i] = s1[index];
    } else if ( (i % 2) != 0 ) {
      p[i] = s2[index];
      index++;
    } else if ((i % 2) == 0) {
      p[i] = s1[index];
    }
  }

  p[strlen(s1) * 2] = '\0';
  return p;
}


int main() {
  char s1[256];
  char s2[256];
  scanf("%s", s1);
  scanf("%s", s2);
  char *p = zipStrings(s1, s2);
  printf("%s\n", p);
  free(p);
}
