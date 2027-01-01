#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e2f820
// hclUpdateSomeVertexFramesOperator::hclUpdateSomeVertexFramesOperator   hclupdatesomevertexframesoperatorcpu.cpp:35
namespace f4m_141e2f830 {
extern "C" {
extern void* DAT_142e858f8[];
extern void* DAT_142e8f6c8[];
}

void hkStringPtr_ctor(void*, int);
void hkStringPtr_op_assign(void*, const char*);

struct Object
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    uint8_t m10;
    uint8_t pad11[0x7];
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    int m28;
    uint32_t m2c;
    void* m30;
    int m38;
    uint32_t m3c;
    void* m40;
    int m48;
    uint32_t m4c;
    void* m50;
    int m58;
    uint32_t m5c;
    void* m60;
    int m68;
    uint32_t m6c;
    void* m70;
    int m78;
    uint32_t m7c;
    void* m80;
    int m88;
    uint32_t m8c;
    void* m90;
    int m98;
    uint32_t m9c;
    void* ma0;
    int ma8;
    uint32_t mac;
    int mb0;
    uint8_t padb4[0x4];
    uint8_t mb8;
    uint8_t mb8_hi;
    uint8_t mba;
};

void* hclUpdateSomeVertexFramesOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001u;
    apArg1->m0 = DAT_142e858f8;
    hkStringPtr_ctor(&apArg1->m10, 0);
    apArg1->m18 = 0xd;
    apArg1->m0 = DAT_142e8f6c8;
    (&apArg1->m2c)[0] = 0x80000000u;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000u;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    (&apArg1->m4c)[0] = 0x80000000u;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m5c)[0] = 0x80000000u;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m6c)[0] = 0x80000000u;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    (&apArg1->m7c)[0] = 0x80000000u;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    (&apArg1->m8c)[0] = 0x80000000u;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    (&apArg1->m9c)[0] = 0x80000000u;
    apArg1->ma0 = 0;
    apArg1->ma8 = 0;
    (&apArg1->mac)[0] = 0x80000000u;
    apArg1->mb0 = 0;
    (&apArg1->mb8)[0] = 1;
    (&apArg1->mb8_hi)[0] = 1;
    apArg1->mba = 1;
    hkStringPtr_op_assign(&apArg1->m10, "Update Some Vertex Frames");
    return apArg1;
}
}   // namespace f4m_141e2f830

// @f4 0x141e2f930
// hclUpdateSomeVertexFramesOperator::spuElfsSupported   hclupdatesomevertexframesoperatorcpu.cpp:757
namespace f4m_141e2f940 {
class hclUpdateSomeVertexFramesOperator;

unsigned int hclUpdateSomeVertexFramesOperator_spuElfsSupported(const hclUpdateSomeVertexFramesOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e2f940

// @f4 0x141e2f940
// hclUpdateSomeVertexFramesOperator::spuSupported   hclupdatesomevertexframesoperatorcpu.cpp:763
namespace f4m_141e2f950 {
extern const float DAT_142c5a81c;
struct hkBool { char m_bool; };

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclClothInstance;

struct hclOperator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    char m_pad[24];
};

struct hclUpdateSomeVertexFramesOperator : hclOperator
{
    hkArray<char[12]> m_involvedTriangles;
    hkArray<unsigned short> m_involvedVertices;
    hkArray<unsigned short> m_selectionVertexToInvolvedVertex;
    hkArray<unsigned short> m_involvedVertexToNormalID;
    hkArray<unsigned char> m_triangleFlips;
    hkArray<unsigned short> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle;
    hkArray<float> m_tangentEdgeSinAngle;
    hkArray<float> m_biTangentFlip;
    unsigned int m_bufferIdx;
    unsigned int m_numUniqueNormalIDs;
    hkBool m_updateNormals;
    hkBool m_updateTangents;
    hkBool m_updateBiTangents;

    virtual hkBool spuSupported(const hclClothInstance*) const;
};

// src: PC_PDB_2019 0x141e2f950
hkBool hclUpdateSomeVertexFramesOperator::spuSupported(const hclClothInstance*) const
{
    int normalsSize = 0;
    int tangentsSize = 0;
    if (m_updateNormals.m_bool)
    {
        int sz = m_involvedVertexToNormalID.m_size
               + 2 * (m_involvedVertices.m_size + m_selectionVertexToInvolvedVertex.m_size + 4 * (m_numUniqueNormalIDs + 0x540))
               + 3 * m_involvedTriangles.m_size;
        normalsSize = (int)((float)(m_triangleFlips.m_size + 2 * sz) * DAT_142c5a81c);
    }
    if (m_updateTangents.m_bool)
    {
        int sz = 4 * (m_tangentEdgeSinAngle.m_size + m_tangentEdgeCosAngle.m_size + m_referenceVertices.m_size
                      + m_selectionVertexToInvolvedVertex.m_size + m_involvedVertices.m_size) + 0x8400;
        if (m_updateBiTangents.m_bool)
            sz += 4 * m_biTangentFlip.m_size + 0x3800;
        tangentsSize = (int)((float)sz * DAT_142c5a81c);
    }
    int total = normalsSize > tangentsSize ? normalsSize : tangentsSize;
    hkBool result;
    result.m_bool = (unsigned)total <= 0x1e000;
    return result;
}
}   // namespace f4m_141e2f950

// @f4 0x141e2fa20
// hclUpdateSomeVertexFramesOperator::getBufferUsage   hclupdatesomevertexframesoperatorcpu.cpp:41
namespace f4m_141e2fa30 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    int m28;
    uint8_t pad2c[0x4];
    void* m30;
    uint8_t pad38[0x8];
    void* m40;
    int m48;
    uint8_t pad4c[0x64];
    int mb0;
    uint8_t padb4[0x4];
    unsigned char mb8;
    unsigned char mb9;
    unsigned char mba;
};

void* hclBufferUsageTracker_flagVertexRead(void*, int, int, int);
void* hclBufferUsageTracker_flagVertexWritten(void*, int, int, int);

void hclUpdateSomeVertexFramesOperator_getBufferUsage(Object* apArg1, void* apArg2)
{
    if (apArg1->mb8 != 0)
    {
        int value6 = 0;
        if (apArg1->m28 > 0)
        {
            __int64 cur = 0;
            do
            {
                void* value3 = (uint8_t*)apArg1->m20 + cur;
                __int64 cur3 = 0;
                do
                {
                    hclBufferUsageTracker_flagVertexRead(apArg2, apArg1->mb0, ((unsigned short*)value3)[cur3], 0);
                    cur3 = cur3 + 1;
                } while (cur3 < 3);
                cur = cur + 6;
                value6 = value6 + 1;
            } while (value6 < apArg1->m28);
        }
    }
    int value18 = 0;
    if (apArg1->m48 > 0)
    {
        int cur4 = 0;
        __int64 cur5 = 0;
        int value11;
        do
        {
            value11 = ((unsigned short*)apArg1->m30)[(unsigned int)(*(unsigned short*)((uint8_t*)apArg1->m40 + cur5))];
            if (apArg1->mb8 != 0)
            {
                int value9 = ((unsigned short*)apArg1->m30)[(unsigned int)(*(unsigned short*)((uint8_t*)apArg1->m40 + cur5))];
                hclBufferUsageTracker_flagVertexWritten(apArg2, apArg1->mb0, ((unsigned short*)apArg1->m30)[(unsigned int)(*(unsigned short*)((uint8_t*)apArg1->m40 + cur5))], 1);
                value11 = value9;
            }
            if (apArg1->mb9 != 0)
            {
                hclBufferUsageTracker_flagVertexRead(apArg2, apArg1->mb0, value11, 0);
                hclBufferUsageTracker_flagVertexRead(apArg2, apArg1->mb0, value11, 1);
                hclBufferUsageTracker_flagVertexWritten(apArg2, apArg1->mb0, value11, 2);
            }
            if (apArg1->mba != 0)
            {
                hclBufferUsageTracker_flagVertexRead(apArg2, apArg1->mb0, value11, 0);
                hclBufferUsageTracker_flagVertexRead(apArg2, apArg1->mb0, value11, 1);
                hclBufferUsageTracker_flagVertexWritten(apArg2, apArg1->mb0, value11, 3);
            }
            cur4 = cur4 + 1;
            cur5 = cur5 + 2;
        } while (cur4 < apArg1->m48);
        value18 = cur4;
    }
}
}   // namespace f4m_141e2fa30

