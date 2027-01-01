#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x142971880
// BSStreamParserData::~BSStreamParserData   bsstreamparser.cpp:17
namespace f4m_142971890 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142eb90d8[];
}

void BSStreamParserData_dtor(void* self)
{
    *(void**)self = DAT_142eb90d8;
}
}   // namespace f4m_142971890
