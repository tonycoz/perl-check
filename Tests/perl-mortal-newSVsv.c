#include "EXTERN.h"
#include "perl.h"

extern SV *my_sv;

void foo(pTHX_ SV *sv) {
  my_sv = sv_2mortal(newSVsv(sv));
}