// @f4 0x141e2fbb0
// hclUpdateSomeVertexFramesOperator::getTransformSetUsage   hclupdatesomevertexframesoperatorcpu.cpp:81
namespace f4m_141e2fbc0 {
class hclUpdateSomeVertexFramesOperator;

// src: RTTI (slot 8 of hclUpdateSomeVertexFramesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclUpdateSomeVertexFramesOperator_getTransformSetUsage(hclUpdateSomeVertexFramesOperator* object)
{
}
}   // namespace f4m_141e2fbc0

// @f4 0x141e2fbc0
// hclUpdateSomeVertexFramesOperator::executeCpu   hclupdatesomevertexframesoperatorcpu.cpp:88
namespace f4m_141e2fbd0 {
struct Object_141e2fbd0
{
    uint8_t unk00[0x20];       
    uint8_t inputAIsSimd;      
    uint8_t unk21[0x27];       
    uint8_t inputBIsSimd;      
    uint8_t unk49[0x7];        
    void* inputBBuffer;        
    uint8_t unk58[0x8];        
    uint8_t outputAIsSimd;     
    uint8_t unk61[0x7];        
    void* outputBBuffer;       
    uint8_t unk70[0x8];        
    uint8_t outputBIsSimd;     
};

struct Operator_141e2fbd0
{
    uint8_t unk00[0xb8];       
    uint8_t singleInput;       
    uint8_t dualInput;         
    uint8_t dualOutput;        
};

void hclUpdateSomeVertexFramesOperator_execute_N(Operator_141e2fbd0* op, Object_141e2fbd0* buffer);
void hclUpdateSomeVertexFramesOperator_execute_N_2(Operator_141e2fbd0* op, Object_141e2fbd0* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB(Operator_141e2fbd0* op, Object_141e2fbd0* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_2(Operator_141e2fbd0* op, Object_141e2fbd0* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_3(Operator_141e2fbd0* op, Object_141e2fbd0* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_4(Operator_141e2fbd0* op, Object_141e2fbd0* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_5(Operator_141e2fbd0* op, Object_141e2fbd0* buffer);
void hclUpdateSomeVertexFramesOperator_execute_T(Operator_141e2fbd0* op, Object_141e2fbd0* buffer);
void hclUpdateSomeVertexFramesOperator_execute_T_2(Operator_141e2fbd0* op, Object_141e2fbd0* buffer);
void hclUpdateSomeVertexFramesOperator_execute_T_3(Operator_141e2fbd0* op, Object_141e2fbd0* buffer);
void hclUpdateSomeVertexFramesOperator_execute_T_4(Operator_141e2fbd0* op, Object_141e2fbd0* buffer);

static inline uint8_t AppendFlag_141e2fbd0(uint8_t index, uint8_t flag)
{
    return static_cast<uint8_t>(index * 2 + flag);
}

void hclUpdateSomeVertexFramesOperator_executeCpu(Operator_141e2fbd0* op, Object_141e2fbd0* buffer)
{
    uint8_t simdA = buffer->inputAIsSimd & 1;
    uint8_t simdB = buffer->inputBIsSimd & 1;

    if (op->singleInput)
    {
        uint8_t index = AppendFlag_141e2fbd0(simdA, simdB);
        switch (index)
        {
        case 0: hclUpdateSomeVertexFramesOperator_execute_N_2(op, buffer); break;
        case 1: hclUpdateSomeVertexFramesOperator_execute_N_2(op, buffer); break;
        case 2: hclUpdateSomeVertexFramesOperator_execute_N_2(op, buffer); break;
        case 3: hclUpdateSomeVertexFramesOperator_execute_N(op, buffer); break;
        }
    }

    if (!op->dualInput || !buffer->inputBBuffer)
        return;

    uint8_t simdC = buffer->outputAIsSimd & 1;

    if (op->dualOutput && buffer->outputBBuffer)
    {
        uint8_t index = simdA;
        index = AppendFlag_141e2fbd0(index, simdB);
        index = AppendFlag_141e2fbd0(index, simdC);
        index = AppendFlag_141e2fbd0(index, buffer->outputBIsSimd & 1);
        switch (index)
        {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
            hclUpdateSomeVertexFramesOperator_execute_TB(op, buffer);
            break;
        case 8: case 9: case 10:
            hclUpdateSomeVertexFramesOperator_execute_TB_2(op, buffer);
            break;
        case 11:
            hclUpdateSomeVertexFramesOperator_execute_TB_3(op, buffer);
            break;
        case 12: case 13: case 14:
            hclUpdateSomeVertexFramesOperator_execute_TB_4(op, buffer);
            break;
        case 15:
            hclUpdateSomeVertexFramesOperator_execute_TB_5(op, buffer);
            break;
        }
    }
    else
    {
        uint8_t index = simdA;
        index = AppendFlag_141e2fbd0(index, simdB);
        index = AppendFlag_141e2fbd0(index, simdC);
        switch (index)
        {
        case 0: case 1: case 2: case 3:
            hclUpdateSomeVertexFramesOperator_execute_T(op, buffer);
            break;
        case 4: case 5:
            hclUpdateSomeVertexFramesOperator_execute_T_2(op, buffer);
            break;
        case 6:
            hclUpdateSomeVertexFramesOperator_execute_T_3(op, buffer);
            break;
        case 7:
            hclUpdateSomeVertexFramesOperator_execute_T_4(op, buffer);
            break;
        }
    }
}
}   // namespace f4m_141e2fbd0

// @f4 0x141e2fe00
// hclNormalsFlipper::flip_8_normals   hclnormalsflipper.inl:215
namespace f4m_141e2fe10 {
extern __declspec(align(16)) const hkInt32 DAT_142c66af0[4];

class hclNormalsFlipper {
public:
    static void hclNormalsFlipper_flip_8_normals(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                               hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7);
};

// src: PC_PDB_2019 0x141ebf770
void hclNormalsFlipper::hclNormalsFlipper_flip_8_normals(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                                       hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7)
{
    const hkVector4f& one = hkVector4f::getConstant<HK_QUADREAL_1>();
    const hkQuadFloat32 twoQuad = *(__m128*)DAT_142c66af0;
    hkVector4f two; two.m_quad = twoQuad;

    hkVector4f f0; f0.setAll(hkFloat32(byte_flip >> 7));
    hkVector4f f1; f1.setAll(hkFloat32((byte_flip >> 6) & 1));
    hkVector4f f2; f2.setAll(hkFloat32((byte_flip >> 5) & 1));
    hkVector4f f3; f3.setAll(hkFloat32((byte_flip >> 4) & 1));
    hkVector4f f4; f4.setAll(hkFloat32((byte_flip >> 3) & 1));
    hkVector4f f5; f5.setAll(hkFloat32((byte_flip >> 2) & 1));
    hkVector4f f6; f6.setAll(hkFloat32((byte_flip >> 1) & 1));
    hkVector4f f7; f7.setAll(hkFloat32(byte_flip & 1));

    f0.mul(two); f0.setSub(one, f0);
    f1.mul(two); f1.setSub(one, f1);
    f2.mul(two); f2.setSub(one, f2);
    f3.mul(two); f3.setSub(one, f3);
    f4.mul(two); f4.setSub(one, f4);
    f5.mul(two); f5.setSub(one, f5);
    f6.mul(two); f6.setSub(one, f6);
    f7.mul(two); f7.setSub(one, f7);

    N0.mul(f0);
    N1.mul(f1);
    N2.mul(f2);
    N3.mul(f3);
    N4.mul(f4);
    N5.mul(f5);
    N6.mul(f6);
    N7.mul(f7);
}
}   // namespace f4m_141e2fe10

// @f4 0x141e32520
// hclUpdateSomeVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput,SimdVertexFrameUpdateInput,FloatVertexFrameUpdateOutput>   hclupdatesomevertexframesoperatorcpu.cpp:461
namespace f4m_141e32530 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
  protected:
    hkStringPtr m_name;
    hkEnum<hclOperatorType, unsigned> m_type;
};
class SimdVertexFrameUpdateInput {
  public:
    static __forceinline const hkVector4f &read(const hclVectorBuffer &buffer, unsigned vertex) {
        const char *start = static_cast<const char *>(buffer.m_bufferStart);
        return *reinterpret_cast<const hkVector4f *>(start + hkUlong(vertex) * buffer.m_stride);
    }
    static __forceinline hkVector4f copy(const hclVectorBuffer &buffer, unsigned vertex) {
        return *reinterpret_cast<const hkVector4f *>(static_cast<const char *>(buffer.m_bufferStart) +
                                                     hkUlong(vertex) * buffer.m_stride);
    }
};
class FloatVertexFrameUpdateOutput {
  public:
    static __forceinline void write(const hclVectorBuffer &buffer, int vertex, const hkVector4f &tangent) {
        char *dst = static_cast<char *>(buffer.m_bufferStart) + vertex * buffer.m_stride;
        tangent.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float *>(dst));
    }
};
class hclUpdateSomeVertexFramesOperator : public hclOperator {
  protected:
    struct Triangle {
        hkUint16 m_indices[3];
    };
    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices, m_selectionVertexToInvolvedVertex, m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle, m_tangentEdgeSinAngle, m_biTangentFlip;
    hkUint32 m_bufferIdx, m_numUniqueNormalIDs;
    hkBool m_updateNormals, m_updateTangents, m_updateBiTangents;
    __forceinline void rotateTangent(hkVector4f &tangent, const hkVector4f &edge, hkLong index) const {
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[index]));
        const hkSimdFloat32 cosine =
            hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[index]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
    }
    template <class Position, class Normal, class Tangent> void _execute_T(hclBuffer &meshInOut) const;
};

static __forceinline void projectOntoPlane(hkVector4f &edge, const hkVector4f &normal) {
    hkVector4f projection;
    projection.setDot<3>(edge, normal);
    edge.subMul(normal, hkSimdFloat32::fromFloat(projection(0)));
}

static __forceinline void crossTangent(hkVector4f &tangent, hkVector4f &normal, const hkVector4f &edge) {
    tangent.setPermutation<hkVectorPermutation::YZXW>(edge);
    tangent.mul(normal);
    normal.setPermutation<hkVectorPermutation::YZXW>(normal);
    tangent.subMul(normal, edge);
    tangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
}

// src: PC_PDB_2019 0x141e32530
template <class Position, class Normal, class Tangent>
void hclUpdateSomeVertexFramesOperator::_execute_T(hclBuffer &meshInOut) const {
    hkMonitorStream::getInstance().timer("TtUpdate Some Vertex Frames (T)");
    const hclVectorBuffer positionsPlug = meshInOut.m_positions;
    const hclVectorBuffer normalsPlug = meshInOut.m_normals;
    const hclVectorBuffer tangentsPlug = meshInOut.m_tangents;
    int i = 0;
    const int groups = m_selectionVertexToInvolvedVertex.getSize() / 4;
    for (int group = 0; group < groups; ++group, i += 4) {
        const hkLong start = i;
        const hkLong second = start + 1, third = start + 2, fourth = start + 3;
        hkVector4f edge0, edge1, edge2, edge3, tangent0, tangent1, tangent2, tangent3;
        hkUint16 vertex[4];
        vertex[0] = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        vertex[1] = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[second]];
        vertex[2] = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[third]];
        vertex[3] = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[fourth]];
        hkVector4f normal0 = Normal::copy(normalsPlug, vertex[0]);
        hkVector4f normal1 = Normal::copy(normalsPlug, vertex[1]);
        hkVector4f normal2 = Normal::copy(normalsPlug, vertex[2]);
        hkVector4f normal3 = Normal::copy(normalsPlug, vertex[3]);
        edge0.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                     Position::read(positionsPlug, vertex[0]));
        edge1.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[second]),
                     Position::read(positionsPlug, vertex[1]));
        edge2.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[third]),
                     Position::read(positionsPlug, vertex[2]));
        edge3.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[fourth]),
                     Position::read(positionsPlug, vertex[3]));
        projectOntoPlane(edge0, normal0);
        projectOntoPlane(edge1, normal1);
        projectOntoPlane(edge2, normal2);
        projectOntoPlane(edge3, normal3);
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        crossTangent(tangent0, normal0, edge0);
        crossTangent(tangent1, normal1, edge1);
        crossTangent(tangent2, normal2, edge2);
        crossTangent(tangent3, normal3, edge3);
        rotateTangent(tangent0, edge0, start);
        rotateTangent(tangent1, edge1, second);
        rotateTangent(tangent2, edge2, third);
        rotateTangent(tangent3, edge3, fourth);
        Tangent::write(tangentsPlug, vertex[0], tangent0);
        Tangent::write(tangentsPlug, vertex[1], tangent1);
        Tangent::write(tangentsPlug, vertex[2], tangent2);
        Tangent::write(tangentsPlug, vertex[3], tangent3);
    }
    const hkUint8 selectionCountLow = hkUint8(m_selectionVertexToInvolvedVertex.getSize());
    const int remaining = hkUint8(selectionCountLow % 4);
    for (hkUint8 j = 0; j < remaining; ++j, ++i) {
        const hkLong start = i;
        hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        hkVector4f normal = Normal::copy(normalsPlug, vertex);
        hkVector4f edge, tangent;
        edge.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                    Position::read(positionsPlug, vertex));
        projectOntoPlane(edge, normal);
        edge.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        crossTangent(tangent, normal, edge);
        const hkSimdFloat32 cosine =
            hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[start]));
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[start]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
        Tangent::write(tangentsPlug, vertex, tangent);
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
template void
hclUpdateSomeVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput, SimdVertexFrameUpdateInput,
                                              FloatVertexFrameUpdateOutput>(hclBuffer &) const;
}   // namespace f4m_141e32530

