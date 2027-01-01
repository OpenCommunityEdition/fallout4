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

class hclObjectSpaceMeshMeshDeformPNOperator : public hclObjectSpaceMeshMeshDeformOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclObjectSpaceMeshMeshDeformPNOperator);
    static const hkClass & staticClass();

    hclObjectSpaceMeshMeshDeformPNOperator(hkFinishLoadedObjectFlag flag)
        : hclObjectSpaceMeshMeshDeformOperator(flag), m_localPNs(flag), m_localUnpackedPNs(flag) {}

    hclObjectSpaceMeshMeshDeformPNOperator() : hclObjectSpaceMeshMeshDeformOperator(HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_PN) {}
    virtual ~hclObjectSpaceMeshMeshDeformPNOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclObjectSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator> m_localPNs;  // 0xa8
    hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator> m_localUnpackedPNs;  // 0xb8
};
