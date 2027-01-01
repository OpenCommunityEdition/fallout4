#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937360
// __raise_securityfailure   gs_report.c:64
namespace f4m_142937370 {
extern "C" void __cdecl __crt_debugger_hook(int reserved);
extern "C" LONG __cdecl __crtUnhandledException(EXCEPTION_POINTERS* pointers);
extern "C" void __cdecl __crtTerminateProcess(UINT code);
extern int DebuggerWasPresent;

// Reports the unhandled exception (with the debugger hook), then terminates with STATUS_STACK_BUFFER_OVERRUN.
void raise_securityfailure(EXCEPTION_POINTERS* pointers)
{
    DebuggerWasPresent = IsDebuggerPresent();
    __crt_debugger_hook(1);
    __crtUnhandledException(pointers);
    if (!DebuggerWasPresent) {
        __crt_debugger_hook(1);
    }
    __crtTerminateProcess(0xC0000409);
}
}   // namespace f4m_142937370

// @f4 0x142937480
// __report_rangecheckfailure   gs_report.c:480
namespace f4m_142937490 {
struct Value {
    uint64_t x;
};

void* report_securityfailure(uint64_t);

void* report_rangecheckfailure(Value v)
{
    return report_securityfailure(8);
}
}   // namespace f4m_142937490
