#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141f76f60
// hkpRackAndPinionConstraintData::getType   hkprackandpinionconstraintdata.cpp:116
namespace f4m_141f76f70 {
// The constraint-data hierarchy only needs the virtual slot that this function occupies;
// the rest of the class is irrelevant to the value it returns.
class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();
};

class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    // src: PC_PDB_2019 0x141f76f70
    virtual int getType() const;
};

int hkpRackAndPinionConstraintData::getType() const
{
    return 0x15;
}
}   // namespace f4m_141f76f70

// @f4 0x141f76f70
// hkpRackAndPinionConstraintData::isValid   hkprackandpinionconstraintdata.cpp:109
namespace f4m_141f76f80 {
// src: PC_PDB_2019 0x141f76f80
class hkBool
{
public:
    hkBool(bool b) { m_bool = (char)b; }
    char m_bool;
};

class hkRotationf
{
public:
    bool isOrthonormal(float epsilon = 1e-5f) const;
    __m128 m_col[3];
};

namespace hkMath
{
    __forceinline float fabs(const float& r)
    {
        __m128 v = _mm_load_ss(&r);
        return _mm_cvtss_f32(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1)));
    }
    __forceinline __m128 quadFabs(__m128 v)
    {
        return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
    }
    __forceinline bool equal(float x, float y, float tolerance2 = 1.192092896e-07f)
    {
        __m128 vx = _mm_load_ss(&x);
        __m128 vy = _mm_load_ss(&y);
        __m128 vt = _mm_load_ss(&tolerance2);
        __m128 d = quadFabs(_mm_sub_ss(vx, vy));
        return !_mm_ucomigt_ss(d, vt);
    }
}

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();
    char pad08[0x18];
};

class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    char pad20[0x10];
    hkRotationf m_rotationA;   // +0x30
    __m128 m_translationA;     // +0x60
    hkRotationf m_rotationB;   // +0x70
    __m128 m_translationB;     // +0xa0
    char padb0[4];
    float m_pinionRadiusOrScrewPitch; // +0xb4
    char padb8[8];
    virtual hkBool isValid() const;
};

hkBool hkpRackAndPinionConstraintData::isValid() const
{
    return m_rotationA.isOrthonormal() && m_rotationB.isOrthonormal() && !hkMath::equal(0.0f, m_pinionRadiusOrScrewPitch);
}
}   // namespace f4m_141f76f80

// @f4 0x141f77020
// hkpRackAndPinionConstraintData::getConstraintInfo   hkprackandpinionconstraintdata.cpp:121
namespace f4m_141f77030 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpRackAndPinionConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xa0, apArg2);
}
}   // namespace f4m_141f77030

// @f4 0x141f77040
// hkpRackAndPinionConstraintData::getRuntimeInfo   hkprackandpinionconstraintdata.cpp:126
namespace f4m_141f77050 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void hkpRackAndPinionConstraintData_getRuntimeInfo(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 1;
    apArg3->m0 = 0x14;
}
}   // namespace f4m_141f77050

// @f4 0x141f77050
// hkpRackAndPinionConstraintData::Atoms::Atoms   hkprackandpinionconstraintdata.h:69
namespace f4m_141f77060 {
// A partially initialised description record: two 16-bit type codes.  src: reasoned name
struct Record {
    uint16_t first;           // 0x00
    uint8_t pad002[0x8e];     // 0x02
    uint16_t second;          // 0x90
};

// Fills in the two type codes and returns the record.  src: reasoned name
Record* hkpRackAndPinionConstraintData_Atoms_ctor(Record* self)
{
    self->first = 2;
    self->second = 0x15;
    return self;
}
}   // namespace f4m_141f77060

// @f4 0x141f77070
// hkpRackAndPinionConstraintAtom::hkpRackAndPinionConstraintAtom   hkpconstraintatom.h:1261
namespace f4m_141f77080 {
struct Object
{
	unsigned short u0;
};


Object* hkpRackAndPinionConstraintAtom_ctor(Object* apThis)
{
	apThis->u0 = 0x15;
	return apThis;
}
}   // namespace f4m_141f77080

// @f4 0x141f77080
// hkpRackAndPinionConstraintData::Atoms::getAtoms   hkprackandpinionconstraintdata.h:74
namespace f4m_141f77090 {
void* hkpRackAndPinionConstraintData_Atoms_getAtoms(void* value)
{
    return value;
}
}   // namespace f4m_141f77090

// @f4 0x141f77090
// hkpRackAndPinionConstraintData::Atoms::getSizeOfAllAtoms   hkprackandpinionconstraintdata.h:77
namespace f4m_141f770a0 {
// src: reasoned - constant getter
int hkpRackAndPinionConstraintData_Atoms_getSizeOfAllAtoms()
{
    return 0xa0;
}
}   // namespace f4m_141f770a0
