#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbMirroredSkeletonInfo : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbMirroredSkeletonInfo(hkFinishLoadedObjectFlag);
    hkbMirroredSkeletonInfo();
    static const hkInternalClassMember Members[0];
    hkVector4f m_mirrorAxis;  // 0x10
    hkArray<short, hkContainerHeapAllocator> m_bonePairMap;  // 0x20
    hkArray<short, hkContainerHeapAllocator> m_partitionPairMap;  // 0x30
};
