#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141eb0050
// hclBlendSomeVerticesOperator::hclBlendSomeVerticesOperator   hclblendsomeverticesoperatorcpu.cpp:20
namespace f4m_141eb0060 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
};

extern unsigned char DAT_142e858f8[];
extern unsigned char DAT_142e85968[];
void hkStringPtr_ctor(void*, int);
void hkStringPtr_op_assign(void*, const char*);

void* hclBlendSomeVerticesOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e858f8;
    hkStringPtr_ctor(&apArg1->m10, 0);
    (&apArg1->m18)[0] = 0xa;
    apArg1->m0 = DAT_142e85968;
    apArg1->m2c = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    hkStringPtr_op_assign(&apArg1->m10, "Blend Some Vertices");
    return apArg1;
}
}   // namespace f4m_141eb0060

// @f4 0x141eb00c0
// hclBlendSomeVerticesOperator::spuElfsSupported   hclblendsomeverticesoperatorcpu.cpp:67
namespace f4m_141eb00d0 {
class hclBlendSomeVerticesOperator;

unsigned int hclBlendSomeVerticesOperator_spuElfsSupported(const hclBlendSomeVerticesOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141eb00d0

// @f4 0x141eb00d0
// hclBlendSomeVerticesOperator::spuSupported   hclblendsomeverticesoperatorcpu.cpp:72
namespace f4m_141eb00e0 {
unsigned char* hclBlendSomeVerticesOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141eb00e0

// @f4 0x141eb00e0
// hclBlendSomeVerticesOperator::getBufferUsage   hclblendsomeverticesoperatorcpu.cpp:77
namespace f4m_141eb00f0 {
struct Context_141eb2190;

struct Owner_141eb00f0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint16_t* values;               
    int count;                      
    uint32_t unk2c;                 
    uint32_t field30;               
    uint32_t field34;               
    uint32_t field38;               
};

void hclBufferUsageTracker_flagVertexRead(void* context, uint32_t a, uint32_t b, uint8_t flag);
void hclBufferUsageTracker_flagVertexWritten(Context_141eb2190*,int,uint32_t,int);

void hclBlendSomeVerticesOperator_getBufferUsage(Owner_141eb00f0* owner, void* context)
{
    for (int index = 0; index < owner->count; ++index)
    {
        uint16_t value = *(uint16_t*)((uintptr_t)(index * 8) + (uintptr_t)owner->values);
        hclBufferUsageTracker_flagVertexRead(context, owner->field30, value, 0);
        hclBufferUsageTracker_flagVertexRead(context, owner->field34, value, 0);
        hclBufferUsageTracker_flagVertexWritten((Context_141eb2190*)context, owner->field38, value, 0);
    }
}
}   // namespace f4m_141eb00f0

// @f4 0x141eb0180
// hclBlendSomeVerticesOperator::getTransformSetUsage   hclblendsomeverticesoperatorcpu.cpp:62
namespace f4m_141eb0190 {
class hclBlendSomeVerticesOperator;

// src: RTTI (slot 8 of hclBlendSomeVerticesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclBlendSomeVerticesOperator_getTransformSetUsage(hclBlendSomeVerticesOperator* object)
{
}
}   // namespace f4m_141eb0190

// @f4 0x141eb0e40
// hclBlendSomeVerticesOperator::_blend_buffers<1>   hclblendsomeverticesoperator.inl:16
namespace f4m_141eb0e50 {
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
    bool isAligned() const { return (m_flags & 1) != 0; }
};
enum hclOperatorType : unsigned int;
class hclOperator : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    hkEnum<hclOperatorType, hkUint32> m_type;
};
class hclBlendSomeVerticesOperator : public hclOperator {
    struct BlendEntry {
        hkUint16 m_vertexIndex;
        float m_blendWeight;
    };
    hkArray<BlendEntry> m_blendEntries;

