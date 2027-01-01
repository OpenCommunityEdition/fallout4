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

class hclBoneSpaceMeshMeshDeformPNOperator : public hclBoneSpaceMeshMeshDeformOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclBoneSpaceMeshMeshDeformPNOperator);
    static const hkClass & staticClass();

    hclBoneSpaceMeshMeshDeformPNOperator(hkFinishLoadedObjectFlag flag)
        : hclBoneSpaceMeshMeshDeformOperator(flag), m_localPNs(flag), m_localUnpackedPNs(flag) {}

    hclBoneSpaceMeshMeshDeformPNOperator() : hclBoneSpaceMeshMeshDeformOperator(HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_PN) {}
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBoneSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator> m_localPNs;  // 0x98
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator> m_localUnpackedPNs;  // 0xa8
};
