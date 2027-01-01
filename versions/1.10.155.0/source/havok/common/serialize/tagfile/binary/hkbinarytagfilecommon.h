#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/common/base/container/array/hkarray.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    bool supportsPredicates() const;
    unsigned int m_magic1;  // 0x0
    unsigned int m_magic2;  // 0x4
    int m_fileInfo;  // 0x8
    int m_version;  // 0xc
    hkStringPtr m_sdk;  // 0x10
    unsigned short m_numPredicates;  // 0x18
    unsigned short m_maxpredicate;  // 0x1a
    hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;  // 0x20
};

}  // namespace hkBinaryTagfile
