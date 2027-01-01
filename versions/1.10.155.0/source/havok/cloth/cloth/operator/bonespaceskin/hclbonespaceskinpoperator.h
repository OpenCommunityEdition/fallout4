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

class hclBoneSpaceSkinPOperator : public hclBoneSpaceSkinOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclBoneSpaceSkinPOperator);
    static const hkClass & staticClass();
    hclBoneSpaceSkinPOperator(hkFinishLoadedObjectFlag flag) : hclBoneSpaceSkinOperator(flag), m_localPs(flag), m_localUnpackedPs(flag) {}
    hclBoneSpaceSkinPOperator() : hclBoneSpaceSkinOperator(HCL_OPERATOR_BONESPACE_SKIN_P) {}
    virtual ~hclBoneSpaceSkinPOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBoneSpaceDeformer::LocalBlockP, hkContainerHeapAllocator> m_localPs;  // 0x90
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator> m_localUnpackedPs;  // 0xa0
};
