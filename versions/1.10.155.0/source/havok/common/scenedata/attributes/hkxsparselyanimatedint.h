#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxSparselyAnimatedInt : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxSparselyAnimatedInt);
    static const hkClass &staticClass();
    hkxSparselyAnimatedInt(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_ints(f), m_times(f) {}
    hkxSparselyAnimatedInt();
    static const hkInternalClassMember Members[];
    hkArray<int, hkContainerHeapAllocator> m_ints;
    hkArray<float, hkContainerHeapAllocator> m_times;
};
