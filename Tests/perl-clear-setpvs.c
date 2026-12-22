#include "EXTERN.h"
#include "perl.h"

void foo(pTHX_ SV *sv) {
  sv_setpvs(sv, "");
}
