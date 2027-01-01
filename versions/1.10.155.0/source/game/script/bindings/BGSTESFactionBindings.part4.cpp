#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"

// @f4 0x1413eb640
// `GameScript::BindTESFactionToScript'::`6'::mem_Faction_SetPlayerExpelled::Faction_SetPlayerExpelled   bgstesfactionbindings.cpp:413
namespace f4m_1413eb650 {
void TESFaction_SetFlag(void*, unsigned, bool);

void f_6_mem_Faction_SetPlayerExpelled_Faction_SetPlayerExpelled_2(void*, void*, void* faction, bool enabled)
{
    TESFaction_SetFlag(faction, 4, enabled);
}
}   // namespace f4m_1413eb650
