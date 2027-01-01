#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141722590
// hknpMotionCinfo::hknpMotionCinfo   hknpmotioncinfo.cpp:49
namespace f4m_1417225a0 {
struct Object;

struct Object
{
    unsigned short m0;
    unsigned char m2;
    uint8_t pad3[0x1];
    int m4;
    int m8;
    int mc;
    int m10;
    uint8_t pad14[0xc];
    __m128 m20;
    __m128 m30;
    __m128 m40;
    __m128 m50;
    __m128 m60;
};

extern __m128 DAT_143828480;
extern __m128 DAT_143828650;

Object* hknpMotionCinfo_ctor(Object* apArg1)
{
    apArg1->m0 = 0xffff;
    (&apArg1->m2)[0] = 1;
    apArg1->m4 = 0x3f800000;
    apArg1->m8 = 0x3f800000;
    __m128 value1 = DAT_143828480;
    apArg1->mc = 0x5f7ffff0;
    apArg1->m10 = 0x5f7ffff0;
    apArg1->m20 = value1;
    apArg1->m30 = _mm_setzero_ps();
    __m128 value2 = DAT_143828650;
    apArg1->m50 = _mm_setzero_ps();
    apArg1->m60 = _mm_setzero_ps();
    apArg1->m40 = value2;
    return apArg1;
}
}   // namespace f4m_1417225a0

// @f4 0x1417233a0
// hknpMotionCinfo::setBoxInertia   hknpmotioncinfo.cpp:78
namespace f4m_1417233b0 {

struct hknpMotionPropertiesId { hkUint16 value; };
struct hknpMotionCinfo
{
    hknpMotionPropertiesId m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;

    void setBoxInertia(const hkVector4f& halfExtents, float mass);
};

// src: PC_PDB_2019 0x1417233b0
void hknpMotionCinfo::setBoxInertia(const hkVector4f& halfExtents, float mass)
{
    const float factor = mass * (1.0f / 3.0f);
    const float x = halfExtents(0);
    const float y = halfExtents(1);
    const float z = halfExtents(2);
    hkVector4f inertia;
    inertia.set(factor * (y*y + z*z), factor * (x*x + z*z), factor * (x*x + y*y), 1.0f);
    m_inverseInertiaLocal.setReciprocal(inertia);
    m_inverseInertiaLocal.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    m_inverseMass = 1.0f / mass;
}
}   // namespace f4m_1417233b0

// @f4 0x1417235b0
// `anonymous namespace'::getOrBuildMassProperties   hknpmotioncinfo.cpp:17
namespace f4m_1417235c0 {
struct Object2_1417235c0 {
    uint8_t unk00[0x40];             
};

struct Setup_1417235c0 {
    uint32_t unk00;                  
    float unk04;                     
    float unk08;                     
};

struct Holder_1417235c0;

struct Found_1417235c0 {
    uint8_t unk00[0x10];             
    Object2_1417235c0 location;     
};

struct Object_1417235c0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8(Setup_1417235c0* setup, Object2_1417235c0* result) = 0;

    uint8_t unk08data[0x18];         
    Holder_1417235c0* holder;        
};

extern "C" {
extern float DAT_142c4b1ac;
extern float DAT_142c4b1f0;

Found_1417235c0* hkRefCountedProperties_accessProperty(Holder_1417235c0* holder, uint32_t code);
void hkCompressedMassProperties_unpack(Object2_1417235c0* location, void* arg);
void hkDiagonalizedMassProperties_unpack(Object2_1417235c0* result, void* arg);
}

void getOrBuildMassProperties_f(Object_1417235c0* object, void* arg)
{
    Holder_1417235c0* holder = object->holder;
    Found_1417235c0* found;
    if (holder == 0)
        goto useDefault;
    found = hkRefCountedProperties_accessProperty(holder, 0xf100);
    if (found == 0)
        goto useDefault;
    return hkCompressedMassProperties_unpack(&found->location, arg);

useDefault:
    {
        Setup_1417235c0 input;
        input.unk08 = DAT_142c4b1f0;
        input.unk04 = DAT_142c4b1ac;
        input.unk00 = 0;

        Object2_1417235c0 result;
        object->unkd8(&input, &result);
        hkDiagonalizedMassProperties_unpack(&result, arg);
    }
}
}   // namespace f4m_1417235c0
