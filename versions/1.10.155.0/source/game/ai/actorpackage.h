#pragma once
#include "bscore/bsspinlock.h"
#include "bsmain/bspointerhandle.h"

class Actor;
class ActorPackageData;
class BGSLoadFormBuffer;
class BGSPackageFlagOverrides;
class BGSProcedureCleanUpContext;
class BGSSaveFormBuffer;
class IProcedureTreeExecState;
class TESObjectREFR;
class TESPackage;
template <int T, int U> class BSUntypedPointerHandle;

class ActorPackage {
public:
    enum ACTOR_PACKAGE_FLAG {
        SAVELOAD_SHARED_PACKAGE,
    };
    ActorPackage();
    ~ActorPackage();
    void Clear(Actor & arActor);
    void NullOut();
    void InitFromPackage(TESPackage * apPackage, TESObjectREFR * apTarget, Actor & arActor);
    const TESPackage * GetTESPackage() const;
    TESPackage * GetTESPackage();
    ActorPackageData * GetInstanceData();
    const ActorPackageData * GetInstanceData() const;
    float GetPackageStartTime() const;
    int GetCurrentProcedureIndex() const;
    void SetCurrentProcedureIndex(int aiNewIndex);
    void AddToCurrentProcedureIndex(int aiOffset);
    void ReplaceInstanceData(ActorPackageData * apData);
    void StealInstanceData();
    IProcedureTreeExecState * GetProcedureExecState() const;
    void SetProcedureExecState(IProcedureTreeExecState & apProcedureExecState);
    void ClearProcedureExecState();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void Revert(BGSLoadFormBuffer *);
    void SetTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTarget() const;
    unsigned char QPreferredSpeed() const;
    bool GetPCContinue() const;
    bool GetUsePrefSpeed() const;
    bool GetAlwaysSneak() const;
    bool GetAllowsSwim() const;
    bool GetServicesEnabled() const;
    bool GetCombatAlert() const;
    bool GetDrawWeaponFlag() const;
    bool GetForceUnequipWeapon() const;
    bool GetWearSleepOutfit() const;
    bool QIgnoreCombat() const;
    bool QMaintainSpeedThroughGoal() const;
    bool QTreatAsPlayerFollower() const;
    bool GetRequestBlockIdles() const;
    bool GetLoadIntoFurniture() const;
    bool GetFOEnableHellosToPlayer() const;
    bool GetFOEnableRandomConversations() const;
    bool GetFOEnableObserveCombatBehavior() const;
    bool GetFOEnableGreetCorpseBehavior() const;
    bool GetFOEnableReactionToPlayerActions() const;
    bool GetFOEnableFriendlyFireComments() const;
    bool GetFOEnableAggroRadiusBehavior() const;
    bool GetFOEnableIdleChatterBehavior() const;
    bool GetFOEnableAvoidRadiationBehavior() const;
    bool GetFOEnableWorldInteractions() const;
    bool GetFOEnableIdleChatterOffforScene() const;
    void SetPCContinue(bool);
    void SetUseMaxSpeed(bool abVal);
    void SetAlwaysSneak(bool);
    void SetAllowsSwim(bool);
    void SetServicesEnabled(bool);
    void SetCombatAlert(bool);
    void SetDrawWeaponFlag(bool);
    void SetForceUnequipWeapon(bool);
    void SetWearSleepOutfit(bool);
    void SetIgnoreCombat(bool abVal);
    void SetMaintainSpeedThroughGoal(bool);
    void SetTreatAsPlayerFollower(bool);
    void SetRequestBlockIdles(bool);
    void SetLoadIntoFurniture(bool);
    void SetFOEnableHellosToPlayer(bool abVal);
    void SetFOEnableRandomConversations(bool abVal);
    void SetFOEnableObserveCombatBehavior(bool abVal);
    void SetFOEnableGreetCorpseBehavior(bool abVal);
    void SetFOEnableReactionToPlayerActions(bool abVal);
    void SetFOEnableFriendlyFireComments(bool abVal);
    void SetFOEnableAggroRadiusBehavior(bool abVal);
    void SetFOEnableIdleChatterBehavior(bool);
    void SetFOEnableAvoidRadiationBehavior(bool abVal);
    void SetFOEnableWorldInteractions(bool abVal);
    void SetFOEnableIdleChatterOffforScene(bool);
    void ResetFlagsFromBasePackage();
    void ApplyFlagOverrides(const BGSPackageFlagOverrides * apOverrides);
    BSSpinLock & QLock();
private:
    void SetPackage(IProcedureTreeExecState * apOldExecState, BGSProcedureCleanUpContext & arContext, TESPackage & arNewPackage);
    void ClearPackage(IProcedureTreeExecState * apOldExecState, BGSProcedureCleanUpContext & arOldContext);
    void OverwritePackage(TESPackage *);
    void SetPackageData(ActorPackageData * apNewData);
    void SetFlag(ActorPackage::ACTOR_PACKAGE_FLAG aeFlag, bool abValue);
    bool GetFlag(ActorPackage::ACTOR_PACKAGE_FLAG aeFlag);
    BSSpinLock PackageLock;  // 0x0
    TESPackage * pPackage;  // 0x8
    ActorPackageData * pData;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x18
    int iCurrentProcedureIndex;  // 0x1c
    float fPackageStartTime;  // 0x20
    unsigned int iModifiedPackageFlag;  // 0x24
    unsigned short iModifiedInterruptFlag;  // 0x28
    unsigned char ucActorPackageFlags;  // 0x2a
    unsigned char ucPreferredSpeed;  // 0x2b
};
