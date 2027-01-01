#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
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
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclMeshBoneDeformOperator : public hclOperator {
public:
    struct TriangleBonePair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TriangleBonePair);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkMatrix4f m_localBoneTransform;  // 0x0
        float m_weight;  // 0x40
        unsigned short m_triangleIndex;  // 0x44
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclMeshBoneDeformOperator);
    static const hkClass & staticClass();

    hclMeshBoneDeformOperator(hkFinishLoadedObjectFlag flag)
        : hclOperator(flag), m_triangleBonePairs(flag), m_triangleBoneStartForBone(flag) {}

    hclMeshBoneDeformOperator() : hclOperator(HCL_OPERATOR_MESH_BONE_DEFORM) {}
    virtual ~hclMeshBoneDeformOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    void executeCpu(const hclBuffer &, hclTransformSet &) const;
    static void _calculateTriangleTransform(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkMatrix4f &);
private:
    void _buildTriangleTransforms(const hclBuffer &, hkArray<hkMatrix4f, hkContainerHeapAllocator> &) const;
public:
    static const hkInternalClassMember Members[0];
    unsigned int m_inputBufferIdx;  // 0x20
    unsigned int m_outputTransformSetIdx;  // 0x24
    hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator> m_triangleBonePairs;  // 0x28
    hkArray<unsigned short, hkContainerHeapAllocator> m_triangleBoneStartForBone;  // 0x38
};
