#include "EXTERN.h"
#include "perl.h"

extern char buf[10];
extern size_t buflen;

void foo(pTHX_ SV *sv) {
  sv_setpvn_mg(sv, "Foo", 3);
  sv_setpvn_mg(sv, "foo", sizeof("foo")-1);
  sv_setpvn_mg(sv, buf, buflen);
  sv_setpvn_mg(sv, "foo", 2);
  sv_setpvn_mg(sv, "foo", 4);
  sv_setpvn_mg(sv, WARN_ALLstring, WARNsize);
  sv_setpvs_mg(sv, "foo");
}
