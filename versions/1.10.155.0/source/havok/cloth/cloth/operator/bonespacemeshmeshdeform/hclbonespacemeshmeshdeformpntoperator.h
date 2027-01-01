#pragma once
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformoperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclBoneSpaceMeshMeshDeformPNTOperator : public hclBoneSpaceMeshMeshDeformOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclBoneSpaceMeshMeshDeformPNTOperator);
    static const hkClass & staticClass();

    hclBoneSpaceMeshMeshDeformPNTOperator(hkFinishLoadedObjectFlag flag)
        : hclBoneSpaceMeshMeshDeformOperator(flag), m_localPNTs(flag), m_localUnpackedPNTs(flag) {}

    hclBoneSpaceMeshMeshDeformPNTOperator() : hclBoneSpaceMeshMeshDeformOperator(HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_PNT) {}
    virtual ~hclBoneSpaceMeshMeshDeformPNTOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBoneSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator> m_localPNTs;  // 0x98
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator> m_localUnpackedPNTs;  // 0xa8
};
