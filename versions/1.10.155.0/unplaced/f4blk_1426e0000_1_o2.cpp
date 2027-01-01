#include "f4_common.h"
#include <stdlib.h>
#include <new>


// 1.10.163: 0x1426e1020
namespace f4m_1426e1020 {
extern "C" const char* FUN_1426e1020(const char* str, int32_t* out)
{
    const char* p = str;
    int32_t value = 0;
    int32_t negative = 0;
    if (*p == '-') {
        negative = 1;
        ++p;
    }
    char c = *p;
    while (c >= '0' && c <= '9') {
        value = value * 10 + (c - '0');
        ++p;
        c = *p;
    }
    if (negative) {
        value = -value;
    }
    *out = value;
    return p;
}
}   // namespace f4m_1426e1020
