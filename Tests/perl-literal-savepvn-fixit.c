#include "EXTERN.h"
#include "perl.h"

extern char *p;
extern char buf[];
extern size_t buflen;

void foo(pTHX) {
  p = savepvs("Foo");
  p = savepvs("foo");
  p = savepvn(buf, buflen);
  p = savepvn("foo", 2);
  p = savepvn("foo", 4);
  p = savepvs(WARN_ALLstring);
  p = savepvs("foo");
}
