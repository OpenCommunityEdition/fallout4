#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <math.h>
#include <cmath>

// @f4 0x141c7bcd0
// NiPSysVortexFieldModifier::IsEqual   nipsysvortexfieldmodifier.cpp:267
namespace f4m_141c7bce0 {
// NiPSysVortexFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysVortexFieldModifier fields are the same.

struct NiPSysVortexFieldModifier
{
	char pad00[0x50];
	float field50;  // +0x50
	float field54;  // +0x54
	float field58;  // +0x58
};

bool NiPSysFieldModifier_IsEqual(NiPSysVortexFieldModifier* self, NiPSysVortexFieldModifier* other);

bool NiPSysVortexFieldModifier_IsEqual(NiPSysVortexFieldModifier* self, NiPSysVortexFieldModifier* other)
{
	return NiPSysFieldModifier_IsEqual(self, other) && other->field50 == self->field50 && other->field54 == self->field54 && other->field58 == self->field58;
}
}   // namespace f4m_141c7bce0

// @f4 0x141c7cf70
// NiPSysVortexFieldModifier::VortexDirection   nipsysvortexfieldmodifier.inl:27
namespace f4m_141c7cf80 {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    NiPoint3 UnitCross(const NiPoint3& pt) const;

    float x, y, z;
};

// NiPoint3::ZERO
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x141c7cf80 (Gamebryo/CoreLibs/NiParticle/NiPSysVortexFieldModifier.cpp)
class NiPSysVortexFieldModifier
{
public:
    NiPoint3 VortexDirection(NiPoint3& kVortexPos, NiPoint3& kDirection, NiPoint3& kParticle);
};

// The direction a particle is pushed around the vortex axis: perpendicular to both the axis and the
// particle's offset from it (no push for a particle on the axis).
NiPoint3 NiPSysVortexFieldModifier::VortexDirection(NiPoint3& kVortexPos, NiPoint3& kDirection, NiPoint3& kParticle)
{
    NiPoint3 kOffset = kParticle - kVortexPos;
    NiPoint3 kRadial = kOffset - kDirection * (kDirection * kOffset);
    if (kRadial == NiPoint3_ZERO)
        return kRadial;
    return kDirection.UnitCross(kRadial);
}
}   // namespace f4m_141c7cf80

// @f4 0x142af3e90
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af3ea0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142af3ea0

// @f4 0x142af3eb0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af3ec0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142af3ec0
