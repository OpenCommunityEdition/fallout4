#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140f3eda0
// BSPathingActorAttributes::QAllowWarpOnConsecutiveFailure   bspathingactorattributes.h:191
namespace f4m_140f3edb0 {
struct Object_140f3edb0
{
    uint32_t BSPathingActorAttributes_QAllowWarpOnConsecutiveFailure() const;

    uint8_t unk00[0x18];
    uint32_t unkBits : 10; // 0x18
    uint32_t flag : 1;    // bit 10
};

// Returns flag bit 10.
uint32_t Object_140f3edb0::BSPathingActorAttributes_QAllowWarpOnConsecutiveFailure() const
{
    return flag;
}
}   // namespace f4m_140f3edb0
