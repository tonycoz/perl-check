#include "EXTERN.h"
#include "perl.h"

extern char buf[10];
extern size_t buflen;
extern SV *my_sv;

void foo(pTHX) {
  my_sv = newSVpvn("Foo", 3);
  my_sv = newSVpvn("foo", sizeof("foo")-1);
  my_sv = newSVpvn(buf, buflen);
  my_sv = newSVpvn("foo", 2);
  my_sv = newSVpvn("foo", 4);
  my_sv = newSVpvn(WARN_ALLstring, WARNsize);
  my_sv = newSVpvs("foo");
}
