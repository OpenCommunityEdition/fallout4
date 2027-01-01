#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/common/base/container/array/hkarray.h"

struct hkContainerHeapAllocator;

namespace hkXmlTagfile {

struct Header {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    bool supportsPredicates() const;
    int m_version;  // 0x0
    hkStringPtr m_sdkVersion;  // 0x8
    int m_maxpredicate;  // 0x10
    hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;  // 0x18
};

}  // namespace hkXmlTagfile
