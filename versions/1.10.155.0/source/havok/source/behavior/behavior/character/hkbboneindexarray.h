#pragma once
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBoneIndexArray;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbBoneIndexArray : public hkbBindable {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbBoneIndexArray(hkFinishLoadedObjectFlag);
    hkbBoneIndexArray(const hkbBoneIndexArray &);
    hkbBoneIndexArray();
    static const hkInternalClassMember Members[0];
    hkArray<short, hkContainerHeapAllocator> m_boneIndices;  // 0x30
};
