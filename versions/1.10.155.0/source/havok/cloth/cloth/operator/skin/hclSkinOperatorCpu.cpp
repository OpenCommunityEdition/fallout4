#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141e36a50
// hclSkinOperator::hclSkinOperator   hclskinoperatorcpu.cpp:24
namespace f4m_141e36a60 {
// src: PC_PDB_2019 0x141e36a60 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142e858f8[];
extern uint8_t DAT_142e8c9d8[];
extern uint8_t DAT_142e9bed0[];
uint8_t* hkStringPtr_ctor(uint8_t*, uint8_t*);
uint8_t* hkStringPtr_op_assign(uint8_t*, uint8_t*);

uint64_t hclSkinOperator_ctor(uint8_t* a0)
{
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)DAT_142e858f8;
    hkStringPtr_ctor((a0 + 0x10), 0);
    *(uint32_t*)(a0 + 0x18) = 8;
    *(uint64_t*)(a0) = (uint64_t)DAT_142e8c9d8;
    ((uint16_t*)((uint8_t*)(a0 + 0x2c) + 2))[0] = (uint16_t)0x8000; ((uint16_t*)(a0 + 0x2c))[0] = (uint16_t)0x0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x28) = 0;
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x38) = 0;
    ((uint16_t*)((uint8_t*)(a0 + 0x3c) + 2))[0] = (uint16_t)0x8000; ((uint16_t*)(a0 + 0x3c))[0] = (uint16_t)0x0;
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x48) = 0;
    *(uint32_t*)(a0 + 0x4c) = 0x80000000u;
    *(uint64_t*)(a0 + 0x50) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x58) = 0;
    ((uint16_t*)(a0 + 0x5c))[0] = (uint16_t)0x0; ((uint16_t*)((uint8_t*)(a0 + 0x5c) + 2))[0] = (uint16_t)0x8000;
    *(uint64_t*)(a0 + 0x64) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x6c) = 0;
    hkStringPtr_op_assign((a0 + 0x10), DAT_142e9bed0);
    *(uint32_t*)(a0 + 0x60) = 0x1010101;
    return (uint64_t)a0;
}
}   // namespace f4m_141e36a60

// @f4 0x141e36c20
// hclSkinOperator::spuElfsSupported   hclskinoperatorcpu.cpp:38
namespace f4m_141e36c30 {
class hclSkinOperator;

unsigned int hclSkinOperator_spuElfsSupported(const hclSkinOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e36c30

// @f4 0x141e36c30
// hclSkinOperator::spuSupported   hclskinoperatorcpu.cpp:43
namespace f4m_141e36c40 {
unsigned char* hclSkinOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141e36c40

// @f4 0x141e36c40
// hclSkinOperator::getBufferUsage   hclskinoperatorcpu.cpp:252
namespace f4m_141e36c50 {
struct hclBufferUsage {
    enum Component : int { POSITION, NORMAL, TANGENT, BITANGENT };
};

class hclBufferUsageTracker {
public:
    void flagVertexRead(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component);
    void flagVertexWritten(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component);
};

class hclOperator : public hkReferencedObject {
public:
    virtual void getBufferUsage(hclBufferUsageTracker&) const = 0;

private:
    hkStringPtr m_name;
    unsigned int m_type;
    unsigned int m_operatorID;
};

class hclSkinOperator : public hclOperator {
public:
    virtual void getBufferUsage(hclBufferUsageTracker&) const;

private:
    struct BoneInfluence {
        hkUint16 m_boneIndex;
        hkUint16 m_weight;
    };

    hkArray<BoneInfluence> m_boneInfluences;
    hkArray<hkUint16> m_boneInfluenceStartPerVertex;
    hkArray<hkUint16> m_transformSubset;
    hkArray<hkMatrix4f> m_inverseBindPose;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBitangents;
    unsigned int m_inputBufferIdx;
    unsigned int m_outputBufferIdx;
    unsigned int m_transformSetIndex;
    hkUint16 m_startVertex;
    hkUint16 m_endVertex;
};

// src: PC_PDB_2019 0x141e36c50
void hclSkinOperator::getBufferUsage(hclBufferUsageTracker& tracker) const
{
    for (hkUint16 vertex = m_startVertex; vertex < m_endVertex + 1; ++vertex) {
        const hkLong offset = static_cast<hkLong>(vertex) - m_startVertex;
        const hkUint16* influenceStarts = m_boneInfluenceStartPerVertex.begin();
        const int influenceCount = influenceStarts[offset + 1] - influenceStarts[offset];
        if (influenceCount == 0)
            continue;
        if (m_skinPositions) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::POSITION);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::POSITION);
        }
        if (m_skinNormals) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::NORMAL);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::NORMAL);
        }
        if (m_skinTangents) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::TANGENT);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::TANGENT);
        }
        if (m_skinBitangents) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::BITANGENT);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::BITANGENT);
        }
    }
}
}   // namespace f4m_141e36c50

// @f4 0x141e36d70
// hclSkinOperator::getTransformSetUsage   hclskinoperatorcpu.cpp:295
namespace f4m_141e36d80 {
struct Owner_141e36d80
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint8_t* codes;                 
    int count;                      
    uint32_t unk2c;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    uint64_t unk58;                 
    uint64_t unk60;                 
    uint32_t unk68;                 
    uint32_t unk6c;                 
};

void hclTransformSetUsageTracker_flagTransformRead(void* context, uint32_t value, uint32_t code, uint8_t flag);

void hclSkinOperator_getTransformSetUsage(Owner_141e36d80* owner, void* context)
{
    for (int index = 0; index < owner->count; ++index)
    {
        uint8_t code = owner->codes[index * 2];
        hclTransformSetUsageTracker_flagTransformRead(context, owner->unk6c, code, 0);
    }
}
}   // namespace f4m_141e36d80

// @f4 0x141e38090
// skinBatch<LinearBlendSkinning,SimdSkinInput,SimdSkinOutput,SimdSkinInput,SimdSkinOutput,SimdSkinInput,SimdSkinOutput,SimdSkinInput,SimdSkinOutput>   hclskinoperator.cxx:711
namespace f4m_141e380a0 {
// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e380a0, 0x141e55390
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK hkMonitorStream.h, hkMonitorStream.inl
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };

    __forceinline static hkMonitorStream& getInstance()
    {
        return *hkMonitorStream__m_instance.getData();
    }

    __forceinline hkBool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }

    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* p) { m_end = p; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: PC_PDB_2019 (hclVectorBuffer, hclTriangleBuffer, hclBuffer, hclDualQuaternion, hclSkinOperator, hclSkinningParameters)
struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    hkUint32 m_currentShadowIndex;
};