// @f4 0x141e32cb0
// hclUpdateSomeVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput,SimdVertexFrameUpdateInput,SimdVertexFrameUpdateOutput>   hclupdatesomevertexframesoperatorcpu.cpp:461
namespace f4m_141e32cc0 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
    const void *simdAddress(hkUlong vertex) const {
        const char *start = static_cast<const char *>(m_bufferStart);
        return start + vertex * m_stride;
    }
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
  protected:
    hkStringPtr m_name;
    hkEnum<hclOperatorType, unsigned> m_type;
};
class SimdVertexFrameUpdateInput {
  public:
    static __forceinline const hkVector4f &read(const hclVectorBuffer &buffer, unsigned vertex) {
        return *reinterpret_cast<const hkVector4f *>(buffer.simdAddress(vertex));
    }
};
class SimdVertexFrameUpdateOutput {
  public:
    static __forceinline void write(const hclVectorBuffer &buffer, unsigned vertex,
                                    const hkVector4f &tangent) {
        char *start = static_cast<char *>(buffer.m_bufferStart);
        const hkUlong offset = hkUlong(vertex) * buffer.m_stride;
        char *dst = start + offset;
        reinterpret_cast<hkVector4f *>(dst)->m_quad = tangent.m_quad;
    }
};
class hclUpdateSomeVertexFramesOperator : public hclOperator {
  protected:
    struct Triangle {
        hkUint16 m_indices[3];
    };
    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices, m_selectionVertexToInvolvedVertex, m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle, m_tangentEdgeSinAngle, m_biTangentFlip;
    hkUint32 m_bufferIdx, m_numUniqueNormalIDs;
    hkBool m_updateNormals, m_updateTangents, m_updateBiTangents;
    __forceinline void rotateTangents(const hkArray<float> &cosines, hkVector4f *tangent,
                                      const hkVector4f &edge0, const hkVector4f &edge1,
                                      const hkVector4f &edge2, const hkVector4f &edge3, hkLong start) const {
        const hkLong second = start + 1, third = start + 2, fourth = start + 3;
        const float *sinAngles = m_tangentEdgeSinAngle.begin();
        const float *cosAngles = cosines.begin();
        const hkSimdFloat32 sine1 = hkSimdFloat32::fromFloat(sinAngles[second]);
        const hkSimdFloat32 cosine1 = hkSimdFloat32::fromFloat(cosAngles[second]);
        tangent[1].mul(sine1);
        tangent[1].addMul(edge1, cosine1);
        const hkSimdFloat32 sine2 = hkSimdFloat32::fromFloat(sinAngles[third]);
        const hkSimdFloat32 cosine2 = hkSimdFloat32::fromFloat(cosAngles[third]);
        tangent[2].mul(sine2);
        tangent[2].addMul(edge2, cosine2);
        const hkSimdFloat32 sine3 = hkSimdFloat32::fromFloat(sinAngles[fourth]);
        const hkSimdFloat32 cosine3 = hkSimdFloat32::fromFloat(cosAngles[fourth]);
        tangent[3].mul(sine3);
        tangent[3].addMul(edge3, cosine3);
        const hkSimdFloat32 sine0 = hkSimdFloat32::fromFloat(sinAngles[start]);
        const hkSimdFloat32 cosine0 = hkSimdFloat32::fromFloat(cosAngles[start]);
        tangent[0].mul(sine0);
        tangent[0].addMul(edge0, cosine0);
    }
    template <class Position, class Normal, class Tangent> void _execute_T(hclBuffer &meshInOut) const;
};

