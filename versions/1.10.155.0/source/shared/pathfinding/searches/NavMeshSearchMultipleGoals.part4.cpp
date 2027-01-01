#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>

// @f4 0x14078d2c0
// NavMeshSearchMultipleGoals::IsGoalNode   navmeshsearchmultiplegoals.cpp:97
namespace f4m_14078d2d0 {
// The lookup key.  src: reasoned name
struct Key {
    uint8_t m_pad000[0x40];
    uint64_t m_uField40;   // +0x40
};

// The search state.  src: RTTI (NavMeshSearchMultipleGoals)
struct Self {
    uint8_t m_pad000[0x1c0];
    uint32_t* m_pField1c0;   // +0x1c0
    uint8_t m_pad1c8[8];
    uint32_t m_uField1d0;    // +0x1d0
    uint8_t m_pad1d4[4];
    uint32_t m_uField1d8;    // +0x1d8
};

// Finds the key in the id array and records its index.  src: reasoned name
bool NavMeshSearchMultipleGoals_IsGoalNode(Self* self, Key* key)
{
    bool found = false;

    for (uint32_t i = 0; i < self->m_uField1d0; i++)
    {
        if (found)
            break;

        if (key->m_uField40 == self->m_pField1c0[i])
        {
            self->m_uField1d8 = i;
            found = true;
        }
    }

    return found;
}
}   // namespace f4m_14078d2d0
