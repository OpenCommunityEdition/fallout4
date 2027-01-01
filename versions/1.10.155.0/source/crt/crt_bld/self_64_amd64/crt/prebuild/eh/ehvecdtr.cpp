#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x1429372f8
// ArrayUnwindFilter   ehvecdtr.cpp:89
namespace f4m_142937308 {
__declspec(noreturn) void terminate();

int ArrayUnwindFilter_f(void** exceptionInfo)
{
    uint32_t code = *(uint32_t*)(*exceptionInfo);
    if (code == 0xe06d7363)
    {
        terminate();
    }
    return 0;
}
}   // namespace f4m_142937308

// @f4 0x142937314
// __ArrayUnwind   ehvecdtr.cpp:112
namespace f4m_142937324 {
static int ArrayUnwindFilter(void* pExPtrs)
{
    if (pExPtrs) {
        std::terminate();
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

// src: PC_PDB_2019 0x142937324
void __ArrayUnwind(void* ptr, unsigned __int64 size, int count, void (*pDtor)(void*))
{
    __try {
        while (--count >= 0) {
            ptr = (char*)ptr - size;
            (*pDtor)(ptr);
        }
    } __except (ArrayUnwindFilter(GetExceptionInformation())) {
    }
}
}   // namespace f4m_142937324