  protected:
    template <int Direction>
    __forceinline void _blend_vectors_simd(const hkUint8 *inputBufA, const hkUint8 *inputBufB,
                                           hkUint8 *outputBufC, hkUint8 strideA, hkUint8 strideB,
                                           hkUint8 strideC, const hkMatrix4f &cFromA,
                                           const hkMatrix4f &cFromB) const;
    template <int Direction>
    __forceinline void _blend_vectors(const hkUint8 *inputBufA, const hkUint8 *inputBufB,
                                      hkUint8 *outputBufC, hkUint8 strideA, hkUint8 strideB,
                                      hkUint8 strideC, const hkMatrix4f &cFromA,
                                      const hkMatrix4f &cFromB) const;

    template <int Direction>
    void _blend_buffers(const hclVectorBuffer &, const hclVectorBuffer &, hclVectorBuffer &,
                        const hkMatrix4f &, const hkMatrix4f &) const;
};

template <>
__forceinline void hclBlendSomeVerticesOperator::_blend_vectors_simd<1>(
    const hkUint8 *inputBufA, const hkUint8 *inputBufB, hkUint8 *outputBufC, hkUint8 strideA,
    hkUint8 strideB, hkUint8 strideC, const hkMatrix4f &cFromA, const hkMatrix4f &cFromB) const {
    for (unsigned i = 0, count = m_blendEntries.getSize(); i < count; ++i) {
        const hkArray<BlendEntry> &entries = m_blendEntries;
        const hkUint16 idx = entries[i].m_vertexIndex;
        hkVector4f &dst = *reinterpret_cast<hkVector4f *>(outputBufC + idx * strideC);
        const hkVector4f srcA =
            *reinterpret_cast<const hkVector4f *>(inputBufA + m_blendEntries[i].m_vertexIndex * strideA);
        const hkVector4f srcB =
            *reinterpret_cast<const hkVector4f *>(inputBufB + m_blendEntries[i].m_vertexIndex * strideB);
        hkVector4f va, vb;
        const hkSimdFloat32 xA = srcA.getComponent<0>();
        va.setMul(xA, cFromA.getColumn<0>());
        const hkSimdFloat32 yA = srcA.getComponent<1>();
        va.addMul(yA, cFromA.getColumn<1>());
        const hkSimdFloat32 zA = srcA.getComponent<2>();
        va.addMul(zA, cFromA.getColumn<2>());

        cFromB.transformDirection(srcB, vb);
        const float w = m_blendEntries[i].m_blendWeight;
        hkVector4f wa, wb;
        wa.setAll(w);
        wb.setAll(1.0f - w);
        dst.setMul(va, wa);
        dst.addMul(vb, wb);
    }
}

template <>
__forceinline void hclBlendSomeVerticesOperator::_blend_vectors<1>(
    const hkUint8 *inputBufA, const hkUint8 *inputBufB, hkUint8 *outputBufC, hkUint8 strideA,
    hkUint8 strideB, hkUint8 strideC, const hkMatrix4f &cFromA, const hkMatrix4f &cFromB) const {
    for (unsigned i = 0, count = m_blendEntries.getSize(); i < count; ++i) {
        const BlendEntry *data = m_blendEntries.begin();
        const hkUint16 idx = data[i].m_vertexIndex;
        const float *pa = reinterpret_cast<const float *>(inputBufA + idx * strideA);
        const float *pb = reinterpret_cast<const float *>(inputBufB + idx * strideB);
        float *pc = reinterpret_cast<float *>(outputBufC + idx * strideC);
        hkVector4f va, vb, ta, tb;
        va.set(pa[0], pa[1], pa[2], 0.0f);
        vb.set(pb[0], pb[1], pb[2], 0.0f);
        cFromA.transformDirection(va, ta);
        cFromB.transformDirection(vb, tb);
        const float w = m_blendEntries[i].m_blendWeight;
        pc[0] = ta(0) * w + tb(0) * (1.0f - w);
        pc[1] = ta(1) * w + tb(1) * (1.0f - w);
        pc[2] = ta(2) * w + tb(2) * (1.0f - w);
    }
}

// src: PC_PDB_2019 0x141eb0e50
template <>
void hclBlendSomeVerticesOperator::_blend_buffers<1>(const hclVectorBuffer &bufferA,
                                                     const hclVectorBuffer &bufferB,
                                                     hclVectorBuffer &bufferC, const hkMatrix4f &cFromA,
                                                     const hkMatrix4f &cFromB) const {
    const hkUint8 *a = static_cast<const hkUint8 *>(bufferA.m_bufferStart);
    hkUint8 sa = bufferA.m_stride;
    const hkUint8 *b = static_cast<const hkUint8 *>(bufferB.m_bufferStart);
    hkUint8 sb = bufferB.m_stride;
    hkUint8 *c = static_cast<hkUint8 *>(bufferC.m_bufferStart);
    hkUint8 sc = bufferC.m_stride;
    if (bufferA.isAligned() && bufferB.isAligned() && bufferC.isAligned()) {
        _blend_vectors_simd<1>(a, b, c, sa, sb, sc, cFromA, cFromB);
    } else {
        _blend_vectors<1>(a, b, c, sa, sb, sc, cFromA, cFromB);
    }
}
}   // namespace f4m_141eb0e50

