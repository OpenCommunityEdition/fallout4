#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxVertexIntDataChannel : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxVertexIntDataChannel);
    static const hkClass &staticClass();
    hkxVertexIntDataChannel(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_perVertexInts(flag) {}
    hkxVertexIntDataChannel();
    static const hkInternalClassMember Members[];
    hkArray<int, hkContainerHeapAllocator> m_perVertexInts;
};
