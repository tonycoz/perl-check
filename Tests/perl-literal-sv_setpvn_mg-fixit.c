#include "EXTERN.h"
#include "perl.h"

extern char buf[10];
extern size_t buflen;

void foo(pTHX_ SV *sv) {
  sv_setpvs_mg(sv, "Foo");
  sv_setpvs_mg(sv, "foo");
  sv_setpvn_mg(sv, buf, buflen);
  sv_setpvn_mg(sv, "foo", 2);
  sv_setpvn_mg(sv, "foo", 4);
  sv_setpvs_mg(sv, WARN_ALLstring);
  sv_setpvs_mg(sv, "foo");
}
