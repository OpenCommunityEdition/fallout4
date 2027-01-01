#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>


// 1.10.163: 0x1424659e0
namespace f4m_1424659e0 {
extern "C" int FUN_14245a270(uint32_t* out, uint32_t value, int a3, int a4);

uint32_t FUN_1424659e0(uint32_t arg) {
    uint32_t out;
    if (arg > 0x7fffffffu || !FUN_14245a270(&out, arg, 0x7f, 0x1388))
        return 0;
    return out;
}
}   // namespace f4m_1424659e0

// 1.10.163: 0x142465ae0
namespace f4m_142465ae0 {
int FUN_14245a270(__int64, int, int, int);

int FUN_142465ae0(__int64 value, __int64 obj)
{
    unsigned int value2;
    __int64 value3;
    if (value == 0) goto done;
    if (obj == 0) goto done;
    if ((*(unsigned char*)((char*)obj + 8) & 128) == 0) goto done;
    if (*(unsigned char*)((char*)obj + 0x90) != 1) goto done;
    value2 = *(int*)((char*)obj + 0x8c);
    if (value2 <= 2147483647) goto done2;
    again:
    return 0;
    done:
    value2 = 0;
    done2:
    if ((unsigned int)FUN_14245a270((__int64)&value3, value2, 127, 5000) == 0) goto again;
    return (unsigned int)(int)value3;
}
}   // namespace f4m_142465ae0
