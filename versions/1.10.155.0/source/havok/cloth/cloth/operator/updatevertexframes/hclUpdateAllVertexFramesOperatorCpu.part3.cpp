#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141e27dd0
// hclUpdateAllVertexFramesOperator::hclUpdateAllVertexFramesOperator   hclupdateallvertexframesoperatorcpu.cpp:34
namespace f4m_141e27de0 {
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
    void* m30; // +0x30
    int m38; // +0x38
    unsigned int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    uint32_t m4c; // +0x4c
    void* m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
    void* m60; // +0x60
    int m68; // +0x68
    unsigned int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    unsigned int m7c; // +0x7c
    int m80; // +0x80
    uint8_t pad84[0x4];
    uint8_t m88;
    uint8_t m88_hi; // +0x88
    unsigned char m8a; // +0x8a
};

extern unsigned char DAT_142e858f8[];
extern unsigned char DAT_142e8f248[];
void hkStringPtr_ctor(void*, int);
void hkStringPtr_op_assign(void*, const char*);

void* hclUpdateAllVertexFramesOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e858f8;
    hkStringPtr_ctor(&apArg1->m10, 0);
    apArg1->m18 = 0xc;
    apArg1->m0 = DAT_142e8f248;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m4c = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m5c = 0x80000000;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m6c = 0x80000000;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m7c = 0x80000000;
    (&apArg1->m80)[0] = 0;
    (&apArg1->m88)[0] = 0x1; apArg1->m88_hi = 0x1;
    apArg1->m8a = 1;
    hkStringPtr_op_assign(&apArg1->m10, "Update All Vertex Frames");
    return apArg1;
}
}   // namespace f4m_141e27de0

// @f4 0x141e27eb0
// hclUpdateAllVertexFramesOperator::spuSupported   hclupdateallvertexframesoperatorcpu.cpp:802
namespace f4m_141e27ec0 {
extern "C" float DAT_142c5a81c;

struct Cls_141e27ec0 {
    uint8_t unk00[0x28];
    int32_t unk28;
    uint8_t unk2c[0xc];
    int32_t unk38;
    uint8_t unk3c[0xc];
    int32_t unk48;
    uint8_t unk4c[0xc];
    int32_t unk58;
    uint8_t unk5c[0xc];
    int32_t unk68;
    uint8_t unk6c[0xc];
    int32_t unk78;
    uint8_t unk7c[8];
    int32_t unk84;
    uint8_t unk88;
    uint8_t unk89;
    uint8_t unk8a;
};

extern "C" uint8_t* hclUpdateAllVertexFramesOperator_spuSupported(Cls_141e27ec0* self, uint8_t* out)
{
    float scale = DAT_142c5a81c;
    uint32_t r8d = 0;
    uint32_t r10d = 0;
    if (self->unk88 != 0) {
        int32_t eax = self->unk28;
        int32_t r8v = self->unk84 + 0x500;
        int32_t r9d = eax + r8v * 8;
        int32_t eax2 = self->unk38;
        int32_t r8w = eax2 + r9d * 2;
        r8d = static_cast<uint32_t>(static_cast<int32_t>(static_cast<float>(r8w) * scale));
    }
    if (self->unk89 != 0) {
        int32_t eax = self->unk68 + self->unk58 + self->unk48;
        int32_t edx = eax * 4 + 0x7400;
        if (self->unk8a != 0) {
            int32_t eax2 = self->unk78;
            edx = edx + eax2 * 4;
            edx += 0x2800;
        }
        r10d = static_cast<uint32_t>(static_cast<int32_t>(static_cast<float>(edx) * scale));
    }
    if (static_cast<int32_t>(r8d) > static_cast<int32_t>(r10d)) {
        r10d = r8d;
    }
    *out = (r10d <= 0x1e000U) ? 1 : 0;
    return out;
}
}   // namespace f4m_141e27ec0

// @f4 0x141e27f60
// hclUpdateAllVertexFramesOperator::getBufferUsage   hclupdateallvertexframesoperatorcpu.cpp:40
namespace f4m_141e27f70 {
struct hclBufferUsage;

void hclBufferUsageTracker_flagTrianglesRead(hclBufferUsage* usage, uint32_t bufferIndex);
void hclBufferUsageTracker_flagAllVerticesRead(hclBufferUsage* usage, uint32_t bufferIndex, uint32_t component);
void hclBufferUsageTracker_flagAllVerticesWritten(hclBufferUsage* usage, uint32_t bufferIndex, uint32_t component);

// src: RTTI (class name)
class hclUpdateAllVertexFramesOperator {
public:
    void registerBufferUsage(hclBufferUsage* usage) const;

