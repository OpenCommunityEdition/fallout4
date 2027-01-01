#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <functional>
#include <new>
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include <ctype.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include <cstdint>
#include <windows.h>
#include <cstdlib>
#include <stddef.h>

// @f4 0x142bf8240
// `anonymous namespace'::`dynamic atexit destructor for 'sQuestScriptC''
namespace f4m_142bf8250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sQuestScriptC_f;
void BSFixedString_dtor(void *object);

void destroy_sQuestScriptC() { BSFixedString_dtor(&sQuestScriptC_f); }
}   // namespace f4m_142bf8250
