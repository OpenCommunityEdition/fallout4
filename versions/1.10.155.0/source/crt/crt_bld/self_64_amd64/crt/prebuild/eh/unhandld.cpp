#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937c10
// __CxxUnhandledExceptionFilter   unhandld.cpp:37
namespace f4m_142937c20 {
__declspec(noreturn) void terminate();

// Terminates (terminate) on a C++ exception (magic 0x19930520..22 or 0x1994000); otherwise 0.
LONG __CxxUnhandledExceptionFilter(EXCEPTION_POINTERS* pointers)
{
    EXCEPTION_RECORD* record = pointers->ExceptionRecord;
    if (record->ExceptionCode == 0xE06D7363 && record->NumberParameters == 4) {
        DWORD magic = static_cast<DWORD>(record->ExceptionInformation[0]);
        if (magic - 0x19930520 <= 2 || magic == 0x1994000) {
            terminate();
        }
    }
    return 0;
}
}   // namespace f4m_142937c20

// @f4 0x142937c48
// __CxxSetUnhandledExceptionFilter   unhandld.cpp:56
namespace f4m_142937c58 {
uint64_t crtSetUnhandledExceptionFilter(uint64_t);

extern unsigned char CxxUnhandledExceptionFilter[];

uint32_t CxxSetUnhandledExceptionFilter()
{
    crtSetUnhandledExceptionFilter(reinterpret_cast<uintptr_t>(CxxUnhandledExceptionFilter));
    return 0;
}
}   // namespace f4m_142937c58