static __forceinline void projectOntoPlane(hkVector4f &edge, const hkVector4f &normal) {
    hkVector4f projection;
    projection.setDot<3>(edge, normal);
    edge.subMul(normal, hkSimdFloat32::fromFloat(projection(0)));
}

// src: PC_PDB_2019 0x141e32cc0
template <class Position, class Normal, class Tangent>
void hclUpdateSomeVertexFramesOperator::_execute_T(hclBuffer &meshInOut) const {
    hkMonitorStream::getInstance().timer("TtUpdate Some Vertex Frames (T)");
    const hclVectorBuffer positionsPlug = meshInOut.m_positions;
    const hclVectorBuffer normalsPlug = meshInOut.m_normals;
    const hclVectorBuffer tangentsPlug = meshInOut.m_tangents;
    int i = 0;
    const int groups = m_selectionVertexToInvolvedVertex.getSize() / 4;
    for (int group = 0; group < groups; ++group, i += 4) {
        const hkArray<hkUint16> &selectionMap = m_selectionVertexToInvolvedVertex;
        const hkArray<float> &cosines = m_tangentEdgeCosAngle;
        const hkLong start = i;
        const hkLong second = start + 1, third = start + 2, fourth = start + 3;
        unsigned vertex[4];
        hkVector4f edge0, edge1, edge2, edge3, tangent[4];
        vertex[0] = m_involvedVertices[selectionMap.begin()[start]];
        vertex[1] = m_involvedVertices[selectionMap.begin()[second]];
        vertex[2] = m_involvedVertices[selectionMap.begin()[third]];
        vertex[3] = m_involvedVertices[selectionMap.begin()[fourth]];
        const hkVector4f normal0 = Normal::read(normalsPlug, vertex[0]);
        tangent[1] = Normal::read(normalsPlug, vertex[1]);
        const hkVector4f normal2 = Normal::read(normalsPlug, vertex[2]);
        const hkVector4f normal3 = Normal::read(normalsPlug, vertex[3]);
        edge0.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                     Position::read(positionsPlug, vertex[0]));
        edge1.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[second]),
                     Position::read(positionsPlug, vertex[1]));
        edge2.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[third]),
                     Position::read(positionsPlug, vertex[2]));
        edge3.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[fourth]),
                     Position::read(positionsPlug, vertex[3]));
        projectOntoPlane(edge0, normal0);
        projectOntoPlane(edge1, tangent[1]);
        projectOntoPlane(edge2, normal2);
        projectOntoPlane(edge3, normal3);
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent[0].setCross(normal0, edge0);
        tangent[1].setCross(tangent[1], edge1);
        tangent[2].setCross(normal2, edge2);
        tangent[3].setCross(normal3, edge3);
        rotateTangents(cosines, tangent, edge0, edge1, edge2, edge3, start);
        Tangent::write(tangentsPlug, vertex[0], tangent[0]);
        Tangent::write(tangentsPlug, vertex[1], tangent[1]);
        Tangent::write(tangentsPlug, vertex[2], tangent[2]);
        Tangent::write(tangentsPlug, vertex[3], tangent[3]);
    }
    const hkUint8 selectionCountLow = hkUint8(m_selectionVertexToInvolvedVertex.getSize());
    const int remaining = hkUint8(selectionCountLow % 4);
    for (hkUint8 j = 0; j < remaining; ++j, ++i) {
        const hkLong start = i;
        hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        hkVector4f normal = Normal::read(normalsPlug, vertex);
        hkVector4f edge, tangent;
        edge.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                    Position::read(positionsPlug, vertex));
        projectOntoPlane(edge, normal);
        edge.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent.setPermutation<hkVectorPermutation::YZXW>(edge);
        tangent.mul(normal);
        normal.setPermutation<hkVectorPermutation::YZXW>(normal);
        tangent.subMul(normal, edge);
        tangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[start]));
        const hkSimdFloat32 cosine =
            hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[start]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
        Tangent::write(tangentsPlug, vertex, tangent);
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
template void
hclUpdateSomeVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput, SimdVertexFrameUpdateInput,
                                              SimdVertexFrameUpdateOutput>(hclBuffer &) const;
}   // namespace f4m_141e32cc0

// @f4 0x141e333e0
// hclUpdateSomeVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput,FloatVertexFrameUpdateInput,FloatVertexFrameUpdateOutput>   hclupdatesomevertexframesoperatorcpu.cpp:461
namespace f4m_141e333f0 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
    const void *simdAddress(hkUlong vertex) const {
        return static_cast<const char *>(m_bufferStart) + vertex * m_stride;
    }
    void *writeAddress(int vertex) const { return static_cast<char *>(m_bufferStart) + vertex * m_stride; }
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
  protected:
    hkStringPtr m_name;
    hkEnum<hclOperatorType, unsigned> m_type;
};
class SimdVertexFrameUpdateInput {
  public:
    static __forceinline const hkVector4f &read(const hclVectorBuffer &buffer, unsigned vertex) {
        return *reinterpret_cast<const hkVector4f *>(buffer.simdAddress(vertex));
    }
};
class FloatVertexFrameUpdateInput {
  public:
    static __forceinline hkVector4f read(const hclVectorBuffer &buffer, int vertex) {
        const char *start = static_cast<const char *>(buffer.m_bufferStart);
        hkVector4f normal;
        normal.load<4, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<const float *>(start + vertex * buffer.m_stride));
        return normal;
    }
};
class FloatVertexFrameUpdateOutput {
  public:
    static __forceinline void write(const hclVectorBuffer &buffer, int vertex, const hkVector4f &tangent) {
        void *dst = buffer.writeAddress(vertex);
        tangent.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float *>(dst));
    }
};
class hclUpdateSomeVertexFramesOperator : public hclOperator {
  protected:
    struct Triangle {
        hkUint16 m_indices[3];
    };
    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices, m_selectionVertexToInvolvedVertex, m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle, m_tangentEdgeSinAngle, m_biTangentFlip;
    hkUint32 m_bufferIdx, m_numUniqueNormalIDs;
    hkBool m_updateNormals, m_updateTangents, m_updateBiTangents;
    __forceinline void rotateTangent(hkVector4f &tangent, const hkVector4f &edge, hkLong index) const {
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[index]));
        const hkSimdFloat32 cosine =
            hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[index]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
    }
    template <class Position, class Normal, class Tangent> void _execute_T(hclBuffer &meshInOut) const;
};

