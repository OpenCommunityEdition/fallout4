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

class hclBoneSpaceSkinPNOperator : public hclBoneSpaceSkinOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclBoneSpaceSkinPNOperator);
    static const hkClass & staticClass();

    hclBoneSpaceSkinPNOperator(hkFinishLoadedObjectFlag flag)
        : hclBoneSpaceSkinOperator(flag), m_localPNs(flag), m_localUnpackedPNs(flag) {}

    hclBoneSpaceSkinPNOperator() : hclBoneSpaceSkinOperator(HCL_OPERATOR_BONESPACE_SKIN_PN) {}
    virtual ~hclBoneSpaceSkinPNOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBoneSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator> m_localPNs;  // 0x90
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator> m_localUnpackedPNs;  // 0xa0
};
