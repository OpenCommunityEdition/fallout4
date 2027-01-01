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