// @f4 0x141eb1100
// hclBlendSomeVerticesOperator::_blend_buffers<0>   hclblendsomeverticesoperator.inl:16
namespace f4m_141eb1110 {
struct hclVectorBuffer {
  void *m_bufferStart;
  unsigned m_numElements;
  unsigned char m_stride;
  unsigned m_flags;
};
class hclOperator : public hkReferencedObject {
public:
  const char *m_name;
  unsigned m_type;
};
class hclBlendSomeVerticesOperator : public hclOperator {
  struct BlendEntry {
    hkUint16 m_vertexIndex;
    float m_blendWeight;
  };
  hkArray<BlendEntry> m_blendEntries;
  unsigned m_bufferIdx_A, m_bufferIdx_B, m_bufferIdx_C;
  hkBool m_blendNormals, m_blendTangents, m_blendBitangents;

protected:
  template <int Direction>
  __forceinline void
  _blend_vectors_simd(const hkUint8 *inputBufA, const hkUint8 *inputBufB,
                      hkUint8 *outputBufC, hkUint8 strideA, hkUint8 strideB,
                      hkUint8 strideC, const hkMatrix4f &cFromA,
                      const hkMatrix4f &cFromB) const;
  template <int Direction>
  __forceinline void
  _blend_vectors(const hkUint8 *inputBufA, const hkUint8 *inputBufB,
                 hkUint8 *outputBufC, hkUint8 strideA, hkUint8 strideB,
                 hkUint8 strideC, const hkMatrix4f &cFromA,
                 const hkMatrix4f &cFromB) const;

