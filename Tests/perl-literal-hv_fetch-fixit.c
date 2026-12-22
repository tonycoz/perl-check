#include "EXTERN.h"
#include "perl.h"

extern char buf[];
extern size_t buflen;

void foo(pTHX_ HV *hv) {
  SV **svp;
  svp = hv_fetch(hv, "Foo", 3, 0);
  svp = hv_fetch(hv, "foo", sizeof("foo")-1, 0);
  svp = hv_fetch(hv, buf, buflen, 1);
  svp = hv_fetch(hv, "foo", 2, 0);
  svp = hv_fetch(hv, "foo", 4, 0);
  svp = hv_fetch(hv, WARN_ALLstring, WARNsize, 0);
  svp = hv_fetchs(hv, "foo", 1);
}
