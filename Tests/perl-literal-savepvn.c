#include "EXTERN.h"
#include "perl.h"

extern char *p;
extern char buf[];
extern size_t buflen;

void foo(pTHX) {
  p = savepvn("Foo", 3);
  p = savepvn("foo", sizeof("foo")-1);
  p = savepvn(buf, buflen);
  p = savepvn("foo", 2);
  p = savepvn("foo", 4);
  p = savepvn(WARN_ALLstring, WARNsize);
  p = savepvs("foo");
}
