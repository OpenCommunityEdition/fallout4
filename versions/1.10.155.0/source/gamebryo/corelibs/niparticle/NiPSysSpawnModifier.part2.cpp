#include "f4_common.h"
#include "NiObject.h"
#include <xmmintrin.h>
#include <cmath>
#include <math.h>

// @f4 0x141c792c0
// NiPSysSpawnModifier::SpawnParticles   nipsysspawnmodifier.cpp:58
namespace f4m_141c792d0 {
extern "C" float NiParticles_fGlobalEmissionScaleS; // NiParticles::fGlobalEmissionScaleS  // src: PDB 1.10.155
extern "C" float BSRandom_Float0To1(); // BSRandom::Float0To1  // src: PDB 1.10.155

struct ModelData
{
    char pad[0x90];
    void* m_pObject;
};

struct OldPSystem
{
    char pad[0x160];
    ModelData* m_spModelData;
};

struct SpawnEntry
{
    char pad[0x18];
    unsigned short m_usGeneration;
    char pad2[0x6];
};

struct NiPSysSpawnModifier
{
    char pad[0x30];
    unsigned short m_usNumSpawnGenerations; // src: PDB 1.10.155
    float m_fPercentageSpawned;            // src: PDB 1.10.155

    void SpawnParticles(float fCurrentTime, float fSpawnTime, unsigned short usOldIndex, OldPSystem* pkOldPSystem);
};

// NiPSysSpawnModifier::SpawnParticles  // src: PDB 1.10.155
void NiPSysSpawnModifier::SpawnParticles(float fCurrentTime, float fSpawnTime, unsigned short usOldIndex, OldPSystem* pkOldPSystem)
{
    OldPSystem* system = pkOldPSystem;
    unsigned short index = usOldIndex;
    void* modelDataPtr = system->m_spModelData;
    unsigned short numGenerations = m_usNumSpawnGenerations;
    SpawnEntry* entries = (SpawnEntry*)((ModelData*)modelDataPtr)->m_pObject;

    if (entries[index].m_usGeneration < numGenerations)
    {
        float randomValue = BSRandom_Float0To1();
        if (randomValue <= NiParticles_fGlobalEmissionScaleS * m_fPercentageSpawned)
            BSRandom_Float0To1();
    }
}
}   // namespace f4m_141c792d0

// @f4 0x142af3cd0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af3ce0 {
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
}   // namespace f4m_142af3ce0

// @f4 0x142af3cf0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af3d00 {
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
}   // namespace f4m_142af3d00
