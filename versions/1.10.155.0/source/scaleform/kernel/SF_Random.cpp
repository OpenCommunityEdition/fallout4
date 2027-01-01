#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x142355770
// Scaleform::Alg::Random::Generator::Generator   sf_random.cpp:73
namespace f4m_142355780 {
uint64_t Scaleform_Timer_GetTicksMs();
uint64_t Random_Generator_SeedRandom(uint64_t, uint32_t);

uint64_t Random_Generator_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0x587c4;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 7;
    const uint64_t callResult1 = Scaleform_Timer_GetTicksMs();
    Random_Generator_SeedRandom(arg1, static_cast<uint32_t>(callResult1));
    return arg1;
}
}   // namespace f4m_142355780

// @f4 0x1423557a0
// Scaleform::Alg::Random::Generator::GetUnitFloat   sf_random.cpp:125
namespace f4m_1423557b0 {
namespace Scaleform { namespace Alg { namespace Random {

class Generator
{
public:
    uint32_t Q[8];
    uint32_t C;
    uint32_t I;

    uint32_t NextRandom()
    {
        uint64_t t, a = 716514398U;
        uint32_t x, r = 0xfffffffe;
        I = (I + 1) & 7;
        t = a * Q[I] + C;
        C = uint32_t(t >> 32);
        x = uint32_t(t + C);
        if (x < C)
        {
            x++;
            C++;
        }
        return (Q[I] = r - x);
    }

    float GetUnitFloat();
};

// src: PC_PDB_2019 0x1423557b0
float Generator::GetUnitFloat()
{
    return (NextRandom() >> 8) / 16777215.0f;
}

}}}
}   // namespace f4m_1423557b0

// @f4 0x142355800
// Scaleform::Alg::Random::GetUnitFloat   sf_random.cpp:35
namespace f4m_142355810 {
// State for the small PRNG that backs this helper.
extern "C" {
extern uint32_t DAT_1438a047c;      // ring index
extern uint32_t Generator_1_f[8];   // ring of saved generator values
extern uint32_t DAT_1438a0478;      // multiplier/seed accumulator
extern float DAT_142e3acc8;         // normalization divisor
}

// Alg_Random_GetUnitFloat: 108 bytes.
float Alg_Random_GetUnitFloat(void)
{
    uint32_t index = (DAT_1438a047c + 1u) & 7u;
    DAT_1438a047c = index;

    uint64_t value = Generator_1_f[index];
    uint64_t product = value * 0x2ab5245eULL + DAT_1438a0478;
    uint32_t high = (uint32_t)(product >> 32);
    DAT_1438a0478 = high;

    uint32_t mixed = (uint32_t)(product >> 32) + (uint32_t)product;
    if (mixed < high) {
        ++mixed;
        ++high;
        DAT_1438a0478 = high;
    }

    uint32_t next = (uint32_t)-2 - mixed;
    Generator_1_f[index] = next;
    return (float)(next >> 8) / DAT_142e3acc8;
}
}   // namespace f4m_142355810

// @f4 0x142355870
// Scaleform::Alg::Random::Generator::NextRandom   sf_random.cpp:100
namespace f4m_142355880 {
struct RandomGenerator {
    uint32_t Random_Generator_NextRandom();

    uint32_t state[8];
    uint32_t carry;
    uint32_t index;
};

// Returns the next value of the multiply-with-carry sequence.
uint32_t RandomGenerator::Random_Generator_NextRandom() {
    index = (index + 1) & 7;
    uint32_t* slot = &state[index];
    uint64_t product = static_cast<uint64_t>(*slot) * 0x2ab5245e + carry;
    carry = static_cast<uint32_t>(product >> 32);
    uint32_t value = static_cast<uint32_t>(product) + carry;
    if (value < carry) {
        ++value;
        ++carry;
    }
    return *slot = 0xfffffffe - value;
}
}   // namespace f4m_142355880

// @f4 0x1423558c0
// Scaleform::Alg::Random::NextRandom   sf_random.cpp:25
namespace f4m_1423558d0 {
extern unsigned int Generator_1_f[8];
extern unsigned int DAT_1438a0478;
extern unsigned int DAT_1438a047c;
namespace Scaleform { namespace Alg {
class Random
{
public:
    static unsigned long Alg_Random_NextRandom();
};
// src: PC_PDB_2019 0x1423558d0
unsigned long Random::Alg_Random_NextRandom()
{
    DAT_1438a047c = (DAT_1438a047c + 1) & 7;
    unsigned int* pSeed = &Generator_1_f[DAT_1438a047c];
    unsigned long long t = (unsigned long long)0x2ab5245e * *pSeed + DAT_1438a0478;
    DAT_1438a0478 = (unsigned int)(t >> 32);
    unsigned int x = (unsigned int)t + DAT_1438a0478;
    if (x < DAT_1438a0478)
    {
        x++;
        DAT_1438a0478++;
    }
    return *pSeed = 0xfffffffe - x;
}
}}
}   // namespace f4m_1423558d0

// @f4 0x142355920
// Scaleform::Alg::Random::Generator::SeedRandom   sf_random.cpp:84
namespace f4m_142355930 {
// src: reasoned name (complement-multiply-with-carry generator, lag 8: Marsaglia's start carry 362436)
class CMWCRandom {
public:
    void Seed(uint32_t seed);

    uint32_t state[8];
    uint32_t carry;
    uint32_t index;
};

// fills the lag table from an xorshift sequence started at seed, then resets the carry and the index
void CMWCRandom::Seed(uint32_t seed)
{
    uint32_t x = seed;
    for (int i = 0; i < 8; i++) {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        state[i] = x;
    }
    carry = 362436;
    index = 7;
}
}   // namespace f4m_142355930

// @f4 0x142355a30
// Scaleform::Alg::Random::SeedRandom   sf_random.cpp:30
namespace f4m_142355a40 {
extern unsigned char Generator_1_f[];
void Random_Generator_SeedRandom(void*, int);

void Alg_Random_SeedRandom(int apArg1)
{
    Random_Generator_SeedRandom(Generator_1_f, apArg1);
}
}   // namespace f4m_142355a40

// @f4 0x142b31700
// Scaleform::Alg::`dynamic initializer for 'Generator_1''   sf_random.cpp:22
namespace f4m_142b31710 {
// src: reasoned name (complement-multiply-with-carry generator, lag 8: Marsaglia's start carry 362436)
class CMWCRandom {
public:
    uint32_t state[8];
    uint32_t carry;
    uint32_t index;
};

uint32_t Scaleform_Timer_GetTicksMs();
void Random_Generator_SeedRandom(CMWCRandom* random, uint32_t seed);
extern CMWCRandom Generator_1_f;

// seeds the shared generator from the system tick count at startup
void Scaleform_Alg_init_Generator_1()
{
    Random_Generator_SeedRandom(&Generator_1_f, Scaleform_Timer_GetTicksMs());
}
}   // namespace f4m_142b31710
