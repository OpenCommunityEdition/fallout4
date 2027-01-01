#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <math.h>
#include <cmath>

// @f4 0x141c6cbf0
// NiPSysBoxEmitter::IsEqual   nipsysboxemitter.cpp:116
namespace f4m_141c6cc00 {
// NiPSysBoxEmitter::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysBoxEmitter fields are the same.

struct NiPSysBoxEmitter
{
	char pad00[0x78];
	float field78;  // +0x78
	float field7C;  // +0x7C
	float field80;  // +0x80
};

bool NiPSysVolumeEmitter_IsEqual(NiPSysBoxEmitter* self, NiPSysBoxEmitter* other);

bool NiPSysBoxEmitter_IsEqual(NiPSysBoxEmitter* self, NiPSysBoxEmitter* other)
{
	return NiPSysVolumeEmitter_IsEqual(self, other) && self->field78 == other->field78 && self->field7C == other->field7C && self->field80 == other->field80;
}
}   // namespace f4m_141c6cc00

// @f4 0x142af3070
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af3080 {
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
}   // namespace f4m_142af3080

// @f4 0x142af3090
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af30a0 {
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
}   // namespace f4m_142af30a0
