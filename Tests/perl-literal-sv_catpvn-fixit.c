#include "EXTERN.h"
#include "perl.h"

extern char buf[];
extern size_t buflen;

void foo(pTHX_ SV *sv) {
  sv_catpvs(sv, "Foo");
  sv_catpvs(sv, "foo");
  sv_catpvn(sv, buf, buflen);
  sv_catpvn(sv, "foo", 2);
  sv_catpvn(sv, "foo", 4);
  sv_catpvs(sv, WARN_ALLstring);
  sv_catpvs(sv, "foo");
}
