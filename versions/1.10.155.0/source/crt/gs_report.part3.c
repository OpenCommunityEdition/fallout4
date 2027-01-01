#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1429373ac
// __report_gsfailure   gs_report.c:129
namespace f4m_1429373bc {
extern "C" void __crtCapturePreviousContext(void* context);
extern "C" uint64_t __security_cookie;

extern uint8_t GS_ContextRecord[];
extern uint64_t DAT_146734988;
extern uint64_t DAT_146734928;
extern uint64_t DAT_146734800;
extern uint64_t DAT_146734910;
extern uint32_t GS_ExceptionRecord;
extern uint32_t DAT_1467347f4;
extern uint32_t DAT_146734808;
extern uint64_t DAT_146734810[];
extern uint64_t security_cookie_complement;
extern uint8_t GS_ExceptionPointers[];

void raise_securityfailure(void* descriptor);

void report_gsfailure(uint64_t stackCookie)
{
    if (IsProcessorFeaturePresent(0x17))
        __fastfail(2);

    __crtCapturePreviousContext(&GS_ContextRecord);

    DAT_146734988 = (uint64_t)_ReturnAddress();
    DAT_146734928 = (uint64_t)((char*)_AddressOfReturnAddress() + 8);
    DAT_146734800 = DAT_146734988;
    DAT_146734910 = stackCookie;

    GS_ExceptionRecord = 0xC0000409;
    DAT_1467347f4 = 1;
    DAT_146734808 = 1;
    DAT_146734810[0] = 2;

    uint64_t stackArgs[2];
    stackArgs[0] = __security_cookie;
    stackArgs[1] = security_cookie_complement;

    raise_securityfailure(&GS_ExceptionPointers);
}
}   // namespace f4m_1429373bc
