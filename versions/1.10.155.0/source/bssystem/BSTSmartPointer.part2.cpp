#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x141b45650
// BSTSmartPointerPrivate::IfHelperDummy   bstsmartpointer.cpp:14
namespace f4m_141b45660 {
extern "C" __declspec(dllimport) void __stdcall DebugBreak();
struct FUN_141b45660_Log;
extern FUN_141b45660_Log DAT_142e0f568;
void BSprintf(FUN_141b45660_Log* log, const char* text);

// Reasoned: the BSTSmartPointer "if helper" dummy: should never be called.
void BSTSmartPointerPrivate_IfHelperDummy()
{
    BSprintf(&DAT_142e0f568, "BSTSmartPointerPrivate::IfHelperDummy");
    DebugBreak();
}
}   // namespace f4m_141b45660