struct hclDualQuaternion
{
    hkQuaternionf m_nondualQuaternion;
    hkQuaternionf m_dualQuaternion;
};

class hclSkinOperator
{
public:
    struct BoneInfluence
    {
        hkUint8 m_boneIndex;
        hkUint8 m_weight;
    };
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const hkUint16* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

// src: Havok 2010.2.0 SDK hkSkinOperatorGeneric.inl
inline void loadUCharToVector4(const hkUint8* c, hkVector4f& v)
{
    v.setAll(hkReal(*c));
}

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
// src: PC_PDB_2019 (SimdSkinInput, SimdSkinOutput, FloatSkinInput, FloatSkinOutput, EmptySkinInputOutput)
class SimdSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut = *reinterpret_cast<const hkVector4f*>(current);
    }

    __forceinline static void next(const void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffsetConst(current, stride);
    }
};

class SimdSkinOutput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void transformPosition(const hkVector4f& original, const hkMatrix4f& boneTransform, hkVector4f& transformedOut)
    {
        boneTransform.transformPosition(original, transformedOut);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkMatrix4f& boneTransform, hkVector4f& transformedOut)
    {
        boneTransform.transformDirection(original, transformedOut);
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        *(reinterpret_cast<hkVector4f*>(current)) = blended;
    }

    __forceinline static void next(void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffset(current, stride);
    }
};

class FloatSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkFloat32*>(current));
    }

    __forceinline static void next(const void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffsetConst(current, stride);
    }
};

class FloatSkinOutput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void transformPosition(const hkVector4f& original, const hkMatrix4f& boneTransform, hkVector4f& transformedOut)
    {
        boneTransform.transformPosition(original, transformedOut);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkMatrix4f& boneTransform, hkVector4f& transformedOut)
    {
        boneTransform.transformDirection(original, transformedOut);
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        blended.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkFloat32*>(current));
    }

    __forceinline static void next(void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffset(current, stride);
    }
};

class EmptySkinInputOutput
{
public:
    __forceinline static void prefetchNext(const void* __restrict, hkUint32) {}
    __forceinline static void getCurrentVector(const void* __restrict, hkVector4f&) {}
    __forceinline static void next(const void* __restrict&, hkUint32) {}
    __forceinline static void transformPosition(const hkVector4f&, const hkMatrix4f&, hkVector4f&) {}
    __forceinline static void transformDirection(const hkVector4f&, const hkMatrix4f&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e55390
class LinearBlendSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_compositeMatrices);
    }
    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_compositeMatrices;
    }
    template <class PositionOutput, class NormalOutput, class TangentOutput, class BiTangentOutput>
    __forceinline static void skinVertex(
        const hkUint16& numEntries,
        const hclSkinOperator::BoneInfluence* __restrict& inf,
        const void* __restrict bones,
        const hkVector4f& Pin,
        const hkVector4f& Nin,
        const hkVector4f& Tin,
        const hkVector4f& Bin,
        void* __restrict Pout,
        void* __restrict Nout,
        void* __restrict Tout,
        void* __restrict Bout)
    {
        const hkMatrix4f* boneMatrices = static_cast<const hkMatrix4f*>(bones);
        hkVector4f inv255; inv255.setAll(1.0f/255.0f);
        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        hkMatrix4f blended; blended.setZero();

        switch (numEntries)
        {
        case 1:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex]; inf++;
                blended = m0;
            }
            break;
        case 2:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul4(inv255);
                w1.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                blended._add(t1);
            }
            break;
        case 3:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), m2);
                blended._add(t1);
                blended._add(t2);
            }
            break;
        case 4:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                const hkMatrix4f& m3 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight; inf++;
                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), m3);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
            }
            break;
        case 5:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                const hkMatrix4f& m3 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight; inf++;
                const hkMatrix4f& m4 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight; inf++;
                hkVector4f w0, w1, w2, w3, w4;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);
                w4.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4; t4.setMul(w4.getComponent<0>(), m4);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
            }
            break;
        case 6:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                const hkMatrix4f& m3 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight; inf++;
                const hkMatrix4f& m4 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight; inf++;
                const hkMatrix4f& m5 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight; inf++;
                hkVector4f w0, w1, w2, w3, w4, w5;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);
                w4.mul4(inv255);
                w5.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4; t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5; t5.setMul(w5.getComponent<0>(), m5);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
                blended._add(t5);
            }
            break;
        case 7:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                const hkMatrix4f& m3 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight; inf++;
                const hkMatrix4f& m4 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight; inf++;
                const hkMatrix4f& m5 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight; inf++;
                const hkMatrix4f& m6 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight; inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);
                w4.mul4(inv255);
                w5.mul4(inv255);
                w6.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4; t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5; t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6; t6.setMul(w6.getComponent<0>(), m6);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
                blended._add(t5);
                blended._add(t6);
            }
            break;
        case 8:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                const hkMatrix4f& m3 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight; inf++;
                const hkMatrix4f& m4 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight; inf++;
                const hkMatrix4f& m5 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight; inf++;
                const hkMatrix4f& m6 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight; inf++;
                const hkMatrix4f& m7 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w7i = inf->m_weight; inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6, w7;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                loadUCharToVector4(&w7i, w7);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);
                w4.mul4(inv255);
                w5.mul4(inv255);
                w6.mul4(inv255);
                w7.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4; t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5; t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6; t6.setMul(w6.getComponent<0>(), m6);
                hkMatrix4f t7; t7.setMul(w7.getComponent<0>(), m7);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
                blended._add(t5);
                blended._add(t6);
                blended._add(t7);
            }
            break;
        }
        PositionOutput::transformPosition(Pin, blended, blendedPosition);
        NormalOutput::transformDirection(Nin, blended, blendedNormal);
        TangentOutput::transformDirection(Tin, blended, blendedTangent);
        BiTangentOutput::transformDirection(Bin, blended, blendedBiTangent);
        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e380a0
template <class Skinning,
          class PositionInput,  class PositionOutput,
          class NormalInput,    class NormalOutput,
          class TangentInput,   class TangentOutput,
          class BiTangentInput, class BiTangentOutput>
