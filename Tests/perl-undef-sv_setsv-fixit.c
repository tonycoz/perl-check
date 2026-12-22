#include "EXTERN.h"
#include "perl.h"

void foo(pTHX_ SV *sv) {
  sv_set_undef(sv);
  sv_set_undef(sv);
}
