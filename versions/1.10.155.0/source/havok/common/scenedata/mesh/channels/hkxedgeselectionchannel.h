#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxEdgeSelectionChannel : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxEdgeSelectionChannel);
    static const hkClass &staticClass();
    hkxEdgeSelectionChannel(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_selectedEdges(flag) {}
    hkxEdgeSelectionChannel();
    static const hkInternalClassMember Members[];
    hkArray<int, hkContainerHeapAllocator> m_selectedEdges;
};