void skinBatch(const hclSkinningParameters& parameters)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtSkinBatch";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hkUint16* currentStartInfluence = parameters.m_startInfluencePerVertex;

    const hkUint16 firstInfluence = *currentStartInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = parameters.m_boneInfluences + firstInfluence;
    hkMath::prefetch128(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hkUint32 numVertices = parameters.m_bufferIn.m_positions.m_numElements;

    const void* __restrict positionsIn  = parameters.m_bufferIn.m_positions.m_bufferStart;
    void*       __restrict positionsOut = parameters.m_bufferOut.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = parameters.m_bufferIn.m_positions.m_stride;
    const hkUint32 positionsOutStride   = parameters.m_bufferOut.m_positions.m_stride;

    const void* __restrict normalsIn    = parameters.m_bufferIn.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = parameters.m_bufferOut.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = parameters.m_bufferIn.m_normals.m_stride;
    const hkUint32 normalsOutStride     = parameters.m_bufferOut.m_normals.m_stride;

    const void* __restrict tangentsIn   = parameters.m_bufferIn.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = parameters.m_bufferOut.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = parameters.m_bufferIn.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = parameters.m_bufferOut.m_tangents.m_stride;

    const void* __restrict biTangentsIn  = parameters.m_bufferIn.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = parameters.m_bufferOut.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = parameters.m_bufferIn.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = parameters.m_bufferOut.m_biTangents.m_stride;

    for (hkUint32 i = 0; i < numVertices; i++)
    {
        PositionInput::prefetchNext(positionsIn, positionsInStride * 4);
        NormalInput::prefetchNext(normalsIn, normalsInStride * 4);
        TangentInput::prefetchNext(tangentsIn, tangentsInStride * 4);
        BiTangentInput::prefetchNext(biTangentsIn, biTangentsInStride * 4);
        PositionOutput::prefetchNext(positionsOut, positionsOutStride * 4);
        NormalOutput::prefetchNext(normalsOut, normalsOutStride * 4);
        TangentOutput::prefetchNext(tangentsOut, tangentsOutStride * 4);
        BiTangentOutput::prefetchNext(biTangentsOut, biTangentsOutStride * 4);

        const hkUint16 startEntry = *currentStartInfluence;
        const hkUint16 endEntry = *(++currentStartInfluence);
        hkMath::prefetch128(currentStartInfluence + 1);

        if (endEntry > startEntry)
        {
            const hkUint16 numEntries = endEntry - startEntry;
            hkMath::prefetch128(currentInfluence + numEntries);

            hkVector4f originalPosition, originalNormal, originalTangent, originalBiTangent;
            PositionInput::getCurrentVector(positionsIn, originalPosition);
            NormalInput::getCurrentVector(normalsIn, originalNormal);
            TangentInput::getCurrentVector(tangentsIn, originalTangent);
            BiTangentInput::getCurrentVector(biTangentsIn, originalBiTangent);

            Skinning::template skinVertex<PositionOutput, NormalOutput, TangentOutput, BiTangentOutput>(
                numEntries, currentInfluence, bones,
                originalPosition, originalNormal, originalTangent, originalBiTangent,
                positionsOut, normalsOut, tangentsOut, biTangentsOut);
        }

        PositionInput::next(positionsIn, positionsInStride);
        NormalInput::next(normalsIn, normalsInStride);
        TangentInput::next(tangentsIn, tangentsInStride);
        BiTangentInput::next(biTangentsIn, biTangentsInStride);

        PositionOutput::next(positionsOut, positionsOutStride);
        NormalOutput::next(normalsOut, normalsOutStride);
        TangentOutput::next(tangentsOut, tangentsOutStride);
        BiTangentOutput::next(biTangentsOut, biTangentsOutStride);
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}

template void skinBatch<LinearBlendSkinning,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput>(const hclSkinningParameters& parameters);
}   // namespace f4m_141e380a0

// @f4 0x141e4eae0
// hclSkinOperator::executeCpu<DualQuaternionSkinning>   hclskinoperatorcpu.cpp:111
namespace f4m_141e4eaf0 {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern char DAT_142c630d0[];          // timer end command string

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned (Havok Cloth operator base, 32 bytes)
class hclOperator : public hkReferencedObject
{
public:
    const char* m_name;
    unsigned int m_operatorID;
    unsigned int m_type;
};

// src: reasoned (one vertex channel of a cloth buffer, 24 bytes)
struct hclVectorBuffer
{
    void* m_vectors;
    int m_numVectors;
    hkUint8 m_stride;
    hkUint32 m_flags;   // bit 0: SIMD-aligned vectors
};

// src: reasoned (16 bytes)
struct hclTriangleBuffer
{
    void* m_triangles;
    int m_numTriangles;
    hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclSkinningParameters;
class hclTransformSet;
class hclWorld;
struct hclDualQuaternion;

class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence;

    template <class SKINNING>
    void executeCpu(hclSkinningParameters& parameters, hclBuffer const& bufferIn, hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut, hclWorld const* world) const;

