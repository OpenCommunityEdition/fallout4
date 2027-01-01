#include "f4_common.h"
#include "NiObject.h"
#include <cmath>
#include <math.h>

// @f4 0x141c754f0
// NiPSysPlanarCollider::IsEqual   nipsysplanarcollider.cpp:315
namespace f4m_141c75500 {
// NiPSysPlanarCollider::IsEqual (vtable slot 31): equal when the base class data matches and
// the collider object, width, height and axes are the same.

struct NiPSysPlanarCollider
{
	char pad00[0x40];
	NiObject* field40;  // +0x40
	float field48;  // +0x48
	float field4C;  // +0x4C
	float field50;  // +0x50
	float field54;  // +0x54
	float field58;  // +0x58
	float field5C;  // +0x5C
	float field60;  // +0x60
	float field64;  // +0x64
};

bool NiPSysCollider_IsEqual(NiPSysPlanarCollider* self, NiPSysPlanarCollider* other);

bool NiPSysPlanarCollider_IsEqual(NiPSysPlanarCollider* self, NiPSysPlanarCollider* other)
{
	return NiPSysCollider_IsEqual(self, other) && !(self->field40 && !other->field40 || !self->field40 && other->field40) && (!self->field40 || !other->field40 || self->field40->IsEqual(other->field40))
		&& self->field48 == other->field48
		&& self->field4C == other->field4C
		&& self->field50 == other->field50
		&& self->field54 == other->field54
		&& self->field58 == other->field58
		&& self->field5C == other->field5C
		&& self->field60 == other->field60
		&& self->field64 == other->field64;
}
}   // namespace f4m_141c75500

// @f4 0x142af3aa0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af3ab0 {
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
}   // namespace f4m_142af3ab0

// @f4 0x142af3ac0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af3ad0 {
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
}   // namespace f4m_142af3ad0
