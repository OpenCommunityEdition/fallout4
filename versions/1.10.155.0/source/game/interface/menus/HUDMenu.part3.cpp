#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiObject.h"
#include <stdlib.h>
#include <type_traits>
#include "Actor.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <memory>
#include <atomic>

// @f4 0x142bf1b00
// `anonymous namespace'::`dynamic atexit destructor for 'HealthMeterFunc''
namespace f4m_142bf1b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HealthMeterFunc_f;
void BSFixedString_dtor(void *object);

void destroy_HealthMeterFunc() { BSFixedString_dtor(&HealthMeterFunc_f); }
}   // namespace f4m_142bf1b10

// @f4 0x142bf1b10
// `anonymous namespace'::`dynamic atexit destructor for 'MagickaFlashFunc''
namespace f4m_142bf1b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagickaFlashFunc_f;
void BSFixedString_dtor(void *object);

void destroy_MagickaFlashFunc() { BSFixedString_dtor(&MagickaFlashFunc_f); }
}   // namespace f4m_142bf1b20

// @f4 0x142bf1b20
// `anonymous namespace'::`dynamic atexit destructor for 'MagickaMeterFunc''
namespace f4m_142bf1b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagickaMeterFunc_f;
void BSFixedString_dtor(void *object);

void destroy_MagickaMeterFunc() { BSFixedString_dtor(&MagickaMeterFunc_f); }
}   // namespace f4m_142bf1b30

// @f4 0x142bf1b40
// `anonymous namespace'::`dynamic atexit destructor for 'StaminaFlashFunc''
namespace f4m_142bf1b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StaminaFlashFunc_f;
void BSFixedString_dtor(void *object);

void destroy_StaminaFlashFunc() { BSFixedString_dtor(&StaminaFlashFunc_f); }
}   // namespace f4m_142bf1b50

// @f4 0x142bf1b50
// `anonymous namespace'::`dynamic atexit destructor for 'StaminaHideFunc''
namespace f4m_142bf1b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StaminaHideFunc_f;
void BSFixedString_dtor(void *object);

void destroy_StaminaHideFunc() { BSFixedString_dtor(&StaminaHideFunc_f); }
}   // namespace f4m_142bf1b60

// @f4 0x142bf1b60
// `anonymous namespace'::`dynamic atexit destructor for 'StaminaMeterFunc''
namespace f4m_142bf1b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StaminaMeterFunc_f;
void BSFixedString_dtor(void *object);

void destroy_StaminaMeterFunc() { BSFixedString_dtor(&StaminaMeterFunc_f); }
}   // namespace f4m_142bf1b70
