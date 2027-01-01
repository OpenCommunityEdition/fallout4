#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "Setting.h"

// @f4 0x141bb57c0
// NiLight::CopyMembers   nilight.cpp:65
namespace f4m_141bb57d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x120];
    int m120;
    int m124;
    int m128;
    int m12c;
    int m130;
    int m134;
    int m138;
    int m13c;
    int m140;
    int m144;
    uint8_t pad148[0x8];
    int m150;
    int m154;
    int m158;
    float m15c;
};

struct Object2
{
    uint8_t pad0[0x120];
    int m120;
    int m124;
    int m128;
    int m12c;
    int m130;
    int m134;
    int m138;
    int m13c;
    int m140;
    int m144;
    uint8_t pad148[0x8];
    int m150;
    int m154;
    int m158;
    float m15c;
};

void NiAVObject_CopyMembers(void*, void*);

void NiLight_CopyMembers(Object* apArg1, Object2* apArg2)
{
    NiAVObject_CopyMembers(apArg1, apArg2);
    apArg2->m144 = apArg1->m144;
    apArg2->m120 = apArg1->m120;
    apArg2->m124 = apArg1->m124;
    apArg2->m128 = apArg1->m128;
    apArg2->m12c = apArg1->m12c;
    apArg2->m130 = apArg1->m130;
    apArg2->m134 = apArg1->m134;
    apArg2->m138 = apArg1->m138;
    apArg2->m13c = apArg1->m13c;
    apArg2->m140 = apArg1->m140;
    float value = apArg1->m15c;
    apArg2->m150 = apArg1->m150;
    apArg2->m154 = apArg1->m154;
    apArg2->m158 = apArg1->m158;
    (&apArg2->m15c)[0] = value;
}
}   // namespace f4m_141bb57d0

// @f4 0x141bb5ad0
// NiLight::NiLight   nilight.cpp:30
namespace f4m_141bb5ae0 {
class NiAVObject {
protected:
    NiAVObject();
    virtual ~NiAVObject();
    char avData[0x118];
};

struct NiColor {
    float r, g, b;
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern const NiPoint3 NiPoint3_ZERO;

struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(NiPoint3_ZERO), radius(0.0f) {}
};

class NiLight : public NiAVObject {
public:
    NiLight();
    NiColor m_kAmb, m_kDiff, m_kSpec;
    float m_fDimmer;
    __declspec(align(16)) NiBound ModelBound;
    void* m_pvRendererData;
};

// src: PC_PDB_2019 0x141bb5ae0
NiLight::NiLight()
{
    m_pvRendererData = 0;
    m_fDimmer = 1.0f;
    m_kAmb.r = 1.0f;
    m_kAmb.g = 1.0f;
    m_kAmb.b = 1.0f;
    m_kDiff.r = 1.0f;
    m_kDiff.g = 1.0f;
    m_kDiff.b = 1.0f;
    m_kSpec.r = 1.0f;
    m_kSpec.g = 1.0f;
    m_kSpec.b = 1.0f;
    ModelBound.center = NiPoint3_ZERO;
    ModelBound.radius = -1.0f;
}
}   // namespace f4m_141bb5ae0

// @f4 0x142aef240
// `dynamic initializer for 'NiLight::ms_RTTI''   nilight.cpp:26
namespace f4m_142aef250 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLight_ms_RTTI;
extern TypeInfo NiAVObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLight type by name.  src: STRING "NiLight"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLight_ms_RTTI, "NiLight", &NiAVObject_ms_RTTI);
}
}   // namespace f4m_142aef250
