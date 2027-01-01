#pragma once
#include <string.h>
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal {

inline void hkss_memoryZero(void * destination, unsigned __int64 size) { memset(destination, 0, size); }
inline void hkss_memoryCopy(char * __restrict destination, const char * __restrict source, unsigned __int64 size) { memcpy(destination, source, size); }
inline unsigned __int64 hkss_stringLength(const char * string) { return strlen(string); }

inline void hkss_objectCopy(HksObject * __restrict destination, const HksObject * __restrict source, unsigned __int64 count) {
    for (unsigned __int64 i = 0; i < count; ++i)
        destination[i] = source[i];
}

inline int hkss_stringCompare(const char * a, const char * b) { return strcmp(a, b); }

}  // namespace hkbInternal
