#include "EXTERN.h"
#include "perl.h"

void foo(pTHX_ SV *sv) {
  sv_setsv(sv, &PL_sv_undef);
  sv_set_undef(sv);
}
