#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f77f80
// hkpWheelFrictionConstraintData::getRuntimeInfo   hkpwheelfrictionconstraintdata.cpp:45
namespace f4m_141f77f90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

typedef unsigned char hkBool;

struct hkpWheelFrictionConstraintData;

class hkpConstraintData
{
public:
    struct RuntimeInfo
    {
        uint32_t unknown000;
        uint32_t unknown004;
    };
};

void hkpWheelFrictionConstraintData_getRuntimeInfo(const hkpWheelFrictionConstraintData* object, hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut)
{
    infoOut.unknown004 = 0;
    infoOut.unknown000 = (wantRuntime != 0);
}
}   // namespace f4m_141f77f90

// @f4 0x141f77fc0
// hkpWheelFrictionConstraintData::setInWorldSpace   hkpwheelfrictionconstraintdata.cpp:64
namespace f4m_141f77fd0 {
struct Object_141f77fd0 {
    float x;    
    float y;    
    float z;    
    float w;    
};

struct Result_141f77fd0 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    Object_141f77fd0 slot0;  
    Object_141f77fd0 slot1;  
    Object_141f77fd0 slot2;  
    Object_141f77fd0 slot3;  
    Object_141f77fd0 slot4;  
    Object_141f77fd0 slot5;  
    Object_141f77fd0 slot6;  
    Object_141f77fd0 slot7;  
};

void hkVector4f_setRotatedInverseDir(void* dest, void* context, const Object_141f77fd0* value);
void hkVector4f_setTransformedInversePos(void* dest, void* context, void* value);

void hkpWheelFrictionConstraintData_setInWorldSpace(Result_141f77fd0* result, void* context1, void* context2, void* extra, const Object_141f77fd0* a, const Object_141f77fd0* b)
{
    __m128 crossed;
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 other = _mm_shuffle_ps(va, va, 0xc9);
    other = _mm_mul_ps(other, vb);
    __m128 temp = _mm_shuffle_ps(vb, vb, 0xc9);
    temp = _mm_mul_ps(temp, va);
    temp = _mm_sub_ps(temp, other);
    crossed = _mm_shuffle_ps(temp, temp, 0xc9);

    hkVector4f_setRotatedInverseDir(&result->slot0, context1, (const Object_141f77fd0*)&crossed);
    hkVector4f_setRotatedInverseDir(&result->slot1, context1, a);
    hkVector4f_setRotatedInverseDir(&result->slot2, context1, b);
    hkVector4f_setTransformedInversePos(&result->slot3, context1, extra);
    hkVector4f_setRotatedInverseDir(&result->slot4, context2, (const Object_141f77fd0*)&crossed);
    hkVector4f_setRotatedInverseDir(&result->slot5, context2, a);
    hkVector4f_setRotatedInverseDir(&result->slot6, context2, b);
    hkVector4f_setTransformedInversePos(&result->slot7, context2, extra);
}
}   // namespace f4m_141f77fd0
