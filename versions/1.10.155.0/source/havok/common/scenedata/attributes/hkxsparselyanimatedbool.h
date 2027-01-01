#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxSparselyAnimatedBool : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxSparselyAnimatedBool);
    static const hkClass &staticClass();
    hkxSparselyAnimatedBool(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_bools(f), m_times(f) {}
    hkxSparselyAnimatedBool();
    static const hkInternalClassMember Members[];
    hkArray<hkBool, hkContainerHeapAllocator> m_bools;
    hkArray<float, hkContainerHeapAllocator> m_times;
};
