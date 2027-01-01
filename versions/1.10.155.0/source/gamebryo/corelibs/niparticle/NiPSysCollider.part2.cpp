#include "f4_common.h"
#include "NiObject.h"
#include <cmath>

// @f4 0x141c80f10
// NiPSysCollider::IsEqual   nipsyscollider.cpp:202
namespace f4m_141c80f20 {
// NiPSysCollider::IsEqual (vtable slot 31): equal when the base class data matches and
// the bounce, spawn/die flags, spawn modifier, both colliders in the chain and the collider object match.

struct NiPSysCollider
{
	char pad00[0x10];
	float field10;  // +0x10
	bool field14;  // +0x14
	bool field15;  // +0x15
	char pad16[0x2];
	NiObject* field18;  // +0x18
	char pad20[0x10];
	NiObject* field30;  // +0x30
	NiObject* field38;  // +0x38
};

bool NiObject_IsEqual(NiPSysCollider* self, NiPSysCollider* other);

bool NiPSysCollider_IsEqual(NiPSysCollider* self, NiPSysCollider* other)
{
	return NiObject_IsEqual(self, other) && self->field10 == other->field10
		&& self->field14 == other->field14
		&& self->field15 == other->field15
		&& !(self->field18 && !other->field18 || !self->field18 && other->field18) && (!self->field18 || !other->field18 || self->field18->IsEqual(other->field18))
		&& !(self->field30 && !other->field30 || !self->field30 && other->field30)
		&& !(self->field38 && !other->field38 || !self->field38 && other->field38) && (!self->field38 || !other->field38 || self->field38->IsEqual(other->field38));
}
}   // namespace f4m_141c80f20

// @f4 0x142af41d0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af41e0 {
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
}   // namespace f4m_142af41e0

// @f4 0x142af41f0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af4200 {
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
}   // namespace f4m_142af4200