static __forceinline void projectOntoPlane(hkVector4f &edge, const hkVector4f &normal) {
    hkVector4f projection;
    projection.setDot<3>(edge, normal);
    edge.subMul(normal, hkSimdFloat32::fromFloat(projection(0)));
}

// src: PC_PDB_2019 0x141e333f0
template <class Position, class Normal, class Tangent>
void hclUpdateSomeVertexFramesOperator::_execute_T(hclBuffer &meshInOut) const {
    hkMonitorStream::getInstance().timer("TtUpdate Some Vertex Frames (T)");
    const hclVectorBuffer positionsPlug = meshInOut.m_positions;
    const hclVectorBuffer normalsPlug = meshInOut.m_normals;
    const hclVectorBuffer tangentsPlug = meshInOut.m_tangents;
    int i = 0;
    const int count = m_selectionVertexToInvolvedVertex.getSize();
    const int groups = count / 4;
    for (int group = 0; group < groups; ++group, i += 4) {
        const hkUint16 *selectionMap = m_selectionVertexToInvolvedVertex.begin();
        const hkLong start = i;
        const hkLong second = start + 1, third = start + 2, fourth = start + 3;
        hkVector4f edge0, edge1, edge2, edge3, tangent0, tangent1, tangent2, tangent3;
        const hkUint16 vertex0 = m_involvedVertices[selectionMap[start]];
        const hkUint16 vertex1 = m_involvedVertices[selectionMap[second]];
        const hkUint16 vertex2 = m_involvedVertices[selectionMap[third]];
        const hkUint16 vertex3 = m_involvedVertices[selectionMap[fourth]];
        hkVector4f normal0 = Normal::read(normalsPlug, vertex0);
        hkVector4f normal1 = Normal::read(normalsPlug, vertex1);
        hkVector4f normal2 = Normal::read(normalsPlug, vertex2);
        hkVector4f normal3 = Normal::read(normalsPlug, vertex3);
        edge0.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                     Position::read(positionsPlug, vertex0));
        edge1.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[second]),
                     Position::read(positionsPlug, vertex1));
        edge2.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[third]),
                     Position::read(positionsPlug, vertex2));
        edge3.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[fourth]),
                     Position::read(positionsPlug, vertex3));
        projectOntoPlane(edge0, normal0);
        projectOntoPlane(edge1, normal1);
        projectOntoPlane(edge2, normal2);
        projectOntoPlane(edge3, normal3);
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent0.setPermutation<hkVectorPermutation::YZXW>(edge0);
        tangent0.mul(normal0);
        normal0.setPermutation<hkVectorPermutation::YZXW>(normal0);
        tangent0.subMul(normal0, edge0);
        tangent0.setPermutation<hkVectorPermutation::YZXW>(tangent0);
        tangent1.setPermutation<hkVectorPermutation::YZXW>(edge1);
        tangent1.mul(normal1);
        normal1.setPermutation<hkVectorPermutation::YZXW>(normal1);
        tangent1.subMul(normal1, edge1);
        tangent1.setPermutation<hkVectorPermutation::YZXW>(tangent1);
        tangent2.setPermutation<hkVectorPermutation::YZXW>(edge2);
        tangent2.mul(normal2);
        normal2.setPermutation<hkVectorPermutation::YZXW>(normal2);
        tangent2.subMul(normal2, edge2);
        tangent2.setPermutation<hkVectorPermutation::YZXW>(tangent2);
        tangent3.setPermutation<hkVectorPermutation::YZXW>(edge3);
        tangent3.mul(normal3);
        normal3.setPermutation<hkVectorPermutation::YZXW>(normal3);
        tangent3.subMul(normal3, edge3);
        tangent3.setPermutation<hkVectorPermutation::YZXW>(tangent3);
        rotateTangent(tangent0, edge0, start);
        rotateTangent(tangent1, edge1, second);
        rotateTangent(tangent2, edge2, third);
        rotateTangent(tangent3, edge3, fourth);
        Tangent::write(tangentsPlug, vertex0, tangent0);
        Tangent::write(tangentsPlug, vertex1, tangent1);
        Tangent::write(tangentsPlug, vertex2, tangent2);
        Tangent::write(tangentsPlug, vertex3, tangent3);
    }
    const hkUint8 selectionCountLow = hkUint8(m_selectionVertexToInvolvedVertex.getSize());
    const int remaining = hkUint8(selectionCountLow % 4);
    for (hkUint8 j = 0; j < remaining; ++j, ++i) {
        const hkLong start = i;
        hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        hkVector4f normal = Normal::read(normalsPlug, vertex);
        hkVector4f edge, tangent;
        edge.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                    Position::read(positionsPlug, vertex));
        projectOntoPlane(edge, normal);
        edge.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent.setPermutation<hkVectorPermutation::YZXW>(edge);
        tangent.mul(normal);
        normal.setPermutation<hkVectorPermutation::YZXW>(normal);
        tangent.subMul(normal, edge);
        tangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        const hkSimdFloat32 cosine =
            hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[start]));
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[start]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
        Tangent::write(tangentsPlug, vertex, tangent);
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
template void
hclUpdateSomeVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput, FloatVertexFrameUpdateInput,
                                              FloatVertexFrameUpdateOutput>(hclBuffer &) const;
}   // namespace f4m_141e333f0

// @f4 0x141e33b80
// hclUpdateSomeVertexFramesOperator::_execute_TB<FloatVertexFrameUpdateInput,FloatVertexFrameUpdateInput,FloatVertexFrameUpdateOutput,FloatVertexFrameUpdateOutput>   hclupdatesomevertexframesoperatorcpu.cpp:600
namespace f4m_141e33b90 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
    __forceinline const float *components(int vertex) const {
        const int offset = vertex * m_stride;
        return reinterpret_cast<const float *>(static_cast<const char *>(m_bufferStart) + offset);
    }

};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
  protected:
    hkStringPtr m_name;
    hkEnum<hclOperatorType, unsigned> m_type;
};
class FloatVertexFrameUpdateInput {
  public:
    static __forceinline hkVector4f read(const hclVectorBuffer &buffer, int vertex) {
        hkVector4f value;
        value.load<4, HK_IO_NATIVE_ALIGNED>(buffer.components(vertex));
        return value;
    }
};
class FloatVertexFrameUpdateOutput {
  public:
    static __forceinline void write(const hclVectorBuffer &buffer, int vertex,
                                    const hkVector4f &tangent) {
        const int offset = vertex * buffer.m_stride;
        char *dst = static_cast<char *>(buffer.m_bufferStart) + offset;
        tangent.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float *>(dst));
    }
};
class hclUpdateSomeVertexFramesOperator : public hclOperator {
  protected:
    struct Triangle {
        hkUint16 m_indices[3];
    };
    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices, m_selectionVertexToInvolvedVertex, m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle, m_tangentEdgeSinAngle, m_biTangentFlip;
    hkUint32 m_bufferIdx, m_numUniqueNormalIDs;
    hkBool m_updateNormals, m_updateTangents, m_updateBiTangents;
    __forceinline void rotateTangent(hkVector4f &tangent, const hkVector4f &edge, hkLong index) const {
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[index]));
        const hkSimdFloat32 cosine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[index]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
    }
    template <class Position, class Normal, class Tangent, class BiTangent> void _execute_TB(hclBuffer &meshInOut) const;
};

