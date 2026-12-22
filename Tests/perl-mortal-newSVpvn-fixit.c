#include "EXTERN.h"
#include "perl.h"

extern SV *my_sv;
extern char buf[];
extern size_t buflen;

void foo(pTHX) {
  my_sv = newSVpvn_flags(buf, buflen, SVs_TEMP);
}
