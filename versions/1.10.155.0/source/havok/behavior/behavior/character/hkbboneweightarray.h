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
    HK_DECLARE_CLASS_ALLOCATOR(hkbBoneWeightArray);
    static const hkClass & staticClass();
    hkbBoneWeightArray(hkFinishLoadedObjectFlag flag) : hkbBindable(flag), m_boneWeights(flag) {}
    hkbBoneWeightArray(const hkbBoneWeightArray &);
    hkbBoneWeightArray() {}
    static const hkInternalClassMember Members[0];
    hkArray<float, hkContainerHeapAllocator> m_boneWeights;  // 0x30
};
