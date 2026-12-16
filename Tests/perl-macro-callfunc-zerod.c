#define DEBUGGING
#include "EXTERN.h"
#include "perl.h"

extern void *p;

void *
f(SV *sv, const char *a, char *b) {
  p = ZeroD(b, strlen(a), char);
  return ZeroD(SvPVX(sv), 10, char);
}
