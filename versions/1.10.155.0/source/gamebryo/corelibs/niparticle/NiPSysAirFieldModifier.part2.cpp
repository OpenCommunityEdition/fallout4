#include "f4_common.h"
#include <cfloat>
#include <cmath>
#include <math.h>

// @f4 0x141c685a0
// NiPSysAirFieldModifier::IsEqual   nipsysairfieldmodifier.cpp:411
namespace f4m_141c685b0 {
// NiPSysAirFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysAirFieldModifier fields are the same.

struct NiPSysAirFieldModifier
{
	char pad00[0x60];
	float field60;  // +0x60
	float field64;  // +0x64
	float field68;  // +0x68
};

bool NiPSysFieldModifier_IsEqual(NiPSysAirFieldModifier* self, NiPSysAirFieldModifier* other);

bool NiPSysAirFieldModifier_IsEqual(NiPSysAirFieldModifier* self, NiPSysAirFieldModifier* other)
{
	return NiPSysFieldModifier_IsEqual(self, other) && other->field60 == self->field60 && other->field64 == self->field64 && other->field68 == self->field68;
}
}   // namespace f4m_141c685b0

// @f4 0x141c69080
// NiPSysAirFieldModifier::NiPSysAirFieldModifier   nipsysairfieldmodifier.cpp:49
namespace f4m_141c69090 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3& operator=(const NiPoint3& kPt) {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    bool operator==(const NiPoint3& kPt) const {
        return (x == kPt.x) && (y == kPt.y) && (z == kPt.z);
    }

    void Unitize();
};

extern const NiPoint3 NiPoint3_UNIT_X;
extern const NiPoint3 NiPoint3_ZERO;
extern const NiPoint3 NiPSysAirFieldModifier_m_ckUninitializePosition;

class NiPSysFieldModifier {
protected:
    NiPSysFieldModifier();

public:
    virtual void VFunc0();

    uint64_t m_field08;
    uint64_t m_field10;
    uint64_t m_field18;
    uint64_t m_field20;
    uint64_t m_field28;
    uint64_t m_field30;
    uint64_t m_field38;
    uint64_t m_field40;
    uint64_t m_field48;
};

class NiPSysAirFieldModifier : public NiPSysFieldModifier {
protected:
    NiPSysAirFieldModifier();

public:
    void SetDirection(const NiPoint3& kDirection) {
        m_kDirection = kDirection;
        m_kUnitDirection = kDirection;
        m_kUnitDirection.Unitize();
        if (m_kUnitDirection == NiPoint3_ZERO) {
            m_kUnitDirection = NiPoint3_UNIT_X;
        }
    }

    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

// src: PC_PDB_2019 0x141c69090
NiPSysAirFieldModifier::NiPSysAirFieldModifier() :
    m_bInheritRotation(false),
    m_bComponentOnly(false),
    m_bEnableSpread(false)
{
    SetDirection(-NiPoint3_UNIT_X);
    m_fAirFriction = 0.0f;
    m_fInheritVelocity = 0.0f;
    m_fSpread = 0.0f;
    m_kLastFieldPosition = NiPSysAirFieldModifier_m_ckUninitializePosition;
    m_fLastUpdateTime = FLT_MAX;
}
}   // namespace f4m_141c69090

// @f4 0x141c69a30
// NiPSysAirFieldModifier::SetDirection   nipsysairfieldmodifier.inl:39
namespace f4m_141c69a40 {
class NiPoint3 {
public:
    void Unitize();

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    bool operator==(const NiPoint3& other) const { return x == other.x && y == other.y && z == other.z; }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO and NiPoint3::UNIT_X.
extern NiPoint3 NiPoint3_ZERO;
extern NiPoint3 NiPoint3_UNIT_X;

class NiPSysAirFieldModifier {
public:
    void SetDirection(const NiPoint3& kDirection);

    uint8_t pad00[0x50];
    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

// src: PC_PDB_2019 0x141c69a40
void NiPSysAirFieldModifier::SetDirection(const NiPoint3& kDirection) {
    m_kDirection = kDirection;
    m_kUnitDirection = kDirection;
    m_kUnitDirection.Unitize();
    if (m_kUnitDirection == NiPoint3_ZERO) {
        m_kUnitDirection = NiPoint3_UNIT_X;
    }
}
}   // namespace f4m_141c69a40

// @f4 0x142af2e40
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af2e50 {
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
}   // namespace f4m_142af2e50

// @f4 0x142af2e60
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af2e70 {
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
}   // namespace f4m_142af2e70
