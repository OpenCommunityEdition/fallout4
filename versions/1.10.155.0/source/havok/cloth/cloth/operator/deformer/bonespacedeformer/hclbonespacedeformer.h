#pragma once
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBufferUsageTracker;
class hclTransformSetUsageTracker;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclBoneSpaceDeformer {
public:
    enum ControlByte {
        FOUR_BLEND,
        THREE_BLEND,
        TWO_BLEND,
        ONE_BLEND,
        NEXT_SPU_BATCH,
    };
    struct FourBlendEntryBlock {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_vertexIndices[4];  // 0x0
        unsigned short m_boneIndices[16];  // 0x8
        unsigned char m_padding[8];  // 0x28
    };
    struct ThreeBlendEntryBlock {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_vertexIndices[5];  // 0x0
        unsigned short m_boneIndices[15];  // 0xa
        unsigned char m_padding[8];  // 0x28
    };
    struct TwoBlendEntryBlock {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_vertexIndices[8];  // 0x0
        unsigned short m_boneIndices[16];  // 0x10
    };
    struct OneBlendEntryBlock {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_vertexIndices[16];  // 0x0
        unsigned short m_boneIndices[16];  // 0x20
    };
    struct LocalBlockP {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_localPosition[16];  // 0x0
    };
    struct LocalBlockPN {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_localPosition[16];  // 0x0
        hkPackedVector3 m_localNormal[16];  // 0x100
    };
    struct LocalBlockPNT {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_localPosition[16];  // 0x0
        hkPackedVector3 m_localNormal[16];  // 0x100
        hkPackedVector3 m_localTangent[16];  // 0x180
    };
    struct LocalBlockPNTB {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_localPosition[16];  // 0x0
        hkPackedVector3 m_localNormal[16];  // 0x100
        hkPackedVector3 m_localTangent[16];  // 0x180
        hkPackedVector3 m_localBiTangent[16];  // 0x200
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclBoneSpaceDeformer(hkFinishLoadedObjectFlag);
    hclBoneSpaceDeformer();
    void flagVerticesWritten(hclBufferUsageTracker &, unsigned int, hclBufferUsage::Component) const;
    void flagTransformsRead(hclTransformSetUsageTracker &, unsigned int) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBoneSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;  // 0x0
    hkArray<hclBoneSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;  // 0x10
    hkArray<hclBoneSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;  // 0x20
    hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;  // 0x30
    hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;  // 0x40
    unsigned short m_startVertexIndex;  // 0x50
    unsigned short m_endVertexIndex;  // 0x52
    unsigned short m_batchSizeSpu;  // 0x54
    hkBool m_partialWrite;  // 0x56
};