    hkArray<BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    unsigned int m_inputBufferIndex;
    unsigned int m_outputBufferIndex;
    unsigned int m_transformSetIndex;
    unsigned short m_startVertex;
    unsigned short m_endVertex;
    hkBool m_partialSkinning;
    hkBool m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const unsigned short* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

class DualQuaternionSkinning;

void hclBuffer_op_assign(hclBuffer* buffer, hclBuffer const& other);
void skinBatch_f(hclSkinningParameters& parameters);
void skinBatch_2(hclSkinningParameters& parameters);
void skinBatch_3(hclSkinningParameters& parameters);
void skinBatch_4(hclSkinningParameters& parameters);
void skinBatch_5(hclSkinningParameters& parameters);
void skinBatch_6(hclSkinningParameters& parameters);
void skinBatch_7(hclSkinningParameters& parameters);
void skinBatch_8(hclSkinningParameters& parameters);
void skinBatch_9(hclSkinningParameters& parameters);
void skinBatch_10(hclSkinningParameters& parameters);
void skinBatch_11(hclSkinningParameters& parameters);
void skinBatch_12(hclSkinningParameters& parameters);

// src: PC_PDB_2019 0x141e4eaf0
template <>
void hclSkinOperator::executeCpu<DualQuaternionSkinning>(hclSkinningParameters& parameters, hclBuffer const& bufferIn,
                                                      hclTransformSet const& transformSetIn, hclBuffer const& bufferOut,
                                                      hclWorld const* world) const
{
    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtSkin";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    const bool skinPositions = m_skinPositions && bufferIn.m_positions.m_vectors && bufferOut.m_positions.m_vectors;
    const bool skinNormals = m_skinNormals && bufferIn.m_normals.m_vectors && bufferOut.m_normals.m_vectors;
    const bool skinTangents = m_skinTangents && bufferIn.m_tangents.m_vectors && bufferOut.m_tangents.m_vectors;
    const bool skinBiTangents = m_skinBiTangents && bufferIn.m_biTangents.m_vectors && bufferOut.m_biTangents.m_vectors;

    const bool simdPositions = (bufferIn.m_positions.m_flags & 1) && (bufferOut.m_positions.m_flags & 1);
    const bool simdNormals = (bufferIn.m_normals.m_flags & 1) && (bufferOut.m_normals.m_flags & 1);
    const bool simdTangents = (bufferIn.m_tangents.m_flags & 1) && (bufferOut.m_tangents.m_flags & 1);
    const bool simdBiTangents = (bufferIn.m_biTangents.m_flags & 1) && (bufferOut.m_biTangents.m_flags & 1);

    const int numVertices = m_endVertex - m_startVertex + 1;

    parameters.m_boneInfluences = m_boneInfluences.begin();
    parameters.m_startInfluencePerVertex = m_boneInfluenceStartPerVertex.begin();

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferIn;
        hclBuffer_op_assign(&buffer, bufferIn);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferIn.m_positions.m_vectors) + bufferIn.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferIn.m_normals.m_vectors) + bufferIn.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferIn.m_tangents.m_vectors) + bufferIn.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferIn.m_biTangents.m_vectors) + bufferIn.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferOut;
        hclBuffer_op_assign(&buffer, bufferOut);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferOut.m_positions.m_vectors) + bufferOut.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferOut.m_normals.m_vectors) + bufferOut.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferOut.m_tangents.m_vectors) + bufferOut.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferOut.m_biTangents.m_vectors) + bufferOut.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    // Q14: the stream combinations are chained through named flags (the game tests the positions+normals flag as a
    // materialized value before falling back to positions only).
    const bool skinTwoStreams = skinPositions && skinNormals;
    const bool skinThreeStreams = skinTwoStreams && skinTangents;
    const bool skinFourStreams = skinThreeStreams && skinBiTangents;
    if (skinFourStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents && simdBiTangents)
            {
                skinBatch_f(parameters);
            }
            else if ((bufferIn.m_tangents.m_flags & 1) && (bufferIn.m_biTangents.m_flags & 1))
            {
                skinBatch_2(parameters);
            }
            else
            {
                skinBatch_3(parameters);
            }
        }
        else
        {
            skinBatch_4(parameters);
        }
    }
    else if (skinThreeStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents)
            {
                skinBatch_5(parameters);
            }
            else
            {
                skinBatch_6(parameters);
            }
        }
        else
        {
            skinBatch_7(parameters);
        }
    }
    else if (skinTwoStreams)
    {
        if (simdPositions)
        {
            if (simdNormals)
            {
                skinBatch_8(parameters);
            }
            else
            {
                skinBatch_9(parameters);
            }
        }
        else
        {
            skinBatch_10(parameters);
        }
    }
    else if (skinPositions)
    {
        if (simdPositions)
        {
            skinBatch_11(parameters);
        }
        else
        {
            skinBatch_12(parameters);
        }
    }

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = DAT_142c630d0;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
}   // namespace f4m_141e4eaf0

// @f4 0x141e4ee80
// hclSkinOperator::executeCpu<LinearBlendSkinning>   hclskinoperatorcpu.cpp:111
namespace f4m_141e4ee90 {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern char DAT_142c630d0[];          // timer end command string

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned (Havok Cloth operator base, 32 bytes)
class hclOperator : public hkReferencedObject
{
public:
    const char* m_name;
    unsigned int m_operatorID;
    unsigned int m_type;
};

// src: reasoned (one vertex channel of a cloth buffer, 24 bytes)
struct hclVectorBuffer
{
    void* m_vectors;
    int m_numVectors;
    hkUint8 m_stride;
    hkUint32 m_flags;   // bit 0: SIMD-aligned vectors
};

// src: reasoned (16 bytes)
struct hclTriangleBuffer
{
    void* m_triangles;
    int m_numTriangles;
    hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclSkinningParameters;
class hclTransformSet;
class hclWorld;
struct hclDualQuaternion;

class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence;

    template <class SKINNING>
    void executeCpu(hclSkinningParameters& parameters, hclBuffer const& bufferIn, hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut, hclWorld const* world) const;

    hkArray<BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    unsigned int m_inputBufferIndex;
    unsigned int m_outputBufferIndex;
    unsigned int m_transformSetIndex;
    unsigned short m_startVertex;
    unsigned short m_endVertex;
    hkBool m_partialSkinning;
    hkBool m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const unsigned short* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

class LinearBlendSkinning;

void hclBuffer_op_assign(hclBuffer* buffer, hclBuffer const& other);
void skinBatch_13(hclSkinningParameters& parameters);
void skinBatch_14(hclSkinningParameters& parameters);
void skinBatch_15(hclSkinningParameters& parameters);
void skinBatch_16(hclSkinningParameters& parameters);
void skinBatch_17(hclSkinningParameters& parameters);
void skinBatch_18(hclSkinningParameters& parameters);
void skinBatch_19(hclSkinningParameters& parameters);
void skinBatch_20(hclSkinningParameters& parameters);
void skinBatch_21(hclSkinningParameters& parameters);
void skinBatch_22(hclSkinningParameters& parameters);
void skinBatch_23(hclSkinningParameters& parameters);
void skinBatch_24(hclSkinningParameters& parameters);

// src: PC_PDB_2019 0x141e4ee90
template <>
void hclSkinOperator::executeCpu<LinearBlendSkinning>(hclSkinningParameters& parameters, hclBuffer const& bufferIn,
                                                      hclTransformSet const& transformSetIn, hclBuffer const& bufferOut,
                                                      hclWorld const* world) const
{
    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtSkin";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    const bool skinPositions = m_skinPositions && bufferIn.m_positions.m_vectors && bufferOut.m_positions.m_vectors;
    const bool skinNormals = m_skinNormals && bufferIn.m_normals.m_vectors && bufferOut.m_normals.m_vectors;
    const bool skinTangents = m_skinTangents && bufferIn.m_tangents.m_vectors && bufferOut.m_tangents.m_vectors;
    const bool skinBiTangents = m_skinBiTangents && bufferIn.m_biTangents.m_vectors && bufferOut.m_biTangents.m_vectors;

    const bool simdPositions = (bufferIn.m_positions.m_flags & 1) && (bufferOut.m_positions.m_flags & 1);
    const bool simdNormals = (bufferIn.m_normals.m_flags & 1) && (bufferOut.m_normals.m_flags & 1);
    const bool simdTangents = (bufferIn.m_tangents.m_flags & 1) && (bufferOut.m_tangents.m_flags & 1);
    const bool simdBiTangents = (bufferIn.m_biTangents.m_flags & 1) && (bufferOut.m_biTangents.m_flags & 1);

    const int numVertices = m_endVertex - m_startVertex + 1;

    parameters.m_boneInfluences = m_boneInfluences.begin();
    parameters.m_startInfluencePerVertex = m_boneInfluenceStartPerVertex.begin();

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferIn;
        hclBuffer_op_assign(&buffer, bufferIn);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferIn.m_positions.m_vectors) + bufferIn.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferIn.m_normals.m_vectors) + bufferIn.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferIn.m_tangents.m_vectors) + bufferIn.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferIn.m_biTangents.m_vectors) + bufferIn.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferOut;
        hclBuffer_op_assign(&buffer, bufferOut);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferOut.m_positions.m_vectors) + bufferOut.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferOut.m_normals.m_vectors) + bufferOut.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferOut.m_tangents.m_vectors) + bufferOut.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferOut.m_biTangents.m_vectors) + bufferOut.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    // Q14: the stream combinations are chained through named flags (the game tests the positions+normals flag as a
    // materialized value before falling back to positions only).
    const bool skinTwoStreams = skinPositions && skinNormals;
    const bool skinThreeStreams = skinTwoStreams && skinTangents;
    const bool skinFourStreams = skinThreeStreams && skinBiTangents;
    if (skinFourStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents && simdBiTangents)
            {
                skinBatch_13(parameters);
            }
            else if ((bufferIn.m_tangents.m_flags & 1) && (bufferIn.m_biTangents.m_flags & 1))
            {
                skinBatch_14(parameters);
            }
            else
            {
                skinBatch_15(parameters);
            }
        }
        else
        {
            skinBatch_16(parameters);
        }
    }
    else if (skinThreeStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents)
            {
                skinBatch_17(parameters);
            }
            else
            {
                skinBatch_18(parameters);
            }
        }
        else
        {
            skinBatch_19(parameters);
        }
    }
    else if (skinTwoStreams)
    {
        if (simdPositions)
        {
            if (simdNormals)
            {
                skinBatch_20(parameters);
            }
            else
            {
                skinBatch_21(parameters);
            }
        }
        else
        {
            skinBatch_22(parameters);
        }
    }
    else if (skinPositions)
    {
        if (simdPositions)
        {
            skinBatch_23(parameters);
        }
        else
        {
            skinBatch_24(parameters);
        }
    }

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = DAT_142c630d0;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
}   // namespace f4m_141e4ee90

