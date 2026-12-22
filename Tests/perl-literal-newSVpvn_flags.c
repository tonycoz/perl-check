#include "EXTERN.h"
#include "perl.h"

extern char buf[10];
extern size_t buflen;
extern SV *my_sv;

void foo(pTHX) {
  my_sv = newSVpvn_flags("Foo", 3, SVs_TEMP);
  my_sv = newSVpvn_flags("foo", sizeof("foo")-1, SVs_TEMP);
  my_sv = newSVpvn_flags(buf, buflen, SVs_TEMP);
  my_sv = newSVpvn_flags("foo", 2, SVs_TEMP);
  my_sv = newSVpvn_flags("foo", 4, SVs_TEMP);
  my_sv = newSVpvn_flags(WARN_ALLstring, WARNsize, SVs_TEMP);
  my_sv = newSVpvs_flags("foo", SVs_TEMP);
}
