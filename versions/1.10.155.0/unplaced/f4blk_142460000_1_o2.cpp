#include "f4_common.h"


// 1.10.163: 0x142461020
namespace f4m_142461020 {
int FUN_14245a270(uint32_t* handle, uint32_t first, uint32_t second, uint32_t timeout);
int FUN_14245a6a0(uint32_t handle);

// Opens a handle for the two values with a 100000 timeout and starts it; returns nonzero on failure.
int FUN_142461020(uint32_t first, uint32_t second)
{
    uint32_t handle;
    if (FUN_14245a270(&handle, first, second, 100000) && !FUN_14245a6a0(handle))
        return 0;
    return 1;
}
}   // namespace f4m_142461020
