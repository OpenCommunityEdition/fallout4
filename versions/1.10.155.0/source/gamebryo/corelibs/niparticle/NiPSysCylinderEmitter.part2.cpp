#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c623a0
// NiPSysCylinderEmitter::IsEqual   nipsyscylinderemitter.cpp:118
namespace f4m_141c623b0 {
// NiPSysCylinderEmitter::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysCylinderEmitter fields are the same.

struct NiPSysCylinderEmitter
{
	char pad00[0x78];
	float field78;  // +0x78
	float field7C;  // +0x7C
};

bool NiPSysVolumeEmitter_IsEqual(NiPSysCylinderEmitter* self, NiPSysCylinderEmitter* other);

bool NiPSysCylinderEmitter_IsEqual(NiPSysCylinderEmitter* self, NiPSysCylinderEmitter* other)
{
	return NiPSysVolumeEmitter_IsEqual(self, other) && self->field78 == other->field78 && self->field7C == other->field7C;
}
}   // namespace f4m_141c623b0

// @f4 0x142af2730
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af2740 {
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
}   // namespace f4m_142af2740

// @f4 0x142af2750
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af2760 {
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
}   // namespace f4m_142af2760
