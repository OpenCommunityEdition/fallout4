#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatbehaviortreemanager.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatcovermap.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmanager.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/vats.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

SettingT<INISettingCollection> bDebugCombat("bDebugCombat:Combat", false);
SettingT<INISettingCollection> bDebugCombatThreading("bDebugCombatThreading:Combat", false);

CombatManager::CombatManager() : uiCombatantCount(0), uiNextGroupID(1) {
    CombatUtilities::Init();
    CombatMathUtilities::Init();
    BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().Init();
    InitializeData();
}

void CombatManager::Update(bool abTimeStopped) {
    AutoMemContext tempMemContext(MC_AI_COMBAT, false, __FILE__, __LINE__);
    if (!abTimeStopped) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(CombatGroupLock);
        for (unsigned int i = 0; i < CombatGroups.GetSize(); ++i) {
            CombatGroup *pgroup = CombatGroups.QBase()[i];
            if (pgroup && !pgroup->IsEmpty())
                pgroup->Update();
        }
        pPlayer->UpdatePlayerCombat(VATS::QInstance().GetPlayerUpdateMult() * appTimer.QDeltaSeconds());
        CombatThreatMap::QInstance().UpdateThreats();
    }
}

CombatGroup *CombatManager::GetCombatGroup(unsigned int auiGroupID) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(CombatGroupLock);
    for (unsigned int i = 0; i < CombatGroups.GetSize(); ++i) {
        CombatGroup *pgroup = CombatGroups.QBase()[i];
        if (pgroup && pgroup->GetCombatGroupID() == auiGroupID)
            return pgroup;
    }
    return 0;
}

bool CombatManager::AddGroupMember(Actor *apActor, CombatGroup *apGroup) {
    AutoMemContext tempMemContext(MC_AI_COMBAT, false, __FILE__, __LINE__);
    bool bresult = false;
    if (apActor->QCombatController()) {
        CombatGroup *pcurrentGroup = apActor->QCombatController()->GetCombatGroup();
        if (pcurrentGroup == apGroup) {
            bresult = true;
        } else if (CombatGroup::MergeGroups(apGroup, pcurrentGroup))
            bresult = true;
    } else if (apGroup->AddMember(apActor)) {
        apActor->SetCombatController(new CombatController(apActor, apGroup));
        bresult = true;
    }
    return bresult;
}

void CombatManager::AddCombatant(Actor *apActor) {}

void CombatManager::RemoveCombatant(Actor *apActor) {
}

void CombatManager::StopCombatWithActor(Actor *apActor) {
    for (unsigned int i = 0; i < CombatGroups.GetSize(); ++i) {
        CombatGroup *pcombatGroup = CombatGroups.QBase()[i];
        if (pcombatGroup)
            pcombatGroup->RemoveTarget(apActor);
    }
}

bool CombatManager::AddMemberToGroup(Actor &arActor, CombatGroup *apGroup) {
    bool bresult = false;
    if (apGroup) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(CombatGroupLock);
        for (unsigned int i = 0; i < CombatGroups.GetSize() && !bresult; ++i)
            bresult = CombatGroups.QBase()[i] == apGroup;
        if (bresult && !apGroup->IsMember(&arActor))
            bresult = apGroup->AddMember(&arActor);
    }
    return bresult;
}

void CombatManager::NotifyCombatGroupAddedTarget(CombatGroup *apGroup, Actor *apTarget) {
    TargetLocalActor(apTarget, apGroup);
}

void CombatManager::NotifyCombatGroupRemovedTarget(CombatGroup *apGroup, Actor *apTarget) {
    UntargetLocalActor(apTarget, apGroup);
}

void CombatManager::NotifyCombatGroupAddedMember(CombatGroup *, Actor *apMember) {
    AddLocalActor(apMember);
    ++uiCombatantCount;
}

void CombatManager::NotifyCombatGroupRemovedMember(CombatGroup *, Actor *) {
    --uiCombatantCount;
}

unsigned int CombatManager::CountCombatants(Actor *apTarget) const {
    unsigned int icount = 0;
    if (apTarget) {
        for (unsigned int i = 0; i < CombatGroups.GetSize(); ++i) {
            CombatGroup *pgroup = CombatGroups.GetAt(i);
            if (pgroup && pgroup->IsTarget(apTarget))
                icount += pgroup->GetMemberCount();
        }
    }
    return icount;
}

void CombatManager::EndLoadGame() {
    CombatCoverMap::QInstance().ValidateCoverEdges();
}
