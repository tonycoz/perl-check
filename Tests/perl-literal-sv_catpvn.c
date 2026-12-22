#include "EXTERN.h"
#include "perl.h"

extern char buf[];
extern size_t buflen;

void foo(pTHX_ SV *sv) {
  sv_catpvn(sv, "Foo", 3);
  sv_catpvn(sv, "foo", sizeof("foo")-1);
  sv_catpvn(sv, buf, buflen);
  sv_catpvn(sv, "foo", 2);
  sv_catpvn(sv, "foo", 4);
  sv_catpvn(sv, WARN_ALLstring, WARNsize);
  sv_catpvs(sv, "foo");
}
