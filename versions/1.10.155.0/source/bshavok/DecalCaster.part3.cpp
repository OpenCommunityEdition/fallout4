#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x141da5820
// DecalCaster::GenerateDecalLayerCollisions   decalcaster.cpp:46
namespace f4m_141da5830 {
// DecalCaster_GenerateDecalLayerCollisions: choose a bit mask for the given variant and, when requested,
// clear the reserved bit groups from it.
uint64_t DecalCaster_GenerateDecalLayerCollisions(int index, bool filter)
{
    uint64_t mask = 0;
    switch (index)
    {
    case 0:
        mask = 0x20026636ULL;
        break;
    case 1:
        mask = 0x340000100ULL;
        break;
    }

    if (filter)
        return mask & 0xfffffffcfffffeffULL;
    return mask;
}
}   // namespace f4m_141da5830
