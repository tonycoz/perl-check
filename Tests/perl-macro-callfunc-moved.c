/* I want assertions, so assert handlers are expanded for SvPVX.
   But I don't want to trigger on the assertion handler function,
   which should have an implementation reserved name.
 */
#define DEBUGGING
#include "EXTERN.h"
#include "perl.h"

void *
f(SV *sv, const char *a, char *b, void **p) {
  *p = MoveD(a, b, strlen(a), char);
  return MoveD(SvPVX(sv), b, 10, char);
}
