#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c63fb0
// NiPSysData::IsEqual   nipsysdata.cpp:354
namespace f4m_141c63fc0 {
// NiPSysData::IsEqual (vtable slot 31): equal when the base particles data
// matches, both have or lack rotation speeds, every particle info (and
// rotation speed) is equal, and the max-added and added counts are the same.

struct NiParticleInfo
{
	char data[0x20];
};

bool NiParticleInfo_IsEqual(NiParticleInfo* info, NiParticleInfo* other);

struct NiPSysData
{
	char pad00[0x14];
	uint16_t vertexCount;            // +0x14
	char pad16[0x90 - 0x16];
	NiParticleInfo* particleInfo;    // +0x90
	float* rotationSpeeds;           // +0x98
	uint16_t maxAdded;               // +0xA0
	uint16_t numAdded;               // +0xA2
};

bool NiParticlesData_IsEqual(NiPSysData* self, NiPSysData* other);

bool NiPSysData_IsEqual(NiPSysData* self, NiPSysData* other)
{
	if (!NiParticlesData_IsEqual(self, other))
		return false;
	if (self->rotationSpeeds && !other->rotationSpeeds || !self->rotationSpeeds && other->rotationSpeeds)
		return false;
	for (uint16_t i = 0; i < self->vertexCount; ++i) {
		if (!NiParticleInfo_IsEqual(&self->particleInfo[i], &other->particleInfo[i]))
			return false;
		if (self->rotationSpeeds && self->rotationSpeeds[i] != other->rotationSpeeds[i])
			return false;
	}
	if (self->maxAdded != other->maxAdded || self->numAdded != other->numAdded)
		return false;
	return true;
}
}   // namespace f4m_141c63fc0

// @f4 0x142af2ac0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af2ad0 {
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
}   // namespace f4m_142af2ad0

// @f4 0x142af2ae0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af2af0 {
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
}   // namespace f4m_142af2af0
