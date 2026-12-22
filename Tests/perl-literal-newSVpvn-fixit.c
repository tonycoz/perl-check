#include "EXTERN.h"
#include "perl.h"

extern char buf[10];
extern size_t buflen;
extern SV *my_sv;

void foo(pTHX) {
  my_sv = newSVpvs("Foo");
  my_sv = newSVpvs("foo");
  my_sv = newSVpvn(buf, buflen);
  my_sv = newSVpvn("foo", 2);
  my_sv = newSVpvn("foo", 4);
  my_sv = newSVpvs(WARN_ALLstring);
  my_sv = newSVpvs("foo");
}