static __forceinline void projectOntoPlane(hkVector4f &edge, const hkVector4f &normal) {
    hkVector4f projection;
    projection.setDot<3>(edge, normal);
    edge.subMul(normal, hkSimdFloat32::fromFloat(projection(0)));
}

// src: PC_PDB_2019 0x141e33b90
template <class Position, class Normal, class Tangent, class BiTangent>
void hclUpdateSomeVertexFramesOperator::_execute_TB(hclBuffer &meshInOut) const {
    hkMonitorStream::getInstance().timer("TtUpdate Some Vertex Frames (TB)");
    const hclVectorBuffer positionsPlug = meshInOut.m_positions;
    const hclVectorBuffer normalsPlug = meshInOut.m_normals;
    const hclVectorBuffer tangentsPlug = meshInOut.m_tangents;
    const hclVectorBuffer biTangentsPlug = meshInOut.m_biTangents;
    int i = 0;
    const int groups = m_selectionVertexToInvolvedVertex.getSize() / 4;
    for (int group = 0; group < groups; ++group, i += 4) {
        const hkLong start = i;
        const hkLong second = start + 1, third = start + 2, fourth = start + 3;
        hkVector4f edge0, edge1, edge2, edge3;
        hkVector4f tangent0, tangent1, tangent2, tangent3;

        const hkUint16 vertex0 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        const hkUint16 vertex1 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[second]];
        const hkUint16 vertex2 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[third]];
        const hkUint16 vertex3 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[fourth]];
        const hkVector4f normal0 = Normal::read(normalsPlug, vertex0);
        const hkVector4f normal1 = Normal::read(normalsPlug, vertex1);
        const hkVector4f normal2 = Normal::read(normalsPlug, vertex2);
        const hkVector4f normal3 = Normal::read(normalsPlug, vertex3);

        const hkVector4f position0 = Position::read(positionsPlug, vertex0);
        const hkVector4f position1 = Position::read(positionsPlug, vertex1);
        const hkVector4f position2 = Position::read(positionsPlug, vertex2);
        const hkVector4f position3 = Position::read(positionsPlug, vertex3);
        hkUint16 reference[4];
        reference[0] = m_referenceVertices.begin()[start];
        reference[1] = m_referenceVertices.begin()[second];
        reference[2] = m_referenceVertices.begin()[third];
        reference[3] = m_referenceVertices.begin()[fourth];

        const hkVector4f referencePosition0 = Position::read(positionsPlug, reference[0]);
        const hkVector4f referencePosition1 = Position::read(positionsPlug, reference[1]);
        const hkVector4f referencePosition2 = Position::read(positionsPlug, reference[2]);
        const hkVector4f referencePosition3 = Position::read(positionsPlug, reference[3]);
        edge0.setSub(referencePosition0, position0);
        edge1.setSub(referencePosition1, position1);
        edge2.setSub(referencePosition2, position2);
        edge3.setSub(referencePosition3, position3);
        projectOntoPlane(edge0, normal0);
        projectOntoPlane(edge1, normal1);
        projectOntoPlane(edge2, normal2);
        projectOntoPlane(edge3, normal3);
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

        tangent0.setCross(normal0, edge0);
        tangent1.setCross(normal1, edge1);
        tangent2.setCross(normal2, edge2);
        tangent3.setCross(normal3, edge3);

        const hkSimdFloat32 sine0 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[start]));
        const hkSimdFloat32 cosine0 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[start]));
        tangent0.mul(sine0);
        tangent0.addMul(edge0, cosine0);
        const hkSimdFloat32 sine1 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[second]));
        const hkSimdFloat32 cosine1 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[second]));
        tangent1.mul(sine1);
        tangent1.addMul(edge1, cosine1);
        const hkSimdFloat32 sine2 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[third]));
        const hkSimdFloat32 cosine2 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[third]));
        tangent2.mul(sine2);
        tangent2.addMul(edge2, cosine2);
        const hkSimdFloat32 sine3 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[fourth]));
        const hkSimdFloat32 cosine3 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[fourth]));
        tangent3.mul(sine3);
        tangent3.addMul(edge3, cosine3);

        Tangent::write(tangentsPlug, vertex0, tangent0);
        Tangent::write(tangentsPlug, vertex1, tangent1);
        Tangent::write(tangentsPlug, vertex2, tangent2);
        Tangent::write(tangentsPlug, vertex3, tangent3);

        hkVector4f biTangent0, biTangent1, biTangent2, biTangent3;
        biTangent0.setCross(normal0, tangent0);
        biTangent1.setCross(normal1, tangent1);
        biTangent2.setCross(normal2, tangent2);
        biTangent3.setCross(normal3, tangent3);

        const hkArray<float> &flips = m_biTangentFlip;
        biTangent0.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[start])));
        biTangent1.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[second])));
        biTangent2.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[third])));
        biTangent3.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[fourth])));
        BiTangent::write(biTangentsPlug, vertex0, biTangent0);
        BiTangent::write(biTangentsPlug, vertex1, biTangent1);
        BiTangent::write(biTangentsPlug, vertex2, biTangent2);
        BiTangent::write(biTangentsPlug, vertex3, biTangent3);
    }
    const hkUint8 selectionCountLow = hkUint8(m_selectionVertexToInvolvedVertex.getSize());
    const int remaining = hkUint8(selectionCountLow % 4);
    for (hkUint8 j = 0; j < remaining; ++j, ++i) {
        const hkLong start = i;
        hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        const hkVector4f normal = Normal::read(normalsPlug, vertex);
        const hkUint16 reference = m_referenceVertices.begin()[start];
        hkVector4f edge, tangent;
        hkVector4f direction;
        edge.setSub(Position::read(positionsPlug, reference), Position::read(positionsPlug, vertex));
        projectOntoPlane(edge, normal);
        hkVector4f normalYZX;
        normalYZX.setPermutation<hkVectorPermutation::YZXW>(normal);
        direction = edge;
        direction.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent.setPermutation<hkVectorPermutation::YZXW>(direction);
        tangent.mul(normal);
        tangent.subMul(normalYZX, direction);
        tangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        rotateTangent(tangent, direction, start);
        Tangent::write(tangentsPlug, vertex, tangent);
        hkVector4f biTangent;
        biTangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        biTangent.mul(normal);
        biTangent.subMul(normalYZX, tangent);
        biTangent.setPermutation<hkVectorPermutation::YZXW>(biTangent);
        biTangent.mul(hkSimdFloat32::convert(_mm_set1_ps(m_biTangentFlip.begin()[start])));
        BiTangent::write(biTangentsPlug, vertex, biTangent);
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
template void
hclUpdateSomeVertexFramesOperator::_execute_TB<FloatVertexFrameUpdateInput, FloatVertexFrameUpdateInput,
                                              FloatVertexFrameUpdateOutput, FloatVertexFrameUpdateOutput>(hclBuffer &) const;
}   // namespace f4m_141e33b90

// @f4 0x141e34e40
// hclUpdateSomeVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput,SimdVertexFrameUpdateInput,SimdVertexFrameUpdateOutput,SimdVertexFrameUpdateOutput>   hclupdatesomevertexframesoperatorcpu.cpp:600
namespace f4m_141e34e50 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
  protected:
    hkStringPtr m_name;
    hkEnum<hclOperatorType, unsigned> m_type;
};
class SimdVertexFrameUpdateInput {
  public:
    static __forceinline const hkVector4f &read(const hclVectorBuffer &buffer, unsigned vertex) {
        return *reinterpret_cast<const hkVector4f *>(static_cast<const char *>(buffer.m_bufferStart) +
                                                     hkUlong(vertex) * buffer.m_stride);
    }
};
class SimdVertexFrameUpdateOutput {
  public:
    static __forceinline void write(const hclVectorBuffer &buffer, unsigned vertex,
                                    const hkVector4f &tangent) {
        *reinterpret_cast<hkVector4f *>(static_cast<char *>(buffer.m_bufferStart) +
                                        hkUlong(vertex) * buffer.m_stride) = tangent;
    }
};
class hclUpdateSomeVertexFramesOperator : public hclOperator {
  protected:
    struct Triangle {
        hkUint16 m_indices[3];
    };
    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices, m_selectionVertexToInvolvedVertex, m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle, m_tangentEdgeSinAngle, m_biTangentFlip;
    hkUint32 m_bufferIdx, m_numUniqueNormalIDs;
    hkBool m_updateNormals, m_updateTangents, m_updateBiTangents;
    __forceinline void rotateTangent(hkVector4f &tangent, const hkVector4f &edge, hkLong index) const {
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[index]));
        const hkSimdFloat32 cosine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[index]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
    }
    template <class Position, class Normal, class Tangent, class BiTangent> void _execute_TB(hclBuffer &meshInOut) const;
};

