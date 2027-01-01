#pragma once
#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinoperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hclTransformSet;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclBoneSpaceSkinPNTBOperator : public hclBoneSpaceSkinOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclBoneSpaceSkinPNTBOperator);
    static const hkClass & staticClass();

    hclBoneSpaceSkinPNTBOperator(hkFinishLoadedObjectFlag flag)
        : hclBoneSpaceSkinOperator(flag), m_localPNTBs(flag), m_localUnpackedPNTBs(flag) {}

    hclBoneSpaceSkinPNTBOperator() : hclBoneSpaceSkinOperator(HCL_OPERATOR_BONESPACE_SKIN_PNTB) {}
    virtual ~hclBoneSpaceSkinPNTBOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBoneSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator> m_localPNTBs;  // 0x90
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator> m_localUnpackedPNTBs;  // 0xa0
};