// @f4 0x141e4f220
// hkAllocateStack<hclDualQuaternion>   hkmemoryrouter.h:372
namespace f4m_141e4f230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[4]; };

Elem* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_141e4f230

// @f4 0x141e4f270
// hkDeallocateStack<hclDualQuaternion>   hkmemoryrouter.h:385
namespace f4m_141e4f280 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

struct Stack_141e4f280
{
    char pad00[0x10];
    int limit;                  // 0x10
    int pad14;
    char* top;                  // 0x18
    char pad20[0x08];
    char* base;                 // 0x28
};

void hkLifoAllocator_slowBlockFree(Stack_141e4f280* stack, void* block, int size);

void hkDeallocateStack_f(char* block, int count)
{
    int size = (count * 32 + 0x7f) & 0xffffff80;
    Stack_141e4f280* stack = (Stack_141e4f280*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size <= stack->limit && block + aligned == stack->top && stack->base != block)
    {
        stack->top = block;
        return;
    }
    hkLifoAllocator_slowBlockFree(stack, block, aligned);
}
}   // namespace f4m_141e4f280

// @f4 0x141e50aa0
// DualQuaternionSkinning::skinVertex<FloatSkinOutput,FloatSkinOutput,FloatSkinOutput,EmptySkinInputOutput>   hclskinoperator.cxx:417
namespace f4m_141e50ab0 {
// src: PC_PDB_2019 0x141e50ab0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_vectorfConstants DAT_142cbef40
extern "C" { extern const hkQuadFloat32 DAT_142e9bf00; }

class hclOperator : public hkReferencedObject
{
public:
	virtual void execute(class hclClothInstance*) const = 0;
	virtual void executeCpu(class hclBuffer&) const = 0;
	virtual void getUsedBuffers(void*) const = 0;
	virtual void getUsedTransformSets(void*) const = 0;
	virtual hkBool spuSupported(const class hclClothInstance*) const = 0;
	hkStringPtr m_name;
	hkEnum<int, unsigned int> m_type;
};

class hclSkinOperator : public hclOperator
{
public:
	struct BoneInfluence
	{
		hkUint8 m_boneIndex;
		hkUint8 m_weight;
	};
};

struct hclDualQuaternion
{
	hkVector4f m_nondual;
	hkVector4f m_dual;
};

class SimdSkinOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f& vIn, const hkQuaternionf& q, hkVector4f& vOut)
	{
		hkVector4f uv;
		uv.setCross(q.m_vec, vIn);
		uv.addMul(vIn, q.m_vec.getComponent(3));
		hkVector4f uuv;
		uuv.setCross(q.m_vec, uv);
		vOut.setAddMul(vIn, uuv, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	}
	static __forceinline void storeBlend(void* ptr, const hkVector4f& vec)
	{
		*static_cast<hkVector4f*>(ptr) = vec;
	}
};

class FloatSkinOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f& vIn, const hkQuaternionf& q, hkVector4f& vOut)
	{
		hkVector4f uv;
		uv.setCross(q.m_vec, vIn);
		uv.addMul(vIn, q.m_vec.getComponent(3));
		hkVector4f uuv;
		uuv.setCross(q.m_vec, uv);
		vOut.setAddMul(vIn, uuv, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	}
	static __forceinline void storeBlend(void* ptr, const hkVector4f& vec)
	{
		vec.store<3, HK_IO_BYTE_ALIGNED>(static_cast<hkReal*>(ptr));
	}
};

class EmptySkinInputOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
	static __forceinline void storeBlend(void*, const hkVector4f&) {}
};

class DualQuaternionSkinning
{
public:
	template<class PosOut, class NormOut, class TanOut, class BitanOut>
	static void skinVertex(
		const hkUint16& numEntries,
		const hclSkinOperator::BoneInfluence* __restrict& influences,
		const void* __restrict bones,
		const hkVector4f& posIn,
		const hkVector4f& normIn,
		const hkVector4f& tanIn,
		const hkVector4f& bitanIn,
		void* __restrict posOut,
		void* __restrict normOut,
		void* __restrict tanOut,
		void* __restrict bitanOut);
};

