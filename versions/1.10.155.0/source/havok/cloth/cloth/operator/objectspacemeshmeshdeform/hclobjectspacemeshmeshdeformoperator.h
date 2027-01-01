#pragma once
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hclBuffer;
class hclClothInstance;
class hclTransformSetUsageTracker;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclObjectSpaceMeshMeshDeformOperator : public hclOperator {
public:
    enum ScaleNormalBehaviour {
        SCALE_NORMAL_IGNORE,
        SCALE_NORMAL_APPLY,
        SCALE_NORMAL_INVERT,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclObjectSpaceMeshMeshDeformOperator);
    static const hkClass & staticClass();

    hclObjectSpaceMeshMeshDeformOperator(hkFinishLoadedObjectFlag flag)
        : hclOperator(flag), m_inputTrianglesSubset(flag), m_triangleFromMeshTransforms(flag), m_objectSpaceDeformer(flag) {}

    hclObjectSpaceMeshMeshDeformOperator(hclOperatorType type) : hclOperator(type) {}
    virtual ~hclObjectSpaceMeshMeshDeformOperator();
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
protected:
    void buildTriangleTransforms(const hclBuffer &, const hkMatrix4f &, hkArray<hkMatrix4f, hkContainerHeapAllocator> &) const;
    static void _calculateTriangleTransform(const hkVector4f &, const hkVector4f &, const hkVector4f &, hclObjectSpaceMeshMeshDeformOperator::ScaleNormalBehaviour, hkMatrix4f &);
public:
    static const hkInternalClassMember Members[0];
    unsigned int m_inputBufferIdx;  // 0x20
    unsigned int m_outputBufferIdx;  // 0x24
    hkEnum<hclObjectSpaceMeshMeshDeformOperator::ScaleNormalBehaviour, unsigned int> m_scaleNormalBehaviour;  // 0x28
    hkArray<unsigned short, hkContainerHeapAllocator> m_inputTrianglesSubset;  // 0x30
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_triangleFromMeshTransforms;  // 0x40
    hclObjectSpaceDeformer m_objectSpaceDeformer;  // 0x50
};
