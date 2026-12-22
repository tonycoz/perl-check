#include "EXTERN.h"
#include "perl.h"

extern char buf[];

void foo(pTHX_ SV *sv) {
  sv_setpv(sv, buf);
  sv_setpv(sv, NULL);
  sv_setpv(sv, 0);
  sv_setpv(sv, "Hello");
  sv_set_undef(sv);
}
