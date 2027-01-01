#include "f4_common.h"
#include "NiObject.h"
#include <cmath>
#include <math.h>

// @f4 0x141c6a9b0
// NiPSysBombModifier::IsEqual   nipsysbombmodifier.cpp:225
namespace f4m_141c6a9c0 {
// NiPSysBombModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the bomb object, axis, decay, strength and decay/symmetry types are the same.

struct NiPSysBombModifier
{
	char pad00[0x30];
	NiObject* field30;  // +0x30
	float field38;  // +0x38
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
	uint32_t field4C;  // +0x4C
	uint32_t field50;  // +0x50
};

bool NiPSysModifier_IsEqual(NiPSysBombModifier* self, NiPSysBombModifier* other);

bool NiPSysBombModifier_IsEqual(NiPSysBombModifier* self, NiPSysBombModifier* other)
{
	return NiPSysModifier_IsEqual(self, other) && !(self->field30 && !other->field30 || !self->field30 && other->field30) && (!self->field30 || !other->field30 || self->field30->IsEqual(other->field30))
		&& self->field38 == other->field38
		&& self->field3C == other->field3C
		&& self->field40 == other->field40
		&& self->field44 == other->field44
		&& self->field48 == other->field48
		&& self->field4C == other->field4C
		&& self->field50 == other->field50;
}
}   // namespace f4m_141c6a9c0

// @f4 0x142af2f90
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af2fa0 {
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
}   // namespace f4m_142af2fa0

// @f4 0x142af2fb0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af2fc0 {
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
}   // namespace f4m_142af2fc0