template<class PosOut, class NormOut, class TanOut, class BitanOut>
void DualQuaternionSkinning::skinVertex(
	const hkUint16& numEntries, const hclSkinOperator::BoneInfluence* __restrict& influences,
	const void* __restrict bones, const hkVector4f& posIn, const hkVector4f& normIn,
	const hkVector4f& tanIn, const hkVector4f& bitanIn, void* __restrict posOut,
	void* __restrict normOut, void* __restrict tanOut, void* __restrict bitanOut)
{
	const hkSimdFloat32 inv255 = hkSimdFloat32::convert(DAT_142e9bf00);
	const hclDualQuaternion* dqBones = static_cast<const hclDualQuaternion*>(bones);
	hkVector4f nondual; nondual.setZero(); hkVector4f dual; dual.setZero();
	switch (numEntries) {
	case 1: nondual = dqBones[influences->m_boneIndex].m_nondual; dual = dqBones[influences->m_boneIndex].m_dual; influences++; break;
	case 2: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); w0.mul(inv255); w1.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); hkVector4f d0; d0.setMul(dq0.m_dual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); dual.setAddMul(d0, dq1.m_dual, w1); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	case 3: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; const hclDualQuaternion& dq2 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf2 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); hkVector4f w2; w2.setAll(hkFloat32(inf2->m_weight)); w0.mul(inv255); w1.mul(inv255); w2.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); hkVector4f d0; d0.setMul(dq0.m_dual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); dual.setAddMul(d0, dq1.m_dual, w1); nondual.addMul(dq2.m_nondual, w2); dual.addMul(dq2.m_dual, w2); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	case 4: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; const hclDualQuaternion& dq2 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf2 = influences++; const hclDualQuaternion& dq3 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf3 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); hkVector4f w2; w2.setAll(hkFloat32(inf2->m_weight)); hkVector4f w3; w3.setAll(hkFloat32(inf3->m_weight)); w0.mul(inv255); w1.mul(inv255); w2.mul(inv255); w3.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); nondual.addMul(dq2.m_nondual, w2); nondual.addMul(dq3.m_nondual, w3); hkVector4f d0; d0.setMul(dq0.m_dual, w0); dual.setAddMul(d0, dq1.m_dual, w1); dual.addMul(dq2.m_dual, w2); dual.addMul(dq3.m_dual, w3); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	}
	hkQuaternionf q; q.m_vec = nondual; hkVector4f& nondual2 = q.m_vec; hkVector4f& dual2 = dual;
	hkVector4f posT, normT, tanT, bitanT;
	PosOut::transformDirection(posIn, q, posT); NormOut::transformDirection(normIn, q, normT);
	TanOut::transformDirection(tanIn, q, tanT); BitanOut::transformDirection(bitanIn, q, bitanT);
	hkVector4f t; t.setCross(nondual2, dual2); t.subMul(nondual2, dual2.getComponent(3)); t.addMul(dual2, nondual2.getComponent(3));
	posT.addMul(t, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	PosOut::storeBlend(posOut, posT); NormOut::storeBlend(normOut, normT); TanOut::storeBlend(tanOut, tanT); BitanOut::storeBlend(bitanOut, bitanT);
}
template void DualQuaternionSkinning::skinVertex<FloatSkinOutput, FloatSkinOutput, FloatSkinOutput, EmptySkinInputOutput>(
	const hkUint16&, const hclSkinOperator::BoneInfluence* __restrict&, const void* __restrict,
	const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&,
	void* __restrict, void* __restrict, void* __restrict, void* __restrict);
}   // namespace f4m_141e50ab0

// @f4 0x141e5a9f0
// DualQuaternionSkinning::skinVertex<SimdSkinOutput,SimdSkinOutput,FloatSkinOutput,EmptySkinInputOutput>   hclskinoperator.cxx:417
namespace f4m_141e5aa00 {
// src: PC_PDB_2019 0x141e5aa00
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_vectorfConstants DAT_142cbef40
extern "C" { extern const hkQuadFloat32 DAT_142e9bf00; }

class hclOperator : public hkReferencedObject
{
public:
	virtual void execute(class hclClothInstance*) const = 0;
	virtual void executeCpu(class hclBuffer&) const = 0;
	virtual void getUsedBuffers(void*) const = 0;
	virtual void getUsedTransformSets(void*) const = 0;
	virtual hkBool spuSupported(const class hclClothInstance*) const = 0;
	hkStringPtr m_name;
	hkEnum<int, unsigned int> m_type;
};

class hclSkinOperator : public hclOperator
{
public:
	struct BoneInfluence
	{
		hkUint8 m_boneIndex;
		hkUint8 m_weight;
	};
};

struct hclDualQuaternion
{
	hkVector4f m_nondual;
	hkVector4f m_dual;
};

class SimdSkinOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f& vIn, const hkQuaternionf q, hkVector4f& vOut)
	{
		hkVector4f qxv; qxv.setCross(q.m_vec, vIn);
		hkVector4f uv; uv.setAddMul(qxv, vIn, q.m_vec.getComponent(3));
		hkVector4f uuv;
		uuv.setCross(q.m_vec, uv);
		vOut.setAddMul(vIn, uuv, hkSimdFloat32::getConstant<HK_QUADREAL_2>());	}
	static __forceinline void storeBlend(void* ptr, const hkVector4f& vec)
	{
		*static_cast<hkVector4f*>(ptr) = vec;
	}
};

class FloatSkinOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f& vIn, const hkQuaternionf& q, hkVector4f& vOut)
	{
		hkVector4f qxv; qxv.setCross(q.m_vec, vIn);
		hkVector4f uv; uv.setAddMul(qxv, vIn, q.m_vec.getComponent(3));
		hkVector4f uuv;
		uuv.setCross(q.m_vec, uv);
		vOut.setAddMul(vIn, uuv, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	}
	static __forceinline void storeBlend(void* ptr, const hkVector4f& vec)
	{
		vec.store<3, HK_IO_BYTE_ALIGNED>(static_cast<hkReal*>(ptr));
	}
};

class EmptySkinInputOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
	static __forceinline void storeBlend(void*, const hkVector4f&) {}
};

class DualQuaternionSkinning
{
public:
	template<class PosOut, class NormOut, class TanOut, class BitanOut>
	static void skinVertex(
		const hkUint16& numEntries,
		const hclSkinOperator::BoneInfluence* __restrict& influences,
		const void* __restrict bones,
		const hkVector4f& posIn,
		const hkVector4f& normIn,
		const hkVector4f& tanIn,
		const hkVector4f& bitanIn,
		void* __restrict posOut,
		void* __restrict normOut,
		void* __restrict tanOut,
		void* __restrict bitanOut);
};

