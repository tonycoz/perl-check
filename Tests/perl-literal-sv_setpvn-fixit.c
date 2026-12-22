#include "EXTERN.h"
#include "perl.h"

extern char buf[10];
extern size_t buflen;

void foo(pTHX_ SV *sv) {
  sv_setpvs(sv, "Foo");
  sv_setpvs(sv, "foo");
  sv_setpvn(sv, buf, buflen);
  sv_setpvn(sv, "foo", 2);
  sv_setpvn(sv, "foo", 4);
  sv_setpvs(sv, WARN_ALLstring);
  sv_setpvs(sv, "foo");
}
