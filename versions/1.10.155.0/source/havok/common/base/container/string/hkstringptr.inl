#pragma once
#include "havok/common/base/container/string/hkstring.h"

// The lowest bit of the pointer says whether the string belongs to this object.
inline const char *hkStringPtr::cString() const {
    return hkClearBits(m_stringAndFlag, OWNED_FLAG);
}

inline hkStringPtr::operator const char *() const {
    return hkClearBits(m_stringAndFlag, OWNED_FLAG);
}

// No string comes before all others.
inline int hkStringPtr::compareTo(const char *s) const {
    const char *str = cString();
    if (str) {
        if (s) {
            return hkString::strCmp(str, s);
        }
        return 1;
    }
    return s ? -1 : 0;
}

inline unsigned int hkStringPtr::operator==(const char *cptr) const {
    return compareTo(cptr) == 0;
}

inline unsigned int hkStringPtr::operator!=(const char *cptr) const {
    return compareTo(cptr) != 0;
}
