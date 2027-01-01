#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c63010
// NiPSysEmitter::IsEqual   nipsysemitter.cpp:255
namespace f4m_141c63020 {
// NiPSysEmitter::IsEqual (vtable slot 31): equal when the base class data matches and
// the speed, declination, planar angle, color, radius and life span values are the same.

struct NiColorA
{
	float r, g, b, a;
};

bool NiColorA_op_differs(const NiColorA* left, const NiColorA* right);
struct NiPSysEmitter
{
	char pad00[0x34];
	float field34;  // +0x34
	float field38;  // +0x38
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
	NiColorA field4C;  // +0x4C
	float field5C;  // +0x5C
	float field60;  // +0x60
	float field64;  // +0x64
	float field68;  // +0x68
};

bool NiPSysModifier_IsEqual(NiPSysEmitter* self, NiPSysEmitter* other);

bool NiPSysEmitter_IsEqual(NiPSysEmitter* self, NiPSysEmitter* other)
{
	return NiPSysModifier_IsEqual(self, other) && other->field34 == self->field34
		&& other->field38 == self->field38
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44
		&& other->field48 == self->field48
		&& !NiColorA_op_differs(&other->field4C, &self->field4C)
		&& other->field5C == self->field5C
		&& other->field60 == self->field60
		&& other->field64 == self->field64
		&& other->field68 == self->field68;
}
}   // namespace f4m_141c63020

// @f4 0x142af2810
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af2820 {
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
}   // namespace f4m_142af2820

// @f4 0x142af2830
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af2840 {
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
}   // namespace f4m_142af2840
