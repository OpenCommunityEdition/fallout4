#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkContainerHeapAllocator;

namespace hkBinaryTagfile {

enum TagType {
    TAG_EOF = -1,
    TAG_NONE,
    TAG_FILE_INFO,
    TAG_METADATA,
    TAG_OBJECT,
    TAG_OBJECT_REMEMBER,
    TAG_OBJECT_BACKREF,
    TAG_OBJECT_NULL,
    TAG_FILE_END,
};

struct Header {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Header);
    bool supportsPredicates() const { return m_version >= 5; }
    unsigned int m_magic1;
    unsigned int m_magic2;
    int m_fileInfo;
    int m_version;
    hkStringPtr m_sdk;
    unsigned short m_numPredicates;
    unsigned short m_maxpredicate;
    hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
};

}  // namespace hkBinaryTagfile