template<class PosOut, class NormOut, class TanOut, class BitanOut>
void DualQuaternionSkinning::skinVertex(
	const hkUint16& numEntries, const hclSkinOperator::BoneInfluence* __restrict& influences,
	const void* __restrict bones, const hkVector4f& posIn, const hkVector4f& normIn,
	const hkVector4f& tanIn, const hkVector4f& bitanIn, void* __restrict posOut,
	void* __restrict normOut, void* __restrict tanOut, void* __restrict bitanOut)
{
	const hkSimdFloat32 inv255 = hkSimdFloat32::convert(DAT_142e9bf00);
	const hclDualQuaternion* dqBones = static_cast<const hclDualQuaternion*>(bones);
	hkVector4f nondual; nondual.setZero(); hkVector4f dual; dual.setZero();
	switch (numEntries) {
	case 1: nondual = dqBones[influences->m_boneIndex].m_nondual; dual = dqBones[influences->m_boneIndex].m_dual; influences++; break;
	case 2: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); w0.mul(inv255); w1.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); hkVector4f d0; d0.setMul(dq0.m_dual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); dual.setAddMul(d0, dq1.m_dual, w1); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	case 3: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; const hclDualQuaternion& dq2 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf2 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); hkVector4f w2; w2.setAll(hkFloat32(inf2->m_weight)); w0.mul(inv255); w1.mul(inv255); w2.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); hkVector4f d0; d0.setMul(dq0.m_dual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); dual.setAddMul(d0, dq1.m_dual, w1); nondual.addMul(dq2.m_nondual, w2); dual.addMul(dq2.m_dual, w2); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	case 4: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; const hclDualQuaternion& dq2 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf2 = influences++; const hclDualQuaternion& dq3 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf3 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); hkVector4f w2; w2.setAll(hkFloat32(inf2->m_weight)); hkVector4f w3; w3.setAll(hkFloat32(inf3->m_weight)); w0.mul(inv255); w1.mul(inv255); w2.mul(inv255); w3.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); nondual.addMul(dq2.m_nondual, w2); nondual.addMul(dq3.m_nondual, w3); hkVector4f d0; d0.setMul(dq0.m_dual, w0); dual.setAddMul(d0, dq1.m_dual, w1); dual.addMul(dq2.m_dual, w2); dual.addMul(dq3.m_dual, w3); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	}
	hkQuaternionf q; q.m_vec = nondual; hkVector4f& nondual2 = q.m_vec; hkVector4f& dual2 = dual;
	hkVector4f posT, normT, tanT, bitanT;
	PosOut::transformDirection(posIn, q, posT); NormOut::transformDirection(normIn, q, normT);
	TanOut::transformDirection(tanIn, q, tanT); BitanOut::transformDirection(bitanIn, q, bitanT);
	hkVector4f t; t.setCross(nondual2, dual2); t.subMul(nondual2, dual2.getComponent(3)); t.addMul(dual2, nondual2.getComponent(3));
	posT.addMul(t, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	PosOut::storeBlend(posOut, posT); NormOut::storeBlend(normOut, normT); TanOut::storeBlend(tanOut, tanT); BitanOut::storeBlend(bitanOut, bitanT);
}
template void DualQuaternionSkinning::skinVertex<SimdSkinOutput, SimdSkinOutput, FloatSkinOutput, EmptySkinInputOutput>(
	const hkUint16&, const hclSkinOperator::BoneInfluence* __restrict&, const void* __restrict,
	const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&,
	void* __restrict, void* __restrict, void* __restrict, void* __restrict);
}   // namespace f4m_141e5aa00

// @f4 0x141e5ed20
// hkLocalArray<hclDualQuaternion>::hkLocalArray<hclDualQuaternion>   hklocalarray.h:35
namespace f4m_141e5ed30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hclDualQuaternion {
    uint8_t data[0x20];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hclDualQuaternion>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hclDualQuaternion>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141e5ed30

// @f4 0x141e5eda0
// hkLocalArray<hkMatrix4f>::hkLocalArray<hkMatrix4f>   hklocalarray.h:35
namespace f4m_141e5edb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hkMatrix4f {
    uint8_t data[0x40];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkMatrix4f>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkMatrix4f>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141e5edb0

// @f4 0x141e5ee20
// hclSkinningParameters::hclSkinningParameters
namespace f4m_141e5ee30 {
struct Member20
{
	char data[0x110];
};

struct Member130
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
	Member130 k130;
};
void hclBuffer_ctor(void* apThis);

Object* hclSkinningParameters_ctor(Object* apThis)
{
	hclBuffer_ctor(&apThis->k20);
	hclBuffer_ctor(&apThis->k130);
	return apThis;
}
}   // namespace f4m_141e5ee30

// @f4 0x141e5ee50
// hkArray<hclDualQuaternion,hkContainerHeapAllocator>::~hkArray<hclDualQuaternion,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e5ee60 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e5ee60

// @f4 0x141e5ef80
// hkLocalArray<hkMatrix4f>::~hkLocalArray<hkMatrix4f>   hklocalarray.h:54
namespace f4m_141e5ef90 {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// The per-thread scrap heap: the small-block threshold, the bump pointer and
// the block that must not be collapsed.  src: reasoned name (ScrapHeap vtable)
struct ScrapHeap
{
    uint8_t m_auGap00[8];      // 0x00
    void* m_pOwner;            // 0x08
    int32_t m_iThreshold;      // 0x10
    uint8_t m_auGap14[4];      // 0x14
    void* m_pBump;             // 0x18
    uint8_t m_auGap20[8];      // 0x20
    void* m_pKeepBlock;        // 0x28
};

// The heap allocator the large blocks come from.  src: reasoned name
struct MainAllocator
{
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Free(void* block, uint32_t size);  // 0x20
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];
extern "C" void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, uint32_t size);

// A two-buffer block: a scrap-heap array and, when it outgrows the heap, a
// large array from the main allocator.  src: reasoned name
struct ScrapBuffer
{
    void* m_pLarge;        // 0x00
    uint32_t m_uiSize;     // 0x08
    uint32_t m_uiCapacity; // 0x0c (bit 31: no large array)
    void* m_pScrap;        // 0x10
    uint32_t m_uiCount;    // 0x18
};

// src: reasoned name — returns both arrays and resets the block to empty.
void ScrapBuffer_Release(ScrapBuffer* self)
{
    void* pScrap = self->m_pScrap;
    if (pScrap == self->m_pLarge)
        self->m_uiSize = 0;

    int32_t size = (self->m_uiCount * 64 + 0x7f) & ~0x7f;

    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t aligned = (size + 0xf) & ~0xf;
    if (size > heap->m_iThreshold
        || (char*)pScrap + aligned != (char*)heap->m_pBump
        || heap->m_pKeepBlock == pScrap)
    {
        hkLifoAllocator_slowBlockFree(heap, pScrap, aligned);
    }
    else
    {
        heap->m_pBump = pScrap;
    }

    self->m_uiSize = 0;

    if ((int32_t)self->m_uiCapacity >= 0)
        ((MainAllocator*)hkContainerHeapAllocator_s_alloc)->Free(self->m_pLarge, (uint32_t)((uint64_t)(self->m_uiCapacity & 0x3fffffff) * 64));

    self->m_pLarge = 0;
    self->m_uiCapacity = 0x80000000;
}
}   // namespace f4m_141e5ef90