static __forceinline void projectOntoPlane(hkVector4f &edge, const hkVector4f &normal) {
    hkVector4f projection;
    projection.setDot<3>(edge, normal);
    edge.subMul(normal, hkSimdFloat32::fromFloat(projection(0)));
}

// src: PC_PDB_2019 0x141e34e50
template <class Position, class Normal, class Tangent, class BiTangent>
void hclUpdateSomeVertexFramesOperator::_execute_TB(hclBuffer &meshInOut) const {
    hkMonitorStream::getInstance().timer("TtUpdate Some Vertex Frames (TB)");
    const hclVectorBuffer positionsPlug = meshInOut.m_positions;
    const hclVectorBuffer normalsPlug = meshInOut.m_normals;
    const hclVectorBuffer tangentsPlug = meshInOut.m_tangents;
    const hclVectorBuffer biTangentsPlug = meshInOut.m_biTangents;
    int i = 0;
    const int groups = m_selectionVertexToInvolvedVertex.getSize() / 4;
    for (int group = 0; group < groups; ++group, i += 4) {
        const hkLong start = i;
        const hkLong second = start + 1, third = start + 2, fourth = start + 3;
        unsigned vertex0, vertex1, vertex2, vertex3;
        hkVector4f normal0, normal1, normal2, normal3;
        hkVector4f edge0, edge1, edge2, edge3;
        hkVector4f tangent0, tangent1, tangent2, tangent3;

        vertex0 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        vertex1 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[second]];
        vertex2 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[third]];
        vertex3 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[fourth]];
        normal0 = Normal::read(normalsPlug, vertex0);
        normal1 = Normal::read(normalsPlug, vertex1);
        normal2 = Normal::read(normalsPlug, vertex2);
        normal3 = Normal::read(normalsPlug, vertex3);

        const hkArray<hkUint16> &references = m_referenceVertices;
        edge0.setSub(Position::read(positionsPlug, references.begin()[start]),
                     Position::read(positionsPlug, vertex0));
        edge1.setSub(Position::read(positionsPlug, references.begin()[second]),
                     Position::read(positionsPlug, vertex1));
        edge2.setSub(Position::read(positionsPlug, references.begin()[third]),
                     Position::read(positionsPlug, vertex2));
        edge3.setSub(Position::read(positionsPlug, references.begin()[fourth]),
                     Position::read(positionsPlug, vertex3));

        projectOntoPlane(edge0, normal0);
        projectOntoPlane(edge1, normal1);
        projectOntoPlane(edge2, normal2);
        projectOntoPlane(edge3, normal3);
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

        tangent0.setCross(normal0, edge0);
        tangent1.setCross(normal1, edge1);
        tangent2.setCross(normal2, edge2);
        tangent3.setCross(normal3, edge3);

        const hkArray<float> &sinAngles = m_tangentEdgeSinAngle;
        const hkArray<float> &cosAngles = m_tangentEdgeCosAngle;
        const hkSimdFloat32 sine0 = hkSimdFloat32::convert(_mm_set1_ps(sinAngles.begin()[start]));
        const hkSimdFloat32 cosine0 = hkSimdFloat32::convert(_mm_set1_ps(cosAngles.begin()[start]));
        tangent0.mul(sine0);
        tangent0.addMul(edge0, cosine0);
        const hkSimdFloat32 sine1 = hkSimdFloat32::convert(_mm_set1_ps(sinAngles.begin()[second]));
        const hkSimdFloat32 cosine1 = hkSimdFloat32::convert(_mm_set1_ps(cosAngles.begin()[second]));
        tangent1.mul(sine1);
        tangent1.addMul(edge1, cosine1);
        const hkSimdFloat32 sine2 = hkSimdFloat32::convert(_mm_set1_ps(sinAngles.begin()[third]));
        const hkSimdFloat32 cosine2 = hkSimdFloat32::convert(_mm_set1_ps(cosAngles.begin()[third]));
        tangent2.mul(sine2);
        tangent2.addMul(edge2, cosine2);
        const hkSimdFloat32 sine3 = hkSimdFloat32::convert(_mm_set1_ps(sinAngles.begin()[fourth]));
        const hkSimdFloat32 cosine3 = hkSimdFloat32::convert(_mm_set1_ps(cosAngles.begin()[fourth]));
        tangent3.mul(sine3);
        tangent3.addMul(edge3, cosine3);

        Tangent::write(tangentsPlug, vertex0, tangent0);
        Tangent::write(tangentsPlug, vertex1, tangent1);
        Tangent::write(tangentsPlug, vertex2, tangent2);
        Tangent::write(tangentsPlug, vertex3, tangent3);

        hkVector4f biTangent0, biTangent1, biTangent2, biTangent3;
        biTangent0.setCross(normal0, tangent0);
        biTangent1.setCross(normal1, tangent1);
        biTangent2.setCross(normal2, tangent2);
        biTangent3.setCross(normal3, tangent3);

        const hkArray<float> &flips = m_biTangentFlip;
        biTangent0.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[start])));
        biTangent1.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[second])));
        biTangent2.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[third])));
        biTangent3.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[fourth])));
        BiTangent::write(biTangentsPlug, vertex0, biTangent0);
        BiTangent::write(biTangentsPlug, vertex1, biTangent1);
        BiTangent::write(biTangentsPlug, vertex2, biTangent2);
        BiTangent::write(biTangentsPlug, vertex3, biTangent3);
    }
    const hkUint8 selectionCountLow = hkUint8(m_selectionVertexToInvolvedVertex.getSize());
    const int remaining = hkUint8(selectionCountLow % 4);
    for (hkUint8 j = 0; j < remaining; ++j, ++i) {
        const hkLong start = i;
        hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        const hkVector4f normal = Normal::read(normalsPlug, vertex);
        hkVector4f edge, tangent;
        edge.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                    Position::read(positionsPlug, vertex));
        projectOntoPlane(edge, normal);
        edge.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent.setCross(normal, edge);
        rotateTangent(tangent, edge, start);
        Tangent::write(tangentsPlug, vertex, tangent);
        hkVector4f biTangent;
        biTangent.setCross(normal, tangent);
        biTangent.mul(hkSimdFloat32::convert(_mm_set1_ps(m_biTangentFlip.begin()[start])));
        BiTangent::write(biTangentsPlug, vertex, biTangent);
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
template void
hclUpdateSomeVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput, SimdVertexFrameUpdateInput,
                                              SimdVertexFrameUpdateOutput, SimdVertexFrameUpdateOutput>(hclBuffer &) const;
}   // namespace f4m_141e34e50

