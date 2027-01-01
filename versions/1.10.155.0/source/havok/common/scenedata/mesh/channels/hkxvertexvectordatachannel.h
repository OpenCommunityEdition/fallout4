#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxVertexVectorDataChannel : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxVertexVectorDataChannel);
    static const hkClass &staticClass();
    hkxVertexVectorDataChannel(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_perVertexVectors(flag) {}
    hkxVertexVectorDataChannel();
    static const hkInternalClassMember Members[];
    hkArray<float, hkContainerHeapAllocator> m_perVertexVectors;
};
