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

class hclObjectSpaceMeshMeshDeformPNTBOperator : public hclObjectSpaceMeshMeshDeformOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclObjectSpaceMeshMeshDeformPNTBOperator);
    static const hkClass & staticClass();

    hclObjectSpaceMeshMeshDeformPNTBOperator(hkFinishLoadedObjectFlag flag)
        : hclObjectSpaceMeshMeshDeformOperator(flag), m_localPNTBs(flag), m_localUnpackedPNTBs(flag) {}

    hclObjectSpaceMeshMeshDeformPNTBOperator() : hclObjectSpaceMeshMeshDeformOperator(HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_PNTB) {}
    virtual ~hclObjectSpaceMeshMeshDeformPNTBOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator> m_localPNTBs;  // 0xa8
    hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator> m_localUnpackedPNTBs;  // 0xb8
};
