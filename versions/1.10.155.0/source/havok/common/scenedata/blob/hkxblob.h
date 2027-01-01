#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxBlob : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxBlob);
    static const hkClass &staticClass();
    hkxBlob(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_data(flag) {}
    hkxBlob();
    static const hkInternalClassMember Members[];
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;
};
