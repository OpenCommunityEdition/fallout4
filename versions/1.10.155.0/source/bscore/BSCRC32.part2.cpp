#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <cctype>
#include <ctype.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <string.h>

// @f4 0x141b10440
// BSCRC32::GetCRCTable   bscrc32.cpp:19
namespace f4m_141b10450 {
extern void* uiCRCTable_f[];

void BSCRC32_GetCRCTable(void** apObject)
{
	*apObject = uiCRCTable_f;
}
}   // namespace f4m_141b10450