  template <int Direction>
  void _blend_buffers(const hclVectorBuffer &, const hclVectorBuffer &,
                      hclVectorBuffer &, const hkMatrix4f &,
                      const hkMatrix4f &) const;
};

template <>
__forceinline void hclBlendSomeVerticesOperator::_blend_vectors_simd<0>(
    const hkUint8 *inputBufA, const hkUint8 *inputBufB, hkUint8 *outputBufC,
    hkUint8 strideA, hkUint8 strideB, hkUint8 strideC, const hkMatrix4f &cFromA,
    const hkMatrix4f &cFromB) const {
  for (unsigned i = 0, count = m_blendEntries.getSize(); i < count; ++i) {
    const hkArray<BlendEntry> &entries = m_blendEntries;
    const BlendEntry *data = entries.begin();
    hkUint16 idx =
        hkAddByteOffsetConst(data, i * sizeof(BlendEntry))->m_vertexIndex;
    hkVector4f &dst =
        *reinterpret_cast<hkVector4f *>(outputBufC + idx * strideC);

    const hkVector4f srcA = *reinterpret_cast<const hkVector4f *>(
        inputBufA +
        hkUlong(
            hkAddByteOffsetConst(data, i * sizeof(BlendEntry))->m_vertexIndex) *
            strideA);
    const hkVector4f srcB = *reinterpret_cast<const hkVector4f *>(
        inputBufB +
        hkUlong(
            hkAddByteOffsetConst(data, i * sizeof(BlendEntry))->m_vertexIndex) *
            strideB);
    hkVector4f va, vb;
    cFromA.transformPosition(srcA, va);
    cFromB.transformPosition(srcB, vb);
    const float w = m_blendEntries[i].m_blendWeight;
    hkVector4f wa, wb;
    wa.setAll(w);
    wb.setAll(1.0f - w);
    dst.setMul(va, wa);
    dst.addMul(vb, wb);
  }
}

template <>
__forceinline void hclBlendSomeVerticesOperator::_blend_vectors<0>(
    const hkUint8 *inputBufA, const hkUint8 *inputBufB, hkUint8 *outputBufC,
    hkUint8 strideA, hkUint8 strideB, hkUint8 strideC, const hkMatrix4f &cFromA,
    const hkMatrix4f &cFromB) const {
  for (unsigned i = 0, count = m_blendEntries.getSize(); i < count; ++i) {
    const BlendEntry *data = m_blendEntries.begin();
    hkUint16 idx =
        hkAddByteOffsetConst(data, i * sizeof(BlendEntry))->m_vertexIndex;
    const float *pa =
        reinterpret_cast<const float *>(inputBufA + idx * strideA);
    const float *pb =
        reinterpret_cast<const float *>(inputBufB + idx * strideB);
    float *pc = reinterpret_cast<float *>(outputBufC + idx * strideC);
    hkVector4f va, vb, ta, tb;
    va.set(pa[0], pa[1], pa[2], 0.0f);
    vb.set(pb[0], pb[1], pb[2], 0.0f);
    cFromA.transformPosition(va, ta);
    cFromB.transformPosition(vb, tb);
    const float w =
        hkAddByteOffsetConst(m_blendEntries.begin(), i * sizeof(BlendEntry))
            ->m_blendWeight;
    pc[0] = ta(0) * w + tb(0) * (1.0f - w);
    pc[1] = ta(1) * w + tb(1) * (1.0f - w);
    pc[2] = ta(2) * w + tb(2) * (1.0f - w);
  }
}

// src: PC_PDB_2019 0x141eb1110
template <>
void hclBlendSomeVerticesOperator::_blend_buffers<0>(
    const hclVectorBuffer &bufferA, const hclVectorBuffer &bufferB,
    hclVectorBuffer &bufferC, const hkMatrix4f &cFromA,
    const hkMatrix4f &cFromB) const {
  const hkUint8 *a = static_cast<const hkUint8 *>(bufferA.m_bufferStart);
  hkUint8 sa = bufferA.m_stride;
  const hkUint8 *b = static_cast<const hkUint8 *>(bufferB.m_bufferStart);
  hkUint8 sb = bufferB.m_stride;
  hkUint8 *c = static_cast<hkUint8 *>(bufferC.m_bufferStart);
  hkUint8 sc = bufferC.m_stride;
  if ((bufferA.m_flags & 1) && (bufferB.m_flags & 1) && (bufferC.m_flags & 1)) {
    _blend_vectors_simd<0>(a, b, c, sa, sb, sc, cFromA, cFromB);
  } else {
    _blend_vectors<0>(a, b, c, sa, sb, sc, cFromA, cFromB);
  }
}
}   // namespace f4m_141eb1110

