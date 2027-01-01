#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x142b5edd0
// PowerUtils::`dynamic atexit destructor for 'SendPoweredOffC''
namespace f4m_142b5ede0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SendPoweredOffC_f;
void BSFixedString_dtor(void *object);

void PowerUtils_destroy_SendPoweredOffC() { BSFixedString_dtor(&SendPoweredOffC_f); }
}   // namespace f4m_142b5ede0
