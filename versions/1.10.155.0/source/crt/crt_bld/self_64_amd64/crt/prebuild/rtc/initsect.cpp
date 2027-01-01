#include "f4_common.h"
#include <excpt.h>
#include <intrin.h>

// @f4 0x142937e30
// _RTC_Initialize   initsect.cpp:49
namespace f4m_142937e40 {
typedef void (*HookFn)();

extern HookFn rtc_izz[];

namespace N
{
    extern HookFn rtc_izz[];
}

void RTC_Initialize()
{
    HookFn* f = rtc_izz;
    HookFn* const last = N::rtc_izz;
    goto test;

next:
    if (HookFn hook = *f)
        hook();
    ++f;

test:
    if (f < last)
        goto next;
}
}   // namespace f4m_142937e40

// @f4 0x142937e68
// _RTC_Terminate   initsect.cpp:63
namespace f4m_142937e78 {
typedef void (*HookFn)();

extern HookFn rtc_tzz[];

namespace N
{
    extern HookFn rtc_tzz[];
}

void RTC_Terminate()
{
    HookFn* f = rtc_tzz;
    HookFn* const last = N::rtc_tzz;
    goto test;

next:
    if (HookFn hook = *f)
        hook();
    ++f;

test:
    if (f < last)
        goto next;
}
}   // namespace f4m_142937e78