// @f4 0x141e356e0
// hclUpdateSomeVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput,FloatVertexFrameUpdateInput,FloatVertexFrameUpdateOutput,FloatVertexFrameUpdateOutput>   hclupdatesomevertexframesoperatorcpu.cpp:600
namespace f4m_141e356f0 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
  protected:
    hkStringPtr m_name;
    hkEnum<hclOperatorType, unsigned> m_type;
};
class SimdVertexFrameUpdateInput {
  public:
    static __forceinline const hkVector4f &read(const hclVectorBuffer &buffer, unsigned vertex) {
        const char *start = static_cast<const char *>(buffer.m_bufferStart);
        const hkUlong offset = hkUlong(vertex) * buffer.m_stride;
        const char *src = start + offset;
        return *reinterpret_cast<const hkVector4f *>(src);
    }
};
class FloatVertexFrameUpdateInput {
  public:
    static __forceinline hkVector4f read(const hclVectorBuffer &buffer, int vertex, int stride) {
        const char *src = static_cast<const char *>(buffer.m_bufferStart) + vertex * stride;
        hkVector4f normal;
        normal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const float *>(src));
        return normal;
    }
};
class FloatVertexFrameUpdateOutput {
  public:
    static __forceinline void write(const hclVectorBuffer &buffer, int vertex,
                                    const hkVector4f &tangent) {
        const int offset = vertex * buffer.m_stride;
        char *dst = static_cast<char *>(buffer.m_bufferStart) + offset;
        tangent.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float *>(dst));
    }
};
class hclUpdateSomeVertexFramesOperator : public hclOperator {
  protected:
    struct Triangle {
        hkUint16 m_indices[3];
    };
    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices, m_selectionVertexToInvolvedVertex, m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle, m_tangentEdgeSinAngle, m_biTangentFlip;
    hkUint32 m_bufferIdx, m_numUniqueNormalIDs;
    hkBool m_updateNormals, m_updateTangents, m_updateBiTangents;
    __forceinline void rotateTangent(hkVector4f &tangent, const hkVector4f &edge, hkLong index) const {
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[index]));
        const hkSimdFloat32 cosine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[index]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
    }
    template <class Position, class Normal, class Tangent, class BiTangent> void _execute_TB(hclBuffer &meshInOut) const;
};

static __forceinline void projectOntoPlane(hkVector4f &edge, const hkVector4f &normal) {
    hkVector4f projection;
    projection.setDot<3>(edge, normal);
    edge.subMul(normal, hkSimdFloat32::fromFloat(projection(0)));
}

// src: PC_PDB_2019 0x141e356f0
template <class Position, class Normal, class Tangent, class BiTangent>
void hclUpdateSomeVertexFramesOperator::_execute_TB(hclBuffer &meshInOut) const {
    hkMonitorStream::getInstance().timer("TtUpdate Some Vertex Frames (TB)");
    const hclVectorBuffer positionsPlug = meshInOut.m_positions;
    const hclVectorBuffer normalsPlug = meshInOut.m_normals;
    const hclVectorBuffer tangentsPlug = meshInOut.m_tangents;
    const hclVectorBuffer biTangentsPlug = meshInOut.m_biTangents;
    int i = 0;
    const int groups = m_selectionVertexToInvolvedVertex.getSize() / 4;
    for (int group = 0; group < groups; ++group, i += 4) {
        const hkLong start = i;
        const hkLong second = start + 1, third = start + 2, fourth = start + 3;
        hkUint16 vertex[4];
        hkVector4f edge0, edge1, edge2, edge3;
        hkVector4f tangent0, tangent1, tangent2, tangent3;

        vertex[0] = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        vertex[1] = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[second]];
        vertex[2] = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[third]];
        vertex[3] = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[fourth]];
        const hkUint8 normalStride = normalsPlug.m_stride;
        const hkVector4f normal0 = Normal::read(normalsPlug, vertex[0], normalStride);
        const hkVector4f normal1 = Normal::read(normalsPlug, vertex[1], normalStride);
        const hkVector4f normal2 = Normal::read(normalsPlug, vertex[2], normalStride);
        const hkVector4f normal3 = Normal::read(normalsPlug, vertex[3], normalStride);

        const hkUint16 reference0 = m_referenceVertices.begin()[start];
        edge0.setSub(Position::read(positionsPlug, reference0),
                     Position::read(positionsPlug, vertex[0]));
        const hkUint16 reference1 = m_referenceVertices.begin()[second];
        edge1.setSub(Position::read(positionsPlug, reference1),
                     Position::read(positionsPlug, vertex[1]));
        const hkUint16 reference2 = m_referenceVertices.begin()[third];
        edge2.setSub(Position::read(positionsPlug, reference2),
                     Position::read(positionsPlug, vertex[2]));
        const hkUint16 reference3 = m_referenceVertices.begin()[fourth];
        edge3.setSub(Position::read(positionsPlug, reference3),
                     Position::read(positionsPlug, vertex[3]));

        projectOntoPlane(edge0, normal0);
        projectOntoPlane(edge1, normal1);
        projectOntoPlane(edge2, normal2);
        projectOntoPlane(edge3, normal3);
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

        tangent0.setCross(normal0, edge0);
        tangent1.setCross(normal1, edge1);
        tangent2.setCross(normal2, edge2);
        tangent3.setCross(normal3, edge3);

        const hkSimdFloat32 sine0 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[start]));
        const hkSimdFloat32 cosine0 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[start]));
        tangent0.mul(sine0);
        tangent0.addMul(edge0, cosine0);
        const hkSimdFloat32 sine1 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[second]));
        const hkSimdFloat32 cosine1 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[second]));
        tangent1.mul(sine1);
        tangent1.addMul(edge1, cosine1);
        const hkSimdFloat32 sine2 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[third]));
        const hkSimdFloat32 cosine2 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[third]));
        tangent2.mul(sine2);
        tangent2.addMul(edge2, cosine2);
        const hkSimdFloat32 sine3 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[fourth]));
        const hkSimdFloat32 cosine3 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[fourth]));
        tangent3.mul(sine3);
        tangent3.addMul(edge3, cosine3);

        Tangent::write(tangentsPlug, vertex[0], tangent0);
        Tangent::write(tangentsPlug, vertex[1], tangent1);
        Tangent::write(tangentsPlug, vertex[2], tangent2);
        Tangent::write(tangentsPlug, vertex[3], tangent3);

        hkVector4f biTangent0, biTangent1, biTangent2, biTangent3;
        biTangent0.setCross(normal0, tangent0);
        biTangent1.setCross(normal1, tangent1);
        biTangent2.setCross(normal2, tangent2);
        biTangent3.setCross(normal3, tangent3);

        const hkArray<float> &flips = m_biTangentFlip;
        biTangent0.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[start])));
        biTangent1.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[second])));
        biTangent2.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[third])));
        biTangent3.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[fourth])));
        BiTangent::write(biTangentsPlug, vertex[0], biTangent0);
        BiTangent::write(biTangentsPlug, vertex[1], biTangent1);
        BiTangent::write(biTangentsPlug, vertex[2], biTangent2);
        BiTangent::write(biTangentsPlug, vertex[3], biTangent3);
    }
    const hkUint8 selectionCountLow = hkUint8(m_selectionVertexToInvolvedVertex.getSize());
    const int remaining = hkUint8(selectionCountLow % 4);
    for (hkUint8 j = 0; j < remaining; ++j, ++i) {
        const hkLong start = i;
        hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        const hkVector4f normal = Normal::read(normalsPlug, vertex, normalsPlug.m_stride);
        hkVector4f edge, tangent;
        edge.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                    Position::read(positionsPlug, vertex));
        projectOntoPlane(edge, normal);
        edge.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent.setCross(normal, edge);
        rotateTangent(tangent, edge, start);
        Tangent::write(tangentsPlug, vertex, tangent);
        hkVector4f biTangent;
        biTangent.setCross(normal, tangent);
        biTangent.mul(hkSimdFloat32::convert(_mm_set1_ps(m_biTangentFlip.begin()[start])));
        BiTangent::write(biTangentsPlug, vertex, biTangent);
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
template void
hclUpdateSomeVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput, FloatVertexFrameUpdateInput,
                                              FloatVertexFrameUpdateOutput, FloatVertexFrameUpdateOutput>(hclBuffer &) const;
}   // namespace f4m_141e356f0
