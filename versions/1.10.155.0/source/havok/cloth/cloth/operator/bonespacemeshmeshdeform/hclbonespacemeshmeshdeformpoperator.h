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

class hclBoneSpaceMeshMeshDeformPOperator : public hclBoneSpaceMeshMeshDeformOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclBoneSpaceMeshMeshDeformPOperator);
    static const hkClass & staticClass();

    hclBoneSpaceMeshMeshDeformPOperator(hkFinishLoadedObjectFlag flag)
        : hclBoneSpaceMeshMeshDeformOperator(flag), m_localPs(flag), m_localUnpackedPs(flag) {}

    hclBoneSpaceMeshMeshDeformPOperator() : hclBoneSpaceMeshMeshDeformOperator(HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_P) {}
    virtual ~hclBoneSpaceMeshMeshDeformPOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBoneSpaceDeformer::LocalBlockP, hkContainerHeapAllocator> m_localPs;  // 0x98
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator> m_localUnpackedPs;  // 0xa8
};
