#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>


// 1.10.163: 0x14245a3d0
namespace f4m_14245a3d0 {
extern "C" double FUN_142937abc(double x);
extern "C" double DAT_142c89528;
extern "C" double DAT_142c68000;
extern "C" double DAT_142db9700;
extern "C" double DAT_142db9708;

extern "C" int FUN_14245a3d0(int a, int b)
{
    double d = static_cast<double>(a) * DAT_142c89528 * static_cast<double>(b) + DAT_142c68000;
    d = FUN_142937abc(d);
    if (DAT_142db9700 >= d && d >= DAT_142db9708) {
        return static_cast<int>(d);
    }
    return 0;
}
}   // namespace f4m_14245a3d0

// 1.10.163: 0x14245a6a0
namespace f4m_14245a6a0 {
// FUN_14245a6a0: 1 when the value lies outside the range 95000..105000.

unsigned int FUN_14245a6a0(unsigned int a_value)
{
    return a_value - 95000 > 10000;
}
}   // namespace f4m_14245a6a0
