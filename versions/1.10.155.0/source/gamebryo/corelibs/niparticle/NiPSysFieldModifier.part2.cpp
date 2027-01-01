#include "f4_common.h"
#include "NiObject.h"
#include <cmath>

// @f4 0x141c80510
// NiPSysFieldModifier::IsEqual   nipsysfieldmodifier.cpp:129
namespace f4m_141c80520 {
// NiPSysFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the field object, magnitude, attenuation, max-distance flag and max distance are the same.

struct NiPSysFieldModifier
{
	char pad00[0x30];
	NiObject* field30;  // +0x30
	float field38;  // +0x38
	float field3C;  // +0x3C
	bool field40;  // +0x40
	char pad41[0x3];
	float field44;  // +0x44
};

bool NiPSysModifier_IsEqual(NiPSysFieldModifier* self, NiPSysFieldModifier* other);

bool NiPSysFieldModifier_IsEqual(NiPSysFieldModifier* self, NiPSysFieldModifier* other)
{
	return NiPSysModifier_IsEqual(self, other) && !(self->field30 && !other->field30 || !self->field30 && other->field30) && (!self->field30 || !other->field30 || self->field30->IsEqual(other->field30))
		&& other->field38 == self->field38
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44;
}
}   // namespace f4m_141c80520

// @f4 0x142af40f0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af4100 {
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
}   // namespace f4m_142af4100

// @f4 0x142af4110
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af4120 {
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
}   // namespace f4m_142af4120
