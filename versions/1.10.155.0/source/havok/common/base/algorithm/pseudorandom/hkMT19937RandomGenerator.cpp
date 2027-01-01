#include "havok/common/base/algorithm/pseudorandom/hkmt19937randomgenerator.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

hkMT19937RandomGenerator::hkMT19937RandomGenerator() : m_state(0) {}

void hkMT19937RandomGenerator::initialize(unsigned int seed) {
    if (!m_state)
        m_state = static_cast<unsigned int *>(hkMemoryRouter::getInstance().heap().blockAlloc(2496));
    *m_state = seed;
    for (unsigned int i = 1; i < 624; ++i)
        m_state[i] = 1812433253 * (m_state[i - 1] ^ m_state[i - 1] >> 30) + i;
    m_index = 0;
}

void hkMT19937RandomGenerator::generateNumbers() {
    for (unsigned int i = 0; i < 624; ++i) {
        unsigned int *mt = m_state;
        unsigned int y = (mt[(i + 1) % 624] ^ mt[i]) & 0x7FFFFFFF ^ mt[i];
        mt[i] = mt[(i + 397) % 624] ^ y >> 1;
        if (y & 1)
            m_state[i] ^= 2567483615;
    }
}
