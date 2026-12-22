#include "EXTERN.h"
#include "perl.h"

extern char buf[];
extern size_t buflen;

void foo(pTHX_ SV *sv) {
  sv_catpvs_nomg(sv, "Foo");
  sv_catpvs_nomg(sv, "foo");
  sv_catpvn_nomg(sv, buf, buflen);
  sv_catpvn_nomg(sv, "foo", 2);
  sv_catpvn_nomg(sv, "foo", 4);
  sv_catpvs_nomg(sv, WARN_ALLstring);
  sv_catpvs_nomg(sv, "foo");
}
