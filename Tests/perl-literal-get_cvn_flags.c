#include "EXTERN.h"
#include "perl.h"

extern CV *my_cv;
extern char buf[];
extern size_t buflen;

void foo(pTHX) {
  my_cv = get_cvn_flags("func", 4, 0);
  my_cv = get_cvn_flags("func", sizeof("func")-1, 0);
  my_cv = get_cvn_flags(buf, buflen, GV_ADD);
  my_cv = get_cvn_flags("func", 3, GV_ADD);
  my_cv = get_cvn_flags("func", 5, GV_ADD);
  my_cv = get_cvs("bar", 0);
}
