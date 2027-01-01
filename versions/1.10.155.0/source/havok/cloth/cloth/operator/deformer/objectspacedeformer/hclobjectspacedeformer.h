#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBufferUsageTracker;
class hclTransformSetUsageTracker;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclObjectSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_vertexIndices[16];  // 0x0
        unsigned short m_boneIndices[64];  // 0x20
        unsigned char m_boneWeights[64];  // 0xa0
    };
    struct ThreeBlendEntryBlock {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_vertexIndices[16];  // 0x0
        unsigned short m_boneIndices[48];  // 0x20
        unsigned char m_boneWeights[48];  // 0x80
    };
    struct TwoBlendEntryBlock {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_vertexIndices[16];  // 0x0
        unsigned short m_boneIndices[32];  // 0x20
        unsigned char m_boneWeights[32];  // 0x60
    };
    struct OneBlendEntryBlock {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_vertexIndices[16];  // 0x0
        unsigned short m_boneIndices[16];  // 0x20
    };
    enum ControlByte {
        FOUR_BLEND,
        THREE_BLEND,
        TWO_BLEND,
        ONE_BLEND,
        NEXT_SPU_BATCH,
    };
    struct LocalBlockP {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkPackedVector3 m_localPosition[16];  // 0x0
    };
    struct LocalBlockPN {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkPackedVector3 m_localPosition[16];  // 0x0
        hkPackedVector3 m_localNormal[16];  // 0x80
    };
    struct LocalBlockPNT {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkPackedVector3 m_localPosition[16];  // 0x0
        hkPackedVector3 m_localNormal[16];  // 0x80
        hkPackedVector3 m_localTangent[16];  // 0x100
    };
    struct LocalBlockPNTB {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkPackedVector3 m_localPosition[16];  // 0x0
        hkPackedVector3 m_localNormal[16];  // 0x80
        hkPackedVector3 m_localTangent[16];  // 0x100
        hkPackedVector3 m_localBiTangent[16];  // 0x180
    };
    struct LocalBlockUnpackedP {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_localPosition[16];  // 0x0
    };
    struct LocalBlockUnpackedPN {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_localPosition[16];  // 0x0
        hkVector4f m_localNormal[16];  // 0x100
    };
    struct LocalBlockUnpackedPNT {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_localPosition[16];  // 0x0
        hkVector4f m_localNormal[16];  // 0x100
        hkVector4f m_localTangent[16];  // 0x200
    };
    struct LocalBlockUnpackedPNTB {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_localPosition[16];  // 0x0
        hkVector4f m_localNormal[16];  // 0x100
        hkVector4f m_localTangent[16];  // 0x200
        hkVector4f m_localBiTangent[16];  // 0x300
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclObjectSpaceDeformer);
    static const hkClass & staticClass();

    hclObjectSpaceDeformer(hkFinishLoadedObjectFlag flag)
        : m_fourBlendEntries(flag), m_threeBlendEntries(flag), m_twoBlendEntries(flag), m_oneBlendEntries(flag), m_controlBytes(flag) {}

    hclObjectSpaceDeformer() {}
    void flagVerticesWritten(hclBufferUsageTracker &, unsigned int, hclBufferUsage::Component) const;
    void flagTransformsRead(hclTransformSetUsageTracker &, unsigned int) const;
    static void _buildCompositeMatricesCpu(const hkMatrix4f &, const hkMatrix4f * __restrict, const hkMatrix4f * __restrict, unsigned int, hkMatrix4f * __restrict);
    static void _buildCompositeMatricesSubsetCpu(const hkMatrix4f &, const hkMatrix4f * __restrict, const unsigned short * __restrict, const hkMatrix4f * __restrict, unsigned int, hkMatrix4f * __restrict);
    static const hkInternalClassMember Members[0];
    hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;  // 0x0
    hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;  // 0x10
    hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;  // 0x20
    hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;  // 0x30
    hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;  // 0x40
    unsigned short m_startVertexIndex;  // 0x50
    unsigned short m_endVertexIndex;  // 0x52
    unsigned short m_batchSizeSpu;  // 0x54
    hkBool m_partialWrite;  // 0x56
};
