#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dc1f40
// hknpBSMouseSpringAction::hknpBSMouseSpringAction   hknpbsmousespringaction.cpp:37
namespace f4m_141dc1f50 {
struct Object_141dc1f50;
struct Object2_141dc1f50;

struct Object_141dc1f50
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    int ma0; // +0xa0
    int ma4; // +0xa4
};

struct Object2_141dc1f50
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    int mc0; // +0xc0
    int mc4; // +0xc4
    int mc8; // +0xc8
    int mcc; // +0xcc
    int md0; // +0xd0
};


extern __m128 DAT_143828670;
extern unsigned char DAT_142e43838[];

Object2_141dc1f50* hknpBSMouseSpringAction_ctor(Object2_141dc1f50* apArg1, Object_141dc1f50* apArg2)
{
    int value = apArg2->m90;
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m18 = value;
    apArg1->m0 = DAT_142e43838;
    __m128 value2 = apArg2->m10;
    __m128 value3 = apArg2->m20;
    __m128 value4 = apArg2->m30;
    apArg1->m20 = apArg2->m0;
    apArg1->m30 = value2;
    apArg1->m40 = value3;
    apArg1->m50 = value4;
    apArg1->m60 = apArg2->m40;
    apArg1->m70 = apArg2->m50;
    apArg1->m80 = apArg2->m60;
    apArg1->m90 = apArg2->m70;
    apArg1->ma0 = apArg2->m80;
    apArg1->mc0 = apArg2->m94;
    apArg1->mc4 = apArg2->m98;
    apArg1->mc8 = apArg2->m9c;
    apArg1->mcc = apArg2->ma0;
    apArg1->md0 = apArg2->ma4;
    apArg1->mb0 = DAT_143828670;
    return apArg1;
}
}   // namespace f4m_141dc1f50

// @f4 0x141dc2070
// hknpBSMouseSpringAction::setGoalRotation   hknpbsmousespringaction.cpp:196
namespace f4m_141dc2080 {
struct Float4_141dc2080
{
    __m128 v;                            
};

struct Float3x4_141dc2080
{
    Float4_141dc2080 r0;                 
    Float4_141dc2080 r1;                 
    Float4_141dc2080 r2;                 
};

struct Float4x4_141dc2080
{
    Float3x4_141dc2080 rows;             
    Float4_141dc2080 r3;                 
};

struct OutputObject_141dc2080
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    Float4x4_141dc2080 source;           
    Float3x4_141dc2080 result;           
};

void hkTransformf_setMul(Float4x4_141dc2080* out, void* third, Float4x4_141dc2080* source);
void hkMatrix3f_mul(Float4x4_141dc2080* out, void* second);

void hknpBSMouseSpringAction_setGoalRotation(OutputObject_141dc2080* output, void* second, void* third)
{
    Float4x4_141dc2080 local;
    hkTransformf_setMul(&local, third, &output->source);
    hkMatrix3f_mul(&local, second);
    output->result = local.rows;
}
}   // namespace f4m_141dc2080
