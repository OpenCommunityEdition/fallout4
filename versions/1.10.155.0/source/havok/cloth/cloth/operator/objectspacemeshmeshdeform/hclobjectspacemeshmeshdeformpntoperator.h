#pragma once
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformoperator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclObjectSpaceMeshMeshDeformPNTOperator : public hclObjectSpaceMeshMeshDeformOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclObjectSpaceMeshMeshDeformPNTOperator);
    static const hkClass & staticClass();

    hclObjectSpaceMeshMeshDeformPNTOperator(hkFinishLoadedObjectFlag flag)
        : hclObjectSpaceMeshMeshDeformOperator(flag), m_localPNTs(flag), m_localUnpackedPNTs(flag) {}

    hclObjectSpaceMeshMeshDeformPNTOperator() : hclObjectSpaceMeshMeshDeformOperator(HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_PNT) {}
    virtual ~hclObjectSpaceMeshMeshDeformPNTOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclObjectSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator> m_localPNTs;  // 0xa8
    hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator> m_localUnpackedPNTs;  // 0xb8
};
