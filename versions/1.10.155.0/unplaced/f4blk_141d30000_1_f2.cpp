#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <stdint.h>


// 1.10.163: 0x141d31df0
namespace f4m_141d31df0 {
void FUN_141d31df0(uint64_t arg1, uint64_t arg2, float arg3)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0xf8c);
    if (!(arg3 != value1)) {
        const float value91 = *reinterpret_cast<const float*>(arg1 + 0xf88);
        if (!(arg3 != value91)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0xfa8) = 0;
        } else {
            *reinterpret_cast<uint8_t*>(arg1 + 0xfa8) = 1;
        }
    } else {
        *reinterpret_cast<uint8_t*>(arg1 + 0xfa8) = 1;
    }
}
}   // namespace f4m_141d31df0
