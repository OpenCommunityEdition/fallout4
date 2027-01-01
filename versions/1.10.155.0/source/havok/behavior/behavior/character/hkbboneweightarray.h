#pragma once
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBoneWeightArray;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbBoneWeightArray : public hkbBindable {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbBoneWeightArray(hkFinishLoadedObjectFlag);
    hkbBoneWeightArray(const hkbBoneWeightArray &);
    hkbBoneWeightArray();
    static const hkInternalClassMember Members[0];
    hkArray<float, hkContainerHeapAllocator> m_boneWeights;  // 0x30
};
