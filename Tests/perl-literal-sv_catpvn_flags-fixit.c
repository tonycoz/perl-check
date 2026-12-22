#include "EXTERN.h"
#include "perl.h"

extern char buf[];
extern size_t buflen;

void foo(pTHX_ SV *sv) {
  sv_catpvs_flags(sv, "Foo", SV_CATBYTES);
  sv_catpvs_flags(sv, "foo", SV_CATBYTES);
  sv_catpvn_flags(sv, buf, buflen, SV_CATBYTES);
  sv_catpvn_flags(sv, "foo", 2, SV_CATBYTES);
  sv_catpvn_flags(sv, "foo", 4, SV_CATBYTES);
  sv_catpvs_flags(sv, WARN_ALLstring, SV_CATBYTES);
  sv_catpvs_flags(sv, "foo", SV_CATBYTES);
}
