#include "f4_common.h"
#include <stdint.h>

// @f4 0x1429afa30
// `dynamic initializer for 'NiTAbstractPoolAllocator<unsigned int>::ms_kSpinLock''   defines.cpp:16
namespace f4m_1429afa40 {
extern uint32_t DAT_1458d4c34;

void init_ms_kSpinLock()
{
    DAT_1458d4c34 = 0;
}
}   // namespace f4m_1429afa40
