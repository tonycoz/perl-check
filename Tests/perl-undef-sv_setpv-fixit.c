#include "EXTERN.h"
#include "perl.h"

extern char buf[];

void foo(pTHX_ SV *sv) {
  sv_setpv(sv, buf);
  sv_set_undef(sv);
  sv_set_undef(sv);
  sv_setpv(sv, "Hello");
  sv_set_undef(sv);
}