// @f4 0x141eb15a0
// hclBlendSomeVerticesOperator::_blend_vectors<0>   hclblendsomeverticesoperator.inl:43
namespace f4m_141eb15b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Cloth operator layout
class hclOperator : public hkReferencedObject
{
protected:
    hkStringPtr m_name;
    unsigned int m_operatorID;
    unsigned int m_type;
};

// src: PC_PDB_2019 layout
class hclBlendSomeVerticesOperator : public hclOperator
{
    // src: Vertex index and blend weight
    struct BlendEntry
    {
        hkUint16 m_vertexIndex;
        hkFloat32 m_blendWeight;
    };

    hkArray<BlendEntry, hkContainerHeapAllocator> m_blendEntries;
    unsigned int m_bufferIdx_A;
    unsigned int m_bufferIdx_B;
    unsigned int m_bufferIdx_C;
    hkBool m_blendNormals;
    hkBool m_blendTangents;
    hkBool m_blendBitangents;

protected:
    template <int IsDirection>
    void _blend_vectors(const unsigned char* inputBufA, const unsigned char* inputBufB,
                        unsigned char* outputBufC, unsigned char strideA, unsigned char strideB,
                        unsigned char strideC, const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const;
};

// src: PC_PDB_2019 0x141eb15b0
template <>
void hclBlendSomeVerticesOperator::_blend_vectors<0>(
    const unsigned char* inputBufA, const unsigned char* inputBufB, unsigned char* outputBufC,
    unsigned char strideA, unsigned char strideB, unsigned char strideC,
    const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const
{
    const unsigned int numEntries = static_cast<unsigned int>(m_blendEntries.getSize());
    for (unsigned int i = 0; i < numEntries; ++i)
    {
        const BlendEntry& entry = m_blendEntries[i];
        const int vertexIndex = entry.m_vertexIndex;
        const float* sourceA = reinterpret_cast<const float*>(inputBufA + strideA * vertexIndex);
        const float* sourceB = reinterpret_cast<const float*>(inputBufB + strideB * vertexIndex);
        float* destination = reinterpret_cast<float*>(outputBufC + strideC * vertexIndex);

        hkVector4f positionA;
        hkVector4f positionB;
        positionA.set(sourceA[0], sourceA[1], sourceA[2], 0.0f);
        positionB.set(sourceB[0], sourceB[1], sourceB[2], 0.0f);

        hkVector4f transformedA;
        hkVector4f transformedB;
        cFromA.transformPosition(positionA, transformedA);
        cFromB.transformPosition(positionB, transformedB);

        const float weightA = entry.m_blendWeight;
        destination[0] = weightA * transformedA(0) + (1.0f - weightA) * transformedB(0);
        destination[1] = weightA * transformedA(1) + (1.0f - weightA) * transformedB(1);
        destination[2] = weightA * transformedA(2) + (1.0f - weightA) * transformedB(2);
    }
}
}   // namespace f4m_141eb15b0

// @f4 0x141eb1770
// hclBlendSomeVerticesOperator::_blend_vectors_simd<1>   hclblendsomeverticesoperator.inl:71
namespace f4m_141eb1780 {
class hclOperator : public hkReferencedObject
{
protected:
    hkStringPtr m_name;
    unsigned int m_operatorID;
    unsigned int m_type;
};

class hclBlendSomeVerticesOperator : public hclOperator
{
public:
    struct BlendEntry
    {
        hkUint16 m_vertexIndex;
        hkReal m_blendWeight;
    };

protected:
    template <int TYPE>
    void _blend_vectors_simd(const hkUint8* inputBufA, const hkUint8* inputBufB, hkUint8* outputBufC,
        hkUint8 strideA, hkUint8 strideB, hkUint8 strideC, const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const;

public:
    hkArray<BlendEntry, hkContainerHeapAllocator> m_blendEntries;
    unsigned int m_bufferIdx_A;
    unsigned int m_bufferIdx_B;
    unsigned int m_bufferIdx_C;
    hkBool m_blendNormals;
    hkBool m_blendTangents;
    hkBool m_blendBitangents;
};

// src: PC_PDB_2019 0x141eb1780
template <>
void hclBlendSomeVerticesOperator::_blend_vectors_simd<1>(const hkUint8* inputBufA, const hkUint8* inputBufB, hkUint8* outputBufC,
    hkUint8 strideA, hkUint8 strideB, hkUint8 strideC, const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const
{
    const hkUint32 numEntries = m_blendEntries.getSize();
    for (hkUint32 i = 0; i < numEntries; ++i)
    {
        const hkUint16 vertexIndex = m_blendEntries[i].m_vertexIndex;

        hkVector4f& vC = *reinterpret_cast<hkVector4f*>(outputBufC + vertexIndex * strideC);
        const hkVector4f vA = *reinterpret_cast<const hkVector4f*>(inputBufA + vertexIndex * strideA);
        const hkVector4f vB = *reinterpret_cast<const hkVector4f*>(inputBufB + vertexIndex * strideB);

        hkVector4f cA;
        cFromA.transformDirection(vA, cA);
        hkVector4f cB;
        cFromB.transformDirection(vB, cB);

        const hkReal weightA = m_blendEntries[i].m_blendWeight;
        vC.setMul(cA, hkSimdFloat32(weightA));
        vC.addMul(cB, hkSimdFloat32(1.0f - weightA));
    }
}
}   // namespace f4m_141eb1780

// @f4 0x141eb18c0
// hclBlendSomeVerticesOperator::_blend_vectors_simd<0>   hclblendsomeverticesoperator.inl:71
namespace f4m_141eb18d0 {
class hclOperator : public hkReferencedObject
{
protected:
    hkStringPtr m_name;
    unsigned int m_operatorID;
    unsigned int m_type;
};

class hclBlendSomeVerticesOperator : public hclOperator
{
public:
    struct BlendEntry
    {
        hkUint16 m_vertexIndex;
        hkReal m_blendWeight;
    };

protected:
    template <int TYPE>
    void _blend_vectors_simd(const hkUint8* inputBufA, const hkUint8* inputBufB, hkUint8* outputBufC,
        hkUint8 strideA, hkUint8 strideB, hkUint8 strideC, const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const;

public:
    hkArray<BlendEntry, hkContainerHeapAllocator> m_blendEntries;
    unsigned int m_bufferIdx_A;
    unsigned int m_bufferIdx_B;
    unsigned int m_bufferIdx_C;
    hkBool m_blendNormals;
    hkBool m_blendTangents;
    hkBool m_blendBitangents;
};

// src: PC_PDB_2019 0x141eb18d0
template <>
void hclBlendSomeVerticesOperator::_blend_vectors_simd<0>(const hkUint8* inputBufA, const hkUint8* inputBufB, hkUint8* outputBufC,
    hkUint8 strideA, hkUint8 strideB, hkUint8 strideC, const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const
{
    const hkUint32 numEntries = m_blendEntries.getSize();
    for (hkUint32 i = 0; i < numEntries; ++i)
    {
        const hkUint16 vertexIndex = m_blendEntries[i].m_vertexIndex;

        hkVector4f& vC = *reinterpret_cast<hkVector4f*>(outputBufC + vertexIndex * strideC);
        const hkVector4f vA = *reinterpret_cast<const hkVector4f*>(inputBufA + vertexIndex * strideA);
        const hkVector4f vB = *reinterpret_cast<const hkVector4f*>(inputBufB + vertexIndex * strideB);

        hkVector4f cA;
        cFromA.transformPosition(vA, cA);
        hkVector4f cB;
        cFromB.transformPosition(vB, cB);

        const hkReal weightA = m_blendEntries[i].m_blendWeight;
        vC.setMul(cA, hkSimdFloat32(weightA));
        vC.addMul(cB, hkSimdFloat32(1.0f - weightA));
    }
}
}   // namespace f4m_141eb18d0
