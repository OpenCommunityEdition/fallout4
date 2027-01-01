#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <atomic>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stddef.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <ctype.h>
#include "BSScrapArray.h"
#include "Actor.h"
#include "BSFixedString.h"

// @f4 0x140c52060
// ActiveEffect::Finish   activeeffect.h:334
namespace f4m_140c52070 {
class ActiveEffect;

// src: RTTI (slot 23 of ActiveEffect's vtable, shared with 9 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_Finish(ActiveEffect* object)
{
}
}   // namespace f4m_140c52070

// @f4 0x140c52070
// ActiveEffect::FromWornEnchantment   activeeffect.h:242
namespace f4m_140c52080 {
struct Obj {
    char m_pad_0x0[0x84];
    unsigned m_value;
};

unsigned ActiveEffect_FromWornEnchantment(Obj* self) { return (self->m_value >> 8) & 1; }
}   // namespace f4m_140c52080

// @f4 0x140c522e0
// ActiveEffect::Start   activeeffect.h:329
namespace f4m_140c522f0 {
class ActiveEffect;

// src: RTTI (slot 22 of ActiveEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_Start(ActiveEffect* object)
{
}
}   // namespace f4m_140c522f0

// @f4 0x140c522f0
// ActiveEffect::Update   activeeffect.h:193
namespace f4m_140c52300 {
class ActiveEffect;

// src: RTTI (slot 5 of ActiveEffect's vtable, shared with 8 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_Update(ActiveEffect* object)
{
}
}   // namespace f4m_140c52300
