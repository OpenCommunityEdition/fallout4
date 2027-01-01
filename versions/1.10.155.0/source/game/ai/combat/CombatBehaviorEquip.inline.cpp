// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorEquip.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatInventoryItem;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"

template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template CombatBehaviorEquipContext * CombatBehaviorContext<CombatBehaviorEquipContext>::GetContext();
template CombatBehaviorEquipContext * CombatBehaviorContextChild<CombatBehaviorEquipContext, CombatBehaviorAction>::GetContext() const;
template void CombatBehaviorContext<CombatBehaviorEquipContext>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorContext<CombatBehaviorEquipContext>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
