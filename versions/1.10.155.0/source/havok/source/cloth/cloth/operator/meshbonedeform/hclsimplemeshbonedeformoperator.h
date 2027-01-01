#pragma once
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hclTransformSet;
class hclTransformSetUsageTracker;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    struct TriangleBonePair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TriangleBonePair);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_boneOffset;  // 0x0
        unsigned short m_triangleOffset;  // 0x2
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclSimpleMeshBoneDeformOperator);
    static const hkClass & staticClass();

    hclSimpleMeshBoneDeformOperator(hkFinishLoadedObjectFlag flag)
        : hclOperator(flag), m_triangleBonePairs(flag), m_localBoneTransforms(flag) {}

    hclSimpleMeshBoneDeformOperator() : hclOperator(HCL_OPERATOR_SIMPLE_MESH_BONE_DEFORM) {}
    virtual ~hclSimpleMeshBoneDeformOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    void executeCpu(const hclBuffer &, hclTransformSet &) const;
    static void _calculateTriangleTransform(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkMatrix4f &);
    static const hkInternalClassMember Members[0];
    unsigned int m_inputBufferIdx;  // 0x20
    unsigned int m_outputTransformSetIdx;  // 0x24
    hkArray<hclSimpleMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator> m_triangleBonePairs;  // 0x28
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_localBoneTransforms;  // 0x38
};
