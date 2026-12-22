#include "EXTERN.h"
#include "perl.h"

extern SV *my_sv;
extern char *some_str;
extern size_t some_len;

void foo(pTHX) {
  my_sv = newSVpv(some_str, 0);
  my_sv = newSVpv(some_str, 1);
  my_sv = newSVpvn(some_str, some_len);
  my_sv = newSVpvn("abc", some_len);
  my_sv = newSVpvn(some_str, strlen(some_str));
}
