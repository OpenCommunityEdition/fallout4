#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatgroup.local.h"
#include "game/ai/combat/combatobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> > CombatGroupMemberKilledSetKey("CombatGroupMemberKilledSet");

namespace {

AutoRegisterCombatObject<CombatCluster> registerCombatCluster;

}  // namespace

ClusterMember::ClusterMember(CombatMember *apMember, const CombatCluster *apCluster, const NiPoint3 &arLocation) : pMember(apMember),
                             pCluster(apCluster), Location(arLocation) {}

CombatStrengthActorData::CombatStrengthActorData(CombatActor *apCombatActor, Actor *apActor) : pCombatActor(apCombatActor),
                                                 pActor(apActor) {
    fHealth = apActor->GetHealth();
}
