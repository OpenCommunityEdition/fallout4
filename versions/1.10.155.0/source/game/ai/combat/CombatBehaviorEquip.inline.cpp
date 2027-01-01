// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorEquip.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatInventoryItem;

#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template void CombatBehaviorContext<CombatBehaviorEquipContext>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorContext<CombatBehaviorEquipContext>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
