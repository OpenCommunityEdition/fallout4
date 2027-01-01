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
    HK_DECLARE_CLASS_ALLOCATOR(hkbBoneIndexArray);
    static const hkClass & staticClass();
    hkbBoneIndexArray(hkFinishLoadedObjectFlag flag) : hkbBindable(flag), m_boneIndices(flag) {}
    hkbBoneIndexArray(const hkbBoneIndexArray &);
    hkbBoneIndexArray() {}
    static const hkInternalClassMember Members[0];
    hkArray<short, hkContainerHeapAllocator> m_boneIndices;  // 0x30
};
