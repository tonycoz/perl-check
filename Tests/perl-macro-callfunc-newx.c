#define DEBUGGING
#include "EXTERN.h"
#include "perl.h"

/* based on real code */
Size_t xvariant_under_utf8_count(const U8 *s, const U8 *e);

U8 *
f(U8 *src, size_t plen) {
  U8 *dst;
  Newx(dst, plen + xvariant_under_utf8_count(src, src+plen)+1, U8);
  return dst;
}
