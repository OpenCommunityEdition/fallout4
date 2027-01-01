#pragma once
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hclTransformSet;
class hclTransformSetUsageTracker;
class hclWorld;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
struct hclDualQuaternion;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclSkinOperator : public hclOperator {
public:
    enum BONE_GROUP_SIZE {
        GROUP_SIZE_1 = 1,
        GROUP_SIZE_4 = 4,
        GROUP_SIZE_8 = 8,
        GROUP_SIZE_16 = 16,
    };
    struct BoneInfluence {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned char m_boneIndex;  // 0x0
        unsigned char m_weight;  // 0x1
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclSkinOperator);
    static const hkClass & staticClass();

    hclSkinOperator(hkFinishLoadedObjectFlag flag)
        : hclOperator(flag), m_boneInfluences(flag), m_boneInfluenceStartPerVertex(flag), m_boneFromSkinMeshTransforms(flag),
          m_usedBoneGroupIds(flag) {}

    hclSkinOperator()
        : hclOperator(HCL_OPERATOR_SKIN), m_skinPositions(true), m_skinNormals(true), m_skinTangents(true), m_skinBiTangents(true),
          m_inputBufferIndex(0), m_outputBufferIndex(0), m_transformSetIndex(0) {}

    virtual ~hclSkinOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    void buildDualQuaternions(hkArray<hclDualQuaternion, hkContainerHeapAllocator> &, const hkArray<hkMatrix4f, hkContainerHeapAllocator> &, const hclTransformSet &) const;
    void buildCompositeMatrices(hkArray<hkMatrix4f, hkContainerHeapAllocator> &, const hclTransformSet &, const hclBuffer &) const;
    void executeCpu_linear(const hclBuffer &, const hclTransformSet &, const hclBuffer &, const hclWorld *) const;
    void executeCpu_dual(const hclBuffer &, const hclTransformSet &, const hclBuffer &, const hclWorld *) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclSkinOperator::BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;  // 0x20
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;  // 0x30
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;  // 0x40
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;  // 0x50
    hkBool m_skinPositions;  // 0x60
    hkBool m_skinNormals;  // 0x61
    hkBool m_skinTangents;  // 0x62
    hkBool m_skinBiTangents;  // 0x63
    unsigned int m_inputBufferIndex;  // 0x64
    unsigned int m_outputBufferIndex;  // 0x68
    unsigned int m_transformSetIndex;  // 0x6c
    unsigned short m_startVertex;  // 0x70
    unsigned short m_endVertex;  // 0x72
    hkBool m_partialSkinning;  // 0x74
    hkBool m_dualQuaternionSkinning;  // 0x75
    unsigned char m_boneGroupSize;  // 0x76
};
