#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class Actor;
class CombatActor;
class CombatCluster;
class CombatMember;
struct CombatStrengthActorData;
template <class T> class BSScrapArray;

struct ClusterMember {
    ClusterMember(CombatMember * apMember, const CombatCluster * apCluster, const NiPoint3 & arLocation);
    CombatMember * pMember;  // 0x0
    const CombatCluster * pCluster;  // 0x8
    NiPoint3 Location;  // 0x10
};

struct CombatStrengthActorData {
    CombatStrengthActorData(CombatActor * apCombatActor, Actor * apActor);
    CombatStrengthActorData();
    bool UpdateCombatStrength(const BSScrapArray<CombatStrengthActorData> & arTargetArray, float afTotalHealth, bool abQueueUpdate) const;
    CombatActor * pCombatActor;  // 0x0
    Actor * pActor;  // 0x8
    float fHealth;  // 0x10
};
