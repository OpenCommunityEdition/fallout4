#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstsingleton.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "shared/misc/handletypes.h"

class Actor;
class BGSExplosion;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatBlackboard;
class CombatDebugText;
class CombatGroup;
class CombatManager;
class NiPoint3;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSJobs { class JobList; }

class CombatManager : public BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer> {
public:
    CombatManager();
    ~CombatManager();
    void InitializeData();
    void ClearData();
    void Update(bool abTimeStopped);
    void UpdateMainThread(bool abTimeStopped);
    void UpdateLowMovement();
    void QueueCombatJobs(BSJobs::JobList & arJobList) const;
    void AddCombatant(Actor * apActor);
    bool AddCombatant(Actor * apActor, Actor * apTarget);
    bool AddGroupMember(Actor * apActor, CombatGroup * apGroup);
    void RemoveCombatant(Actor * apActor);
    void StopCombatWithActor(Actor * apActor);
    bool AddMemberToGroup(Actor & arActor, CombatGroup * apGroup);
    unsigned int GetCombatantCount() const { return uiCombatantCount; }
    unsigned int CountCombatants(Actor * apTarget) const;

    // The members of the groups for which the functor is true.
    template <class Functor>
    void ForEachCombatGroupMember(Functor &arFunctor) const {
        for (unsigned int i = 0; i < CombatGroups.GetSize(); ++i) {
            CombatGroup *pgroup = CombatGroups.GetAt(i);
            if (pgroup && arFunctor(pgroup)) {
                for (unsigned int j = 0; j < pgroup->GetMemberCount(); ++j) {
                    CombatHandlePtr<Actor> spmember(pgroup->GetMember(j));
                    if (spmember)
                        arFunctor(spmember);
                }
            }
        }
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachCombatant(const Functor &arFunctor) const {
        for (unsigned int i = 0; i < CombatGroups.GetSize(); ++i) {
            CombatGroup *pgroup = CombatGroups.GetAt(i);
            if (pgroup) {
                for (unsigned int j = 0; j < pgroup->GetMemberCount(); ++j) {
                    CombatHandlePtr<Actor> spmember(pgroup->GetMember(j));
                    if (spmember && arFunctor(spmember) == BSContainer::Stop)
                        return BSContainer::Stop;
                }
            }
        }

        return BSContainer::Continue;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachCombatGroupTargetingActor(Functor &arFunctor, Actor *apTarget) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; i < CombatGroups.GetSize() && eresult == BSContainer::Continue; ++i) {
            CombatGroup *pgroup = CombatGroups.GetAt(i);
            if (pgroup && pgroup->IsTarget(apTarget))
                eresult = arFunctor(pgroup);
        }

        return eresult;
    }

    float GetTargetLostPercentage(Actor * apTarget) const;
    float GetStealthPoints(Actor * apTarget) const;
    void AddSpectatorForCombatGroup(Actor * apSpectator, Actor * apCombatant);
    bool GetWanttoHelpGroup(Actor * apActor, Actor * apActorToHelp);
    bool GetWantToHelpTarget(Actor * apActor, Actor * apAttacker);
    bool GetHostileToActorsTargets(Actor * apActor, Actor * apAttacker);
    void NotifyCombatGroupAddedTarget(CombatGroup * apGroup, Actor * apTarget);
    void NotifyCombatGroupRemovedTarget(CombatGroup * apGroup, Actor * apTarget);
    void NotifyCombatGroupAddedMember(CombatGroup *, Actor *);
    void NotifyCombatGroupRemovedMember(CombatGroup *, Actor *);
    bool CheckExplosionAttack(Actor * apAttacker, BGSExplosion * apExplosion, const NiPoint3 & arTargetedPoint, float afTime);
    void DisplayDebugText(CombatDebugText & arDebugText) const;
    void DisplayCombatGroupDebugText(CombatDebugText & arDebugText) const;
    void DisplayOpponentsDebugText(CombatDebugText & arDebugText, Actor & arActor) const;
    void DisplaySpectatorDebugText(CombatDebugText & arDebugText) const;
    void UpdateCombatMusic();
    bool ShouldPlayCombatMusic() const;
    bool QCombatMusicStarted() const { return fCombatMusicStartedTimeStamp != -FLT_MAX; }
    void AddLocalActor(Actor * apActor);
    void RemoveLocalActor(Actor * apActor);
    void TargetLocalActor(Actor * apActor, CombatGroup * apGroup);
    void UntargetLocalActor(Actor * apActor, CombatGroup * apGroup);
    unsigned int FindLocalActorsInRadius(NiPoint3 aLocation, float afRadius, float afTime, Actor * apAttackingActor, unsigned int * apOutNumSelf, unsigned int * apOutNumGroupMembers, unsigned int * apOutNumTargets, unsigned int * apOutNumNonTargets);
    CombatBlackboard & QCombatBlackboard() const { return *pCombatBlackboard; }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void FinishLoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void EndLoadGame();
    void Revert(BGSLoadGameBuffer *);
    unsigned int GetCombatGroupCount() { return CombatGroups.GetSize(); }
    CombatGroup * GetCombatGroupByIndex(unsigned int auiIndex) { return CombatGroups.QBase()[auiIndex]; }
    CombatGroup * GetCombatGroup(unsigned int auiGroupID);
    CombatGroup * CreateCombatGroup();
    CombatGroup * SplitPlayerCombatGroup(Actor * apMember);
protected:
    NiTPrimitiveArray<CombatGroup *> CombatGroups;  // 0x8
    BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, __int64, BSTDefaultScatterTable> * pLocalActorTargetingMap;  // 0x20
    CombatBlackboard * pCombatBlackboard;  // 0x28
    BSReadWriteLock CombatGroupLock;  // 0x30
    BSReadWriteLock LocalActorLock;  // 0x38
    AITimeStamp fCombatMusicStartedTimeStamp;  // 0x40
    AITimer CombatMusicStopTimer;  // 0x44
    AITimer CombatMusicUpdateTimer;  // 0x4c
    unsigned int uiCombatantCount;  // 0x54
    unsigned int uiNextGroupID;  // 0x58
};
