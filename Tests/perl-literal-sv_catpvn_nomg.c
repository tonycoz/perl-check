#include "EXTERN.h"
#include "perl.h"

extern char buf[];
extern size_t buflen;

void foo(pTHX_ SV *sv) {
  sv_catpvn_nomg(sv, "Foo", 3);
  sv_catpvn_nomg(sv, "foo", sizeof("foo")-1);
  sv_catpvn_nomg(sv, buf, buflen);
  sv_catpvn_nomg(sv, "foo", 2);
  sv_catpvn_nomg(sv, "foo", 4);
  sv_catpvn_nomg(sv, WARN_ALLstring, WARNsize);
  sv_catpvs_nomg(sv, "foo");
}
