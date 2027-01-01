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

class hclObjectSpaceMeshMeshDeformPOperator : public hclObjectSpaceMeshMeshDeformOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclObjectSpaceMeshMeshDeformPOperator);
    static const hkClass & staticClass();

    hclObjectSpaceMeshMeshDeformPOperator(hkFinishLoadedObjectFlag flag)
        : hclObjectSpaceMeshMeshDeformOperator(flag), m_localPs(flag), m_localUnpackedPs(flag) {}

    hclObjectSpaceMeshMeshDeformPOperator() : hclObjectSpaceMeshMeshDeformOperator(HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_P) {}
    virtual ~hclObjectSpaceMeshMeshDeformPOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclObjectSpaceDeformer::LocalBlockP, hkContainerHeapAllocator> m_localPs;  // 0xa8
    hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator> m_localUnpackedPs;  // 0xb8
};
