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
    const TESPackage * GetTESPackage() const { return pPackage; }
    TESPackage * GetTESPackage() { return pPackage; }
    ActorPackageData * GetInstanceData() { return pData; }
    const ActorPackageData * GetInstanceData() const;
    float GetPackageStartTime() const { return fPackageStartTime; }
    int GetCurrentProcedureIndex() const { return iCurrentProcedureIndex; }
    void SetCurrentProcedureIndex(int aiNewIndex) { iCurrentProcedureIndex = aiNewIndex; }
    void AddToCurrentProcedureIndex(int aiOffset) { iCurrentProcedureIndex += aiOffset; }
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
    void SetTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget) { hTarget = ahTarget; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTarget() const { return hTarget; }
    unsigned char QPreferredSpeed() const { return ucPreferredSpeed; }
    bool GetPCContinue() const { return (iModifiedPackageFlag >> 9) & 1; }
    bool GetUsePrefSpeed() const { return (iModifiedPackageFlag >> 13) & 1; }
    bool GetAlwaysSneak() const { return (iModifiedPackageFlag >> 17) & 1; }
    bool GetAllowsSwim() const { return (iModifiedPackageFlag >> 18) & 1; }
    bool GetServicesEnabled() const { return (iModifiedPackageFlag & 0x1) != 0; }
    bool GetCombatAlert() const { return !(iModifiedPackageFlag & 0x8000000) != 0; }
    bool GetDrawWeaponFlag() const { return (iModifiedPackageFlag >> 23) & 1; }
    bool GetForceUnequipWeapon() const { return (iModifiedPackageFlag >> 21) & 1; }
    bool GetWearSleepOutfit() const;
    bool QIgnoreCombat() const { return (iModifiedPackageFlag >> 20) & 1; }
    bool QMaintainSpeedThroughGoal() const { return (iModifiedPackageFlag >> 3) & 1; }
    bool QTreatAsPlayerFollower() const { return (iModifiedPackageFlag >> 4) & 1; }
    bool GetRequestBlockIdles() const { return (iModifiedPackageFlag >> 8) & 1; }
    bool GetLoadIntoFurniture() const { return !(iModifiedPackageFlag & 0x1000) != 0; }
    bool GetFOEnableHellosToPlayer() const { return (iModifiedInterruptFlag & 0x1) != 0; }
    bool GetFOEnableRandomConversations() const { return (iModifiedInterruptFlag & 0x2) != 0; }
    bool GetFOEnableObserveCombatBehavior() const { return (iModifiedInterruptFlag & 0x4) != 0; }
    bool GetFOEnableGreetCorpseBehavior() const { return (iModifiedInterruptFlag & 0x8) != 0; }
    bool GetFOEnableReactionToPlayerActions() const { return (iModifiedInterruptFlag & 0x10) != 0; }
    bool GetFOEnableFriendlyFireComments() const { return (iModifiedInterruptFlag & 0x20) != 0; }
    bool GetFOEnableAggroRadiusBehavior() const { return (iModifiedInterruptFlag & 0x40) != 0; }
    bool GetFOEnableIdleChatterBehavior() const { return (iModifiedInterruptFlag & 0x80) != 0; }
    bool GetFOEnableAvoidRadiationBehavior() const { return (iModifiedInterruptFlag & 0x100) != 0; }
    bool GetFOEnableWorldInteractions() const { return (iModifiedInterruptFlag >> 9) & 1; }
    bool GetFOEnableIdleChatterOffforScene() const { return (iModifiedInterruptFlag >> 10) & 1; }
    void SetPCContinue(bool);
    void SetUseMaxSpeed(bool abVal) {
        if (abVal)
            iModifiedPackageFlag |= 0x2000;
        else
            iModifiedPackageFlag &= ~0x2000;
    }
    void SetAlwaysSneak(bool);
    void SetAllowsSwim(bool);
    void SetServicesEnabled(bool);
    void SetCombatAlert(bool);
    void SetDrawWeaponFlag(bool);
    void SetForceUnequipWeapon(bool);
    void SetWearSleepOutfit(bool);
    void SetIgnoreCombat(bool abVal) {
        if (abVal)
            iModifiedPackageFlag |= 0x100000;
        else
            iModifiedPackageFlag &= ~0x100000;
    }
    void SetMaintainSpeedThroughGoal(bool);
    void SetTreatAsPlayerFollower(bool);
    void SetRequestBlockIdles(bool);
    void SetLoadIntoFurniture(bool);
    void SetFOEnableHellosToPlayer(bool abVal) {
        if (abVal)
            iModifiedInterruptFlag |= 1;
        else
            iModifiedInterruptFlag &= ~0x1;
    }
    void SetFOEnableRandomConversations(bool abVal) {
        if (abVal)
            iModifiedInterruptFlag |= 2;
        else
            iModifiedInterruptFlag &= ~0x2;
    }
    void SetFOEnableObserveCombatBehavior(bool abVal) {
        if (abVal)
            iModifiedInterruptFlag |= 4;
        else
            iModifiedInterruptFlag &= ~0x4;
    }
    void SetFOEnableGreetCorpseBehavior(bool abVal) {
        if (abVal)
            iModifiedInterruptFlag |= 8;
        else
            iModifiedInterruptFlag &= ~0x8;
    }
    void SetFOEnableReactionToPlayerActions(bool abVal) {
        if (abVal)
            iModifiedInterruptFlag |= 0x10;
        else
            iModifiedInterruptFlag &= ~0x10;
    }
    void SetFOEnableFriendlyFireComments(bool abVal) {
        if (abVal)
            iModifiedInterruptFlag |= 0x20;
        else
            iModifiedInterruptFlag &= ~0x20;
    }
    void SetFOEnableAggroRadiusBehavior(bool abVal) {
        if (abVal)
            iModifiedInterruptFlag |= 0x40;
        else
            iModifiedInterruptFlag &= ~0x40;
    }
    void SetFOEnableIdleChatterBehavior(bool);
    void SetFOEnableAvoidRadiationBehavior(bool abVal) {
        if (abVal)
            iModifiedInterruptFlag |= 0x100;
        else
            iModifiedInterruptFlag &= ~0x100;
    }
    void SetFOEnableWorldInteractions(bool abVal) {
        if (abVal)
            iModifiedInterruptFlag |= 0x200;
        else
            iModifiedInterruptFlag &= ~0x200;
    }
    void SetFOEnableIdleChatterOffforScene(bool);
    void ResetFlagsFromBasePackage();
    void ApplyFlagOverrides(const BGSPackageFlagOverrides * apOverrides);
    BSSpinLock & QLock() { return PackageLock; }
private:
    void SetPackage(IProcedureTreeExecState * apOldExecState, BGSProcedureCleanUpContext & arContext, TESPackage & arNewPackage);
    void ClearPackage(IProcedureTreeExecState * apOldExecState, BGSProcedureCleanUpContext & arOldContext);
    void OverwritePackage(TESPackage *);
    void SetPackageData(ActorPackageData * apNewData);
    void SetFlag(ActorPackage::ACTOR_PACKAGE_FLAG aeFlag, bool abValue) {
        if (abValue)
            ucActorPackageFlags |= 1 << aeFlag;
        else
            ucActorPackageFlags &= ~(1 << aeFlag);
    }
    bool GetFlag(ActorPackage::ACTOR_PACKAGE_FLAG aeFlag) { return ((1 << aeFlag) & ucActorPackageFlags) != 0; }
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
