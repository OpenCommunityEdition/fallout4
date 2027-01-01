#include "f4_common.h"
#include "NiObject.h"
#include <xmmintrin.h>
#include <cmath>
#include <math.h>

// @f4 0x141c79cf0
// NiPSysSphericalCollider::IsEqual   nipsyssphericalcollider.cpp:249
namespace f4m_141c79d00 {
// NiPSysSphericalCollider::IsEqual (vtable slot 31): equal when the base
// collider data matches, both collider objects are equal (or both missing)
// and the radius is the same.
struct NiPSysSphericalCollider
{
	char pad00[0x40];
	NiObject* colliderObj;  // +0x40
	float radius;           // +0x48
};

bool NiPSysCollider_IsEqual(NiPSysSphericalCollider* self, NiPSysSphericalCollider* other);

bool NiPSysSphericalCollider_IsEqual(NiPSysSphericalCollider* self, NiPSysSphericalCollider* other)
{
	if (!NiPSysCollider_IsEqual(self, other))
		return false;
	if (self->colliderObj && !other->colliderObj || !self->colliderObj && other->colliderObj)
		return false;
	if (self->colliderObj && other->colliderObj && !self->colliderObj->IsEqual(other->colliderObj))
		return false;
	if (self->radius != other->radius)
		return false;
	return true;
}
}   // namespace f4m_141c79d00

// @f4 0x142af3db0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af3dc0 {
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
}   // namespace f4m_142af3dc0

// @f4 0x142af3dd0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af3de0 {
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
}   // namespace f4m_142af3de0