// @f4 0x141e5f040
// hclSkinningParameters::~hclSkinningParameters
namespace f4m_141e5f050 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x20 and +0x130.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    First first;
    char unknown021[0x10f];
    Second second;

    void hclSkinningParameters_dtor();
};

void hclBuffer_dtor(Second* second);
void hclBuffer_dtor(First* first);

// Tears the members down, last first.
void Owner::hclSkinningParameters_dtor()
{
    hclBuffer_dtor(&second);
    hclBuffer_dtor(&first);
}
}   // namespace f4m_141e5f050

// @f4 0x141e5f070
// hclBuffer::operator=
namespace f4m_141e5f080 {
struct Cls_141e5f080 {
    uint8_t unk00[0x10];
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    __m128 unk80;
    __m128 unk90;
    __m128 unk_a0;
    __m128 unk_b0;
    __m128 unk_c0;
    __m128 unk_d0;
    __m128 unk_e0;
    __m128 unk_f0;
    uint32_t unk100;
};

extern "C" Cls_141e5f080* hclBuffer_op_assign(Cls_141e5f080* self, const Cls_141e5f080* other)
{
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    self->unk20 = other->unk20;
    self->unk28 = other->unk28;
    self->unk30 = other->unk30;
    self->unk38 = other->unk38;
    self->unk40 = other->unk40;
    self->unk48 = other->unk48;
    self->unk50 = other->unk50;
    self->unk58 = other->unk58;
    self->unk60 = other->unk60;
    self->unk68 = other->unk68;
    self->unk70 = other->unk70;
    self->unk78 = other->unk78;
    self->unk80 = other->unk80;
    self->unk90 = other->unk90;
    self->unk_a0 = other->unk_a0;
    self->unk_b0 = other->unk_b0;
    self->unk_c0 = other->unk_c0;
    self->unk_d0 = other->unk_d0;
    self->unk_e0 = other->unk_e0;
    self->unk_f0 = other->unk_f0;
    self->unk100 = other->unk100;
    return self;
}
}   // namespace f4m_141e5f080

// @f4 0x141e5f160
// hkArrayBase<hclSkinOperator::BoneInfluence>::operator[]   hkarray.inl:20
namespace f4m_141e5f170 {
// Returns the address of 16-bit entry `index` of the array the object points to.
int16_t* hkArrayBase_op_at(int16_t** array, int index)
{
    return *array + index;
}
}   // namespace f4m_141e5f170

// @f4 0x141e5f170
// hkMatrix4f::_add   hkmatrix4f.inl:511
namespace f4m_141e5f180 {
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix4f.h and hkMatrix4f.inl,
// Common/Base/Math/Vector/hkVector4f.h and hkVector4f.inl, Common/Base/Math/Vector/Sse/hkSseVector4.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

class hkVector4f;
typedef const hkVector4f& hkVector4fParameter;

class hkVector4f
{
public:
    void setAdd(hkVector4fParameter v0, hkVector4fParameter v1) { m_quad = _mm_add_ps(v0.m_quad, v1.m_quad); }
    void add(hkVector4fParameter a) { setAdd(*this, a); }

    hkQuadFloat32 m_quad;
};

class hkMatrix4f
{
public:
    template <int I>
    const hkVector4f& getColumn() const;

    // src: PC_PDB_2019 0x141e5f180
    void _add(const hkMatrix4f& a);

protected:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template <>
inline const hkVector4f& hkMatrix4f::getColumn<0>() const
{
    return m_col0;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<1>() const
{
    return m_col1;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<2>() const
{
    return m_col2;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<3>() const
{
    return m_col3;
}

// src: PC_PDB_2019 0x141e5f180 (function name)
void hkMatrix4f::_add(const hkMatrix4f& a)
{
    m_col0.add(a.getColumn<0>());
    m_col1.add(a.getColumn<1>());
    m_col2.add(a.getColumn<2>());
    m_col3.add(a.getColumn<3>());
}
}   // namespace f4m_141e5f180

// @f4 0x141e5f1a0
// hkArrayBase<hclDualQuaternion>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e5f1b0 {
struct Element { const char* name; int type; const char* valueClass; int flags; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e5f1b0

// @f4 0x141e5fac0
// hclBufferUtils::clampBuffer   hclbufferutils.inl:225
namespace f4m_141e5fad0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x4];
    unsigned char m1c; // +0x1c
    uint8_t pad1d[0x1b];
    void* m38; // +0x38
    uint8_t pad40[0x4];
    unsigned char m44; // +0x44
    uint8_t pad45[0xb];
    void* m50; // +0x50
    uint8_t pad58[0x4];
    unsigned char m5c; // +0x5c
    uint8_t pad5d[0xb];
    void* m68; // +0x68
    uint8_t pad70[0x4];
    unsigned char m74; // +0x74
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x1c];
    void* m38; // +0x38
    int m40; // +0x40
    uint8_t pad44[0xc];
    void* m50; // +0x50
    int m58; // +0x58
    uint8_t pad5c[0xc];
    void* m68; // +0x68
    int m70; // +0x70
};

void hclBuffer_op_assign(void*, void*, int, void*);

void hclBufferUtils_clampBuffer(Object* apArg1, int apArg2, int apArg3, Object2* apArg4)
{
    hclBuffer_op_assign(apArg4, apArg1, apArg3, apArg4);
    apArg4->m10 = ((uint8_t*)apArg1->m10 + ((unsigned __int64)(unsigned int)(apArg1->m1c * apArg2)));
    apArg4->m38 = ((uint8_t*)apArg1->m38 + ((unsigned __int64)(unsigned int)(apArg1->m44 * apArg2)));
    apArg4->m50 = ((uint8_t*)apArg1->m50 + ((unsigned __int64)(unsigned int)(apArg1->m5c * apArg2)));
    void* value3 = (uint8_t*)apArg1->m68 + ((unsigned __int64)(unsigned int)(apArg1->m74 * apArg2));
    apArg4->m18 = apArg3;
    apArg4->m40 = apArg3;
    apArg4->m58 = apArg3;
    apArg4->m70 = apArg3;
    apArg4->m68 = value3;
}
}   // namespace f4m_141e5fad0

// @f4 0x141e5fb60
// hkArray<hclDualQuaternion,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e5fb70 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e5fb70
