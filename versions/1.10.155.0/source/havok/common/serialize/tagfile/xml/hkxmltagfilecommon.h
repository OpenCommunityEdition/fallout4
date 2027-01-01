#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkContainerHeapAllocator;

namespace hkXmlTagfile {

struct Header {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Header);
    bool supportsPredicates() const { return m_version >= 2; }
    int m_version;
    hkStringPtr m_sdkVersion;
    int m_maxpredicate;
    hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
};

}  // namespace hkXmlTagfile
