#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include "BSSpinLock.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <new>
#include "BSTArray.h"

// @f4 0x141b43560
// `anonymous namespace'::GenerateCaseInsensitiveCRC   bsfixedstring.cpp:635
namespace f4m_141b43570 {
extern "C" __declspec(dllimport) uint64_t tolower(...);

extern uint8_t usCRCTable_f;

int GenerateCaseInsensitiveCRC_f(uint16_t *a1,char *a2)
{
    char v1;
    int v2;
    uint32_t v3;
    int v4;

    v1 = *a2;
    v3 = 0;
    v4 = 0;
    if (v1 != '\0') {
        do {
            a2 = a2 + 1;
            v2 = (int)(tolower((int)v1));
            v3 = (uint32_t)*(uint16_t *)(&usCRCTable_f + (uint64_t)(((int)(char)v2 ^ v3) & 0xff) * 2) ^ v3 >> 8;
            v4 = v4 + 1;
            v1 = *a2;
        } while (v1 != '\0');
        *a1 = (short)v3;
    }
    else {
        *a1 = 0;
    }
    return v4;
}
}   // namespace f4m_141b43570
