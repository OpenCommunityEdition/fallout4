#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141b16920
// BSCoreUtils::StackTrace::SetCaptureDepth   bscoreutils.cpp:20
namespace f4m_141b16930 {
extern unsigned int BSCoreUtils_StackTrace_uiFramesS;

// src: reasoned; stores the value, capped at 64. Name unknown.
void BSCoreUtils_StackTrace_SetCaptureDepth(unsigned int value)
{
    BSCoreUtils_StackTrace_uiFramesS = value < 0x40 ? value : 0x40;
}
}   // namespace f4m_141b16930