    char base[0x80];
    uint32_t bufferIdx;
    uint32_t pad84;
    bool updateNormals;
    bool updateTangents;
    bool updateBiTangents;
};

// src: reasoned name (virtual slot 7: declares which buffer components the operator reads and writes)
void hclUpdateAllVertexFramesOperator::registerBufferUsage(hclBufferUsage* usage) const
{
    if (updateNormals) {
        hclBufferUsageTracker_flagTrianglesRead(usage, bufferIdx);
        hclBufferUsageTracker_flagAllVerticesRead(usage, bufferIdx, 0);
        hclBufferUsageTracker_flagAllVerticesWritten(usage, bufferIdx, 1);
    }
    if (updateTangents) {
        hclBufferUsageTracker_flagAllVerticesRead(usage, bufferIdx, 0);
        hclBufferUsageTracker_flagAllVerticesRead(usage, bufferIdx, 1);
        hclBufferUsageTracker_flagAllVerticesWritten(usage, bufferIdx, 2);
    }
    if (updateBiTangents) {
        hclBufferUsageTracker_flagAllVerticesRead(usage, bufferIdx, 0);
        hclBufferUsageTracker_flagAllVerticesRead(usage, bufferIdx, 1);
        hclBufferUsageTracker_flagAllVerticesWritten(usage, bufferIdx, 3);
    }
}
}   // namespace f4m_141e27f70

// @f4 0x141e28060
// hclUpdateAllVertexFramesOperator::executeCpu   hclupdateallvertexframesoperatorcpu.cpp:71
namespace f4m_141e28070 {
struct Operator_141e28070
{
    uint8_t unk00[0x88];    
    uint8_t enableN;        
    uint8_t enableT;        
    uint8_t enableTB;       
};

struct Buffer_141e28070
{
    uint8_t unk00[0x20];    
    uint8_t input0Simd;     
    uint8_t unk21[0x27];    
    uint8_t input1Simd;     
    uint8_t unk49[0x07];    
    void* firstBuffer;      
    uint8_t unk58[0x08];    
    uint8_t output0Simd;    
    uint8_t unk61[0x07];    
    void* secondBuffer;     
    uint8_t unk70[0x08];    
    uint8_t output1Simd;    
};

extern "C" void hclUpdateAllVertexFramesOperator_execute_N(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_N_2(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_T(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_T_2(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_T_3(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_T_4(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_TB(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_TB_2(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_TB_3(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_TB_4(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_TB_5(const Operator_141e28070* oper, Buffer_141e28070* buffer);

void hclUpdateAllVertexFramesOperator_executeCpu(const Operator_141e28070* oper, Buffer_141e28070* buffer)
{
    uint8_t a = buffer->input0Simd & 1;
    uint8_t b = buffer->input1Simd & 1;

    if (oper->enableN != 0)
    {
        uint8_t mode = (uint8_t)(a + a + b);
        switch (mode)
        {
        case 0:
            hclUpdateAllVertexFramesOperator_execute_N(oper, buffer);
            break;
        case 1:
            hclUpdateAllVertexFramesOperator_execute_N(oper, buffer);
            break;
        case 2:
            hclUpdateAllVertexFramesOperator_execute_N(oper, buffer);
            break;
        case 3:
            hclUpdateAllVertexFramesOperator_execute_N_2(oper, buffer);
            break;
        }
    }

    if (oper->enableT != 0 && buffer->firstBuffer != 0)
    {
        uint8_t c = buffer->output0Simd & 1;
        if (oper->enableTB != 0 && buffer->secondBuffer != 0)
        {
            uint8_t d = buffer->output1Simd & 1;
            uint8_t index = (uint8_t)(a + a + b);
            index = (uint8_t)((uint8_t)(index << 1) + c);
            index = (uint8_t)((uint8_t)(index << 1) + d);
            switch (index)
            {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                hclUpdateAllVertexFramesOperator_execute_TB(oper, buffer);
                break;
            case 8:
            case 9:
            case 10:
                hclUpdateAllVertexFramesOperator_execute_TB_4(oper, buffer);
                break;
            case 11:
                hclUpdateAllVertexFramesOperator_execute_TB_5(oper, buffer);
                break;
            case 12:
            case 13:
            case 14:
                hclUpdateAllVertexFramesOperator_execute_TB_2(oper, buffer);
                break;
            case 15:
                hclUpdateAllVertexFramesOperator_execute_TB_3(oper, buffer);
                break;
            }
        }
        else
        {
            uint8_t index = (uint8_t)(a + a + b);
            index = (uint8_t)((uint8_t)(index << 1) + c);
            switch (index)
            {
            case 0:
            case 1:
            case 2:
            case 3:
                hclUpdateAllVertexFramesOperator_execute_T(oper, buffer);
                break;
            case 4:
            case 5:
                hclUpdateAllVertexFramesOperator_execute_T_4(oper, buffer);
                break;
            case 6:
                hclUpdateAllVertexFramesOperator_execute_T_2(oper, buffer);
                break;
            case 7:
                hclUpdateAllVertexFramesOperator_execute_T_3(oper, buffer);
                break;
            }
        }
    }
}
}   // namespace f4m_141e28070

// @f4 0x141e282a0
// hclNormalsFlipper::flip_8_normals   hclnormalsflipper.inl:215
namespace f4m_141e282b0 {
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
}   // namespace f4m_141e282b0

