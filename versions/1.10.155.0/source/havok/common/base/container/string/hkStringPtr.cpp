#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"

void assign(const char **, const char *, int);

hkStringPtr::hkStringPtr() : m_stringAndFlag(0) {}

hkStringPtr::hkStringPtr(const char *a, int count) : m_stringAndFlag(0) {
    assign(&m_stringAndFlag, a, count);
}

hkStringPtr::hkStringPtr(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) {}

hkStringPtr::~hkStringPtr() {
    assign(&m_stringAndFlag, 0, -1);
}

hkStringPtr &hkStringPtr::operator=(const char *a) {
    assign(&m_stringAndFlag, a, -1);
    return *this;
}
