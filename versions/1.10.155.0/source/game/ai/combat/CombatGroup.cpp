#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatgroup.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

ClusterMember::ClusterMember(CombatMember *apMember, const CombatCluster *apCluster, const NiPoint3 &arLocation) : pMember(apMember), pCluster(apCluster), Location(arLocation) {}
