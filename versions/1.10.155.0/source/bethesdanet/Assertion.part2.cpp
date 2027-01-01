#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>

// @f4 0x14259b480
// ?DefaultAssertHandler@bnet@@YA_NPEBD00H@Z
namespace f4m_14259b490 {
uint64_t bnet_Logger_Log(uint32_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t bnet_Logger_s_logFct;
extern uint32_t bnet_Logger_s_minSeverity;
extern uint32_t bnet_Logger_s_maxDetail;
extern unsigned char DAT_14303c610[];

uint8_t bnet_DefaultAssertHandler(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = bnet_Logger_s_logFct;
    if (value1 == 0) {
        return 0;
    }
    const uint32_t value2 = bnet_Logger_s_minSeverity;
    if (static_cast<int32_t>(value2) > static_cast<int32_t>(6)) {
        return 0;
    }
    const uint32_t value3 = bnet_Logger_s_maxDetail;
    if (static_cast<int32_t>(value3) < static_cast<int32_t>(0)) {
        return 0;
    }
    bnet_Logger_Log(6, reinterpret_cast<uintptr_t>(DAT_14303c610), arg3, arg4, arg1, arg2);
    return 0;
}
}   // namespace f4m_14259b490
