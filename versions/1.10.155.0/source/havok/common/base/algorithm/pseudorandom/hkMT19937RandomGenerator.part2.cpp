#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fd4c30
// hkMT19937RandomGenerator::~hkMT19937RandomGenerator   hkmt19937randomgenerator.cpp:37
namespace f4m_141fd4c40 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMT19937RandomGenerator_dtor(int64_t argument1)
{
  int64_t value1;

  if (*(int64_t *)(argument1 + 8) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(0x9c0));
    *(uint64_t *)(argument1 + 8) = 0;
  }
  return;
}
}   // namespace f4m_141fd4c40

// @f4 0x141fd4d20
// hkMT19937RandomGenerator::getRand   hkmt19937randomgenerator.cpp:64
namespace f4m_141fd4d30 {
class hkMT19937RandomGenerator
{
public:
    unsigned int getRand();

protected:
    void generateNumbers();

    unsigned short m_index;     // 0x00
    unsigned int* m_state;      // 0x08
};

// src: PC_PDB_2019 0x141fd4d30
unsigned int hkMT19937RandomGenerator::getRand()
{
    if (m_index == 0)
        generateNumbers();

    unsigned int y = m_state[m_index];

    y ^= (y >> 11);
    y ^= (y << 7) & 0x9d2c5680u;
    y ^= (y << 15) & 0xefc60000u;
    m_index = (unsigned int)(m_index + 1u) % 624u;
    return y ^ (y >> 18);
}
}   // namespace f4m_141fd4d30
