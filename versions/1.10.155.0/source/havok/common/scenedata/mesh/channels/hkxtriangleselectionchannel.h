#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxTriangleSelectionChannel : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxTriangleSelectionChannel);
    static const hkClass &staticClass();
    hkxTriangleSelectionChannel(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_selectedTriangles(flag) {}
    hkxTriangleSelectionChannel();
    static const hkInternalClassMember Members[];
    hkArray<int, hkContainerHeapAllocator> m_selectedTriangles;
};
