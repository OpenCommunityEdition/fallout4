#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxSparselyAnimatedInt : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxSparselyAnimatedInt(hkFinishLoadedObjectFlag);
    hkxSparselyAnimatedInt();
    static const hkInternalClassMember Members[0];
    hkArray<int, hkContainerHeapAllocator> m_ints;  // 0x10
    hkArray<float, hkContainerHeapAllocator> m_times;  // 0x20
};
