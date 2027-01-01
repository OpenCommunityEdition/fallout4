#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxVertexSelectionChannel : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxVertexSelectionChannel);
    static const hkClass &staticClass();
    hkxVertexSelectionChannel(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_selectedVertices(flag) {}
    hkxVertexSelectionChannel();
    static const hkInternalClassMember Members[];
    hkArray<int, hkContainerHeapAllocator> m_selectedVertices;
};
