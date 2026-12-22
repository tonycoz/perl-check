#include "EXTERN.h"
#include "perl.h"

extern char buf[10];
extern size_t buflen;

void foo(pTHX_ SV *sv) {
  sv_setpvn(sv, "Foo", 3);
  sv_setpvn(sv, "foo", sizeof("foo")-1);
  sv_setpvn(sv, buf, buflen);
  sv_setpvn(sv, "foo", 2);
  sv_setpvn(sv, "foo", 4);
  sv_setpvn(sv, WARN_ALLstring, WARNsize);
  sv_setpvs(sv, "foo");
}
