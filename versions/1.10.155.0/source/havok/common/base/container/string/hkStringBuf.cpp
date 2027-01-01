#include "havok/common/base/container/string/hkstringbuf.h"

void hkStringBuf::prepend(const char *apString, int aiValue) {
    insert(0, apString, aiValue);
}
