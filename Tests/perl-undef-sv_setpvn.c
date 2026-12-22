#include "EXTERN.h"
#include "perl.h"

extern char buf[];
extern size_t buflen;

void foo(pTHX_ SV *sv) {
  sv_setpvn(sv, buf, buflen);
  sv_setpvn(sv, NULL, 0);
  sv_setpvn(sv, 0, 0);
  sv_setpvn(sv, "Hello", 5);
  sv_set_undef(sv);
}
