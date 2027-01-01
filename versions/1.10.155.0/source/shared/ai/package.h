#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "shared/ai/packagedefs.h"
#include "shared/ai/packageeventaction.h"
#include "shared/ai/packageschedule.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/sharedenums.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Shared/AI/Package.h"

class Actor;
class BGSIdleCollection;
class BGSInventoryItem;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class GameSettingCollection;
class GuardPackageData;
class NiPoint3;
class PackageLocation;
class PackageTarget;
class TESBoundObject;
class TESCombatStyle;
class TESCustomPackageData;
class TESEscortPackageData;
class TESFile;
class TESFollowPackageData;
class TESIdleForm;
class TESObjectCELL;
class TESObjectREFR;
class TESPackage;
class TESPackageData;
class TESPatrolPackageData;
class TESQuest;
class TESTopic;
class TESTopicInfo;
class TESUseWeaponPackageData;
class TESWorldSpace;
template <class T> class SettingT;

struct PACKAGE_DATA {
    unsigned int iPackFlags;  // 0x0
    char cPackType;  // 0x4
    char cInterruptOverrideType;  // 0x5
    unsigned char ucMaxSpeed;  // 0x6
    unsigned short iFOBehaviorFlags;  // 0x8
    unsigned short iPackageSpecificFlags;  // 0xa
};

class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor * apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture);
    virtual bool IsActorAtSecondLocation(Actor * apMobileObject, Actor * apPackageowner, bool bignoredistance, float afOtherRadius, bool bInfurniture);
    virtual bool IsActorAtRefTarget(Actor * apMobileObject, int aiExtraRadius);
    virtual bool IsTargetAtLocation(Actor * apActor, int aiExtraRadius);
    virtual bool IsPackageOwner(Actor *) { return true; }
    static TESPackage * CreatePackage(PTYPE aPackageType);
protected:
    TESPackage();
public:
    virtual ~TESPackage();
    unsigned int GetPackageFlags() { return PackData.iPackFlags; }
    void SetPackageFlags(unsigned int);
    void SetPCContinue(bool);
    void SetAlwaysRun(bool);
    void SetUseMaxSpeed(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 0x2000;
        else
            PackData.iPackFlags &= ~0x2000;
    }
    void SetAlwaysSneak(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 0x20000;
        else
            PackData.iPackFlags &= ~0x20000;
    }
    void SetAllowsSwim(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 0x40000;
        else
            PackData.iPackFlags &= ~0x40000;
    }
    void SetCombatAlert(bool abVal) {
        if (!abVal)
            PackData.iPackFlags |= 0x8000000;
        else
            PackData.iPackFlags &= ~0x8000000;
    }
    void SetDrawWeaponFlag(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 0x800000;
        else
            PackData.iPackFlags &= ~0x800000;
    }
    void SetForceUnequipWeapon(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 0x200000;
        else
            PackData.iPackFlags &= ~0x200000;
    }
    void SetWearSleepOutfit(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 0x20000000;
        else
            PackData.iPackFlags &= ~0x20000000;
    }
    void SetMaintainSpeedThroughGoal(bool);
    void SetTreatAsPlayerFollower(bool);
    void SetRequestBlockIdles(bool);
    bool GetMustReachLocation() const { return (PackData.iPackFlags & 2) ? true : false; }
    void SetMustReachLocation(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 2;
        else
            PackData.iPackFlags &= ~2;
    }
    bool GetMustComplete() const { return (PackData.iPackFlags & 4) ? true : false; }
    void SetMustComplete(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 4;
        else
            PackData.iPackFlags &= ~4;
    }
    bool GetNoIdlesFlag() const;
    void SetNoIdlesFlag(bool);
    bool GetDefensive() const { return (PackData.iPackFlags & 0x400000) ? true : false; }
    void SetDefensive(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 0x400000;
        else
            PackData.iPackFlags &= ~0x400000;
    }
    bool GetWaiting() const { return (PackData.iPackFlags & 0x10000) ? true : false; }
    void SetWaiting(bool abVal);
    bool GetAllowFalls() const { return (PackData.iPackFlags & 0x80000) ? true : false; }
    void SetAllowFalls(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 0x80000;
        else
            PackData.iPackFlags &= ~0x80000;
    }
    bool GetPretendInCombat() const;
    void SetPretendInCombat(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 0x2000000;
        else
            PackData.iPackFlags &= ~0x2000000;
    }
    bool GetContinueDuringCombat() const { return (PackData.iPackFlags & 0x4000000) ? true : false; }
    void SetContinueDuringCombat(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 0x4000000;
        else
            PackData.iPackFlags &= ~0x4000000;
    }
    bool GetGuardWarnBehavior() const { return (PackData.iPackFlags & 0x10000000) ? false : true; }
    void SetGuardWarnBehavior(bool abVal) {
        if (!abVal)
            PackData.iPackFlags |= 0x10000000;
        else
            PackData.iPackFlags &= ~0x10000000;
    }
    bool GetDialogueWait() const { return (PackData.iPackFlags & 0x20) ? true : false; }
    void SetDialogueWait(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 0x20;
        else
            PackData.iPackFlags &= ~0x20;
    }
    bool QIgnoreCombat() const { return (PackData.iPackFlags & 0x100000) ? true : false; }
    void SetIgnoreCombat(bool abVal) {
        if (abVal)
            PackData.iPackFlags |= 0x100000;
        else
            PackData.iPackFlags &= ~0x100000;
    }
    bool GetNonOverriddenDrawWeaponFlag() const { return (PackData.iPackFlags & 0x800000) ? true : false; }
    bool GetNonOverriddenForceUnequipWeapon() const { return (PackData.iPackFlags & 0x200000) ? true : false; }
    unsigned short GetFOFlags() const { return PackData.iFOBehaviorFlags; }
    void SetFOEnableHellosToPlayer(bool abVal) {
        if (abVal)
            PackData.iFOBehaviorFlags |= 1;
        else
            PackData.iFOBehaviorFlags &= ~1;
    }
    void SetFOEnableRandomConversations(bool abVal) {
        if (abVal)
            PackData.iFOBehaviorFlags |= 2;
        else
            PackData.iFOBehaviorFlags &= ~2;
    }
    void SetFOEnableObserveCombatBehavior(bool abVal) {
        if (abVal)
            PackData.iFOBehaviorFlags |= 4;
        else
            PackData.iFOBehaviorFlags &= ~4;
    }
    void SetFOEnableGreetCorpseBehavior(bool abVal) {
        if (abVal)
            PackData.iFOBehaviorFlags |= 8;
        else
            PackData.iFOBehaviorFlags &= ~8;
    }
    void SetFOEnableReactionToPlayerActions(bool abVal) {
        if (abVal)
            PackData.iFOBehaviorFlags |= 0x10;
        else
            PackData.iFOBehaviorFlags &= ~0x10;
    }
    void SetFOEnableFriendlyFireComments(bool abVal) {
        if (abVal)
            PackData.iFOBehaviorFlags |= 0x20;
        else
            PackData.iFOBehaviorFlags &= ~0x20;
    }
    void SetFOEnableAggroRadiusBehavior(bool abVal) {
        if (abVal)
            PackData.iFOBehaviorFlags |= 0x40;
        else
            PackData.iFOBehaviorFlags &= ~0x40;
    }
    void SetFOEnableIdleChatterBehavior(bool abVal) {
        if (abVal)
            PackData.iFOBehaviorFlags |= 0x80;
        else
            PackData.iFOBehaviorFlags &= ~0x80;
    }
    void SetFOEnableAvoidRadiationBehavior(bool abVal) {
        if (abVal)
            PackData.iFOBehaviorFlags |= 0x100;
        else
            PackData.iFOBehaviorFlags &= ~0x100;
    }
    void SetFOEnableWorldInteractions(bool abVal) {
        if (abVal)
            PackData.iFOBehaviorFlags |= 0x200;
        else
            PackData.iFOBehaviorFlags &= ~0x200;
    }
    void SetFOEnableIdleChatterOffforScene(bool abVal) {
        if (abVal)
            PackData.iFOBehaviorFlags |= 0x400;
        else
            PackData.iFOBehaviorFlags &= ~0x400;
    }
    void CopyAllFlags(TESPackage * apCopy);
    bool GetUnlockDoorsAtStart();
    void SetUnlockDoorsAtStart(bool abVal);
    bool GetUnlockDoorsAtEnd();
    void SetUnlockDoorsAtEnd(bool abVal);
    bool GetOncePerDay();
    void SetOncePerDay(bool abVal);
    bool GetIsCreated() const;
    void SetIsCreated(bool abVal);
    bool GetLoadIntoFurniture() const;
    void SetLoadIntoFurniture(bool abVal);
    bool GuardGetWarn();
    void GuardSetWarn(bool);
    bool GuardGetTargetIsLinkedRef() { return (PackData.iPackageSpecificFlags & 2) ? true : false; }
    void GuardSetTargetIsLinkedRef(bool);
    bool GuardGetContinueInCombatAtTarget();
    bool GuardGetContinueInCombatAtLocation() { return (PackData.iPackageSpecificFlags & 4) ? false : true; }
    void GuardSetContinueInCombatAtTarget(bool);
    bool FleeNonCombatGetFleeFrom();
    void FleeNonCombatSetFleeFrom(bool);
    bool SandboxGetLocationIsLinkedRef() const { return (PackData.iPackageSpecificFlags & 0x40) ? true : false; }
    bool SandboxGetAllowEating() const;
    bool SandboxGetAllowSleeping() const;
    bool SandboxGetAllowConversation() const;
    bool SandboxGetAllowIdleMarkers() const;
    bool SandboxGetAllowFurniture() const;
    bool SandboxGetAllowWandering() const;
    void SandboxSetLocationIsLinkedRef(bool abVal) {
        if (abVal)
            PackData.iPackageSpecificFlags |= 0x40;
        else
            PackData.iPackageSpecificFlags &= ~0x40;
    }
    void SandboxSetAllowEating(bool abVal) {
        if (abVal)
            PackData.iPackageSpecificFlags &= ~1;
        else
            PackData.iPackageSpecificFlags |= 1;
    }
    void SandboxSetAllowSleeping(bool abVal) {
        if (abVal)
            PackData.iPackageSpecificFlags &= ~2;
        else
            PackData.iPackageSpecificFlags |= 2;
    }
    void SandboxSetAllowConversation(bool abVal) {
        if (abVal)
            PackData.iPackageSpecificFlags &= ~4;
        else
            PackData.iPackageSpecificFlags |= 4;
    }
    void SandboxSetAllowIdleMarkers(bool abVal) {
        if (abVal)
            PackData.iPackageSpecificFlags &= ~8;
        else
            PackData.iPackageSpecificFlags |= 8;
    }
    void SandboxSetAllowFurniture(bool abVal) {
        if (abVal)
            PackData.iPackageSpecificFlags &= ~0x10;
        else
            PackData.iPackageSpecificFlags |= 0x10;
    }
    void SandboxSetAllowWandering(bool abVal) {
        if (abVal)
            PackData.iPackageSpecificFlags &= ~0x20;
        else
            PackData.iPackageSpecificFlags |= 0x20;
    }
    bool UseItemGetReplaceAfterUse();
    void UseItemSetReplaceAfterUse(bool);
    bool UseItemGetSitDown() { return (PackData.iPackageSpecificFlags & 2) ? true : false; }
    void UseItemSetSitDown(bool);
    bool AmbushGetHideWhileAmbushing() { return (PackData.iPackageSpecificFlags & 1) ? true : false; }
    void AmbushSetHideWhileAmbushing(bool);
    bool AmbushGetLocationAtLinkedRef() { return (PackData.iPackageSpecificFlags & 2) ? true : false; }
    void AmbushSetLocationAtLinkedRef(bool);
    bool SearchGetAllowBuying() { return (PackData.iPackageSpecificFlags & 0x100) ? true : false; }
    void SearchSetAllowBuying(bool);
    bool SearchGetAllowKilling() { return (PackData.iPackageSpecificFlags & 0x200) ? true : false; }
    void SearchSetAllowKilling(bool);
    bool SearchGetAllowStealing() { return (PackData.iPackageSpecificFlags & 0x400) ? true : false; }
    void SearchSetAllowStealing(bool);
    bool LandGetAllowSearch() { return (PackData.iPackageSpecificFlags & 0x800) ? true : false; }
    void LandSetAllowSearch(bool abVal) {
        if (abVal)
            PackData.iPackageSpecificFlags |= 0x800;
        else
            PackData.iPackageSpecificFlags &= ~0x800;
    }
    bool LandGetAllowSearchNearDest() { return (PackData.iPackageSpecificFlags & 0x8000) ? true : false; }
    void LandSetAllowSearchNearDest(bool aVal) {
        if (aVal)
            PackData.iPackageSpecificFlags |= 0x8000;
        else
            PackData.iPackageSpecificFlags &= ~0x8000;
    }
    bool FlyGetUseHeightOffset() { return (PackData.iPackageSpecificFlags & 0x1000) ? true : false; }
    void FlySetUseHeightOffset(bool abVal) {
        if (abVal)
            PackData.iPackageSpecificFlags |= 0x1000;
        else
            PackData.iPackageSpecificFlags &= ~0x1000;
    }
    bool QFlyProceduralCrashLand() { return (PackData.iPackageSpecificFlags & 0x2000) ? true : false; }
    void SetFlyProceduralCrashLand(bool abVal) {
        if (abVal)
            PackData.iPackageSpecificFlags |= 0x2000;
        else
            PackData.iPackageSpecificFlags &= ~0x2000;
    }
    bool QFlyProceduralFastTravelLand();
    void SetFlyProceduralFastTravelLand(bool abVal) {
        if (abVal)
            PackData.iPackageSpecificFlags |= 0x4000;
        else
            PackData.iPackageSpecificFlags &= ~0x4000;
    }
    bool IsScriptPackage();
    void SetScriptPackage(bool abVal);
    bool IsNeverToRun();
    void SetNeverRun(TESObjectREFR * pref, bool abVal);
    PTYPE GetPackType() const { return static_cast<PTYPE>(PackData.cPackType); }
    PackageLocation *GetPackageLocation() const { return pPackLoc; }
    PackageLocation * GetPackageSecondLocation();
    PackageLocation * GetPackageSearchLocation();
    PackageTarget *GetPackageTarget() { return pPackTarg; }
    PackageSchedule *GetPackageSchedule() { return &packSched; }
    TESCondition *GetPackageConditions() { return &packConditions; }
    const TESCondition &QPackageConditionsConst() const { return packConditions; }
    BGSIdleCollection *GetPackageIdles() { return pIdleCollection; }
    const TESTopic * GetDialogueTopic() const;
    bool GetDialogueNoHeadtrack();
    float GetDialogueFOV();
    bool GetDialogueDoNotControlTarget() const;
    bool GetDialogueSpeakerWalkTalk();
    float GetDialogueSpeakerDistanceTalk();
    bool GetAcquireRadius(Actor * apActor, float & afResult);
    bool GetDialogueSayToFlag();
    void SetPackType(PTYPE aeType);
    void SetPackageLocation(const PackageLocation * apPackLoc);
    void SetPackageSecondLocation(PackageLocation * apPackLoc);
    void SetPackageTarget(PackageTarget * apPackTarg);
    void SetPackageSchedule(PackageSchedule * apPackSched);
    void SetPackageConditions(TESCondition * apPackCond);
    void SetPackageIdles(BGSIdleCollection * apIdles);
    void SetDialogueTopic(TESTopic * apTopic);
    void SetDialogueNoHeadTrack(bool abHead);
    void SetDialogueFOV(float afFov);
    void SetDialogueDoNotControlTarget(bool abControl);
    void SetDialogueSpeakerWalkTalk(bool);
    void SetDialogueSpeakerDistanceTalk(float);
    void SetDialogueSayToFlag(bool abSayto);
    TESIdleForm *GetOnBeginIdle() { return OnBegin.QIdle(); }
    TESIdleForm *GetOnEndIdle() { return OnEnd.QIdle(); }
    TESIdleForm *GetOnChangeIdle() { return OnChange.QIdle(); }
    TESTopicInfo * GetOnBeginTopicInfo(TESObjectREFR * apSpeaker) const;
    TESTopicInfo * GetOnEndTopicInfo(TESObjectREFR * apSpeaker) const;
    TESTopicInfo * GetOnChangeTopicInfo(TESObjectREFR * apSpeaker) const;
    TESCombatStyle *GetCombatStyle() { return pCombatStyle; }
    void SetCombatStyle(TESCombatStyle *apStyle) { pCombatStyle = apStyle; }
    TESQuest *QOwnerQuest() const { return pOwnerQuest; }
    void SetOwnerQuest(TESQuest * apQuest);
    PACK_INTERRUPT_OVERRIDES QInterruptOverrideType() const;
    void SetInterruptOverrideType(PACK_INTERRUPT_OVERRIDES aeOverride);
    PACK_MAX_SPEED QMaxSpeed() const;
    void SetMaxSpeed(PACK_MAX_SPEED aeSpeed);
    static const char * GetCrimeTypeName(PackageNS::CRIME_TYPE);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    bool IsReadyToRun(Actor * apActor) const;
    const char * GetPackageTypeName() const;
    TESUseWeaponPackageData * GetOrCreateUseWeaponPackageData();
    TESPatrolPackageData * GetOrCreatePatrolPackageData();
    TESEscortPackageData * GetOrCreateEscortPackageData();
    TESCustomPackageData * GetCustomPackageData() const;
    TESObjectREFR * ComputeInitialTarget(Actor * apMob);
    TESWorldSpace * GetLocationWorld(Actor * apActor);
    TESObjectCELL * GetLocationCell(Actor * apActor);
    const NiPoint3 GetLocationCoord(Actor * apActor);
    unsigned int GetLocationBoundingRadius(Actor * apActor);
    unsigned int GetLocationRadius(Actor * apActor);
    TESObjectREFR * GetLocationReference(Actor * apActor);
    PackageLocation * GetSecondLocation(Actor *);
    TESWorldSpace * GetSecondLocationWorld(Actor * apActor);
    TESObjectCELL * GetSecondLocationCell(Actor * apActor);
    const NiPoint3 GetSecondLocationCoord(Actor * apActor);
    TESObjectREFR * GetSecondLocationReference(Actor * apActor);
    TESObjectCELL * GetSearchLocationCell(Actor * apActor);
    const NiPoint3 GetSearchLocationCoord(Actor * apActor);
    unsigned int GetSearchLocationRadius(Actor * apActor);
    const TESUseWeaponPackageData * GetUseWeaponPackageData() const;
    const TESPatrolPackageData * GetPatrolPackageData() const;
    const TESFollowPackageData * GetFollowPackageData() const;
    const GuardPackageData * GetGuardPackageData() const;
    const TESEscortPackageData * GetEscortPackageData() const;
    bool IsTargetAtSecondLocation(Actor * apActor, float afRadius);
    int GetInitialTargetCount();
    bool IsInterruptPackage();
    PACKAGE_PROCEDURE_TYPE GetProcedureType() const { return ePROCEDURE_TYPE; }
    void SetProcedureType(PACKAGE_PROCEDURE_TYPE aetype) { ePROCEDURE_TYPE = aetype; }
    void CalculateProcedureType(TESObjectREFR * apLinkedRef);
    TESObjectREFR * GetEscortTargetForPackage(Actor * apActor, bool abSkipExistingFollowers);
    int GetEscortFollowDistance();
    static bool EvaluateEscortReference(TESObjectREFR * apRef, __int64 aiEnumData);
    int ComparePackageSchedule(PackageSchedule * apSchedule);
    static int ComparePackageSchedules(TESPackage * apPack1, TESPackage * apPack2);
    bool GetShouldReserveTarget() const;
    bool IsTargetAnActor(Actor * apActor);
    bool IsitDayofTheWeek(bool bTestPreviousDay);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    unsigned int IncRefCount() {
        unsigned int uirefCount = BSAtomicIncrement(uiRefCount);
        BSASSERT(479, uirefCount != 0, "Package refcount incremented to 0.");
        return uirefCount;
    }
    unsigned int DecRefCount() {
        unsigned int uirefCount = BSAtomicDecrement(uiRefCount);
        BSASSERT(485, (int)uirefCount >= 0, "Package refcount decremented from 0");
        return uirefCount;
    }
    virtual unsigned int GetRefCount() const { return uiRefCount; }
    PACKAGE_PROCEDURE_TYPE GetPackProcedure() { return ePROCEDURE_TYPE; }
    bool QualifyAsCurrentPackage(Actor * apActor);
    void InitializeChosenPackage(Actor * apActor);
    static bool FormMatchesPackageObjectType(TESForm * apForm, PACKAGE_OBJECT_TYPE aeType);
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm * apForm);
    virtual const char * GetObjectTypeName() const;
    float GetPackageRadiusActorToLocation(Actor * apMobileObject, bool abSecondLoc);
    float GetPackageRadiusActorToRefTarget(Actor *, bool);
    float GetPackageRadiusTargetToLocation(Actor * apMobileObject, bool abSecondLoc);
    bool GetDrawWeaponFlag() { return (PackData.iPackFlags & 0x800000) ? true : false; }
    void RebuildProcedureTypeIfNecessary(TESObjectREFR * apLinkedRef);
protected:
    bool GetPCContinue() const;
    bool GetUsePrefSpeed() const { return (PackData.iPackFlags & 0x2000) ? true : false; }
    bool GetAlwaysSneak() const { return (PackData.iPackFlags & 0x20000) ? true : false; }
    bool GetAllowsSwim() const { return (PackData.iPackFlags & 0x40000) ? true : false; }
    bool GetCombatAlert() const { return (PackData.iPackFlags & 0x8000000) ? false : true; }
    bool GetForceUnequipWeapon() const { return (PackData.iPackFlags & 0x200000) ? true : false; }
    bool GetWearSleepOutfit() const { return (PackData.iPackFlags & 0x20000000) ? true : false; }
    bool GetMaintainSpeedThroughGoal() const;
    bool GetTreatAsPlayerFollower() const;
    bool GetRequestBlockIdles() const;
    bool GetFOEnableHellosToPlayer() const { return (PackData.iFOBehaviorFlags & 1) ? true : false; }
    bool GetFOEnableRandomConversations() const { return (PackData.iFOBehaviorFlags & 2) ? true : false; }
    bool GetFOEnableObserveCombatBehavior() const { return (PackData.iFOBehaviorFlags & 4) ? true : false; }
    bool GetFOEnableGreetCorpseBehavior() const { return (PackData.iFOBehaviorFlags & 8) ? true : false; }
    bool GetFOEnableReactionToPlayerActions() const { return (PackData.iFOBehaviorFlags & 0x10) ? true : false; }
    bool GetFOEnableFriendlyFireComments() const { return (PackData.iFOBehaviorFlags & 0x20) ? true : false; }
    bool GetFOEnableAggroRadiusBehavior() const { return (PackData.iFOBehaviorFlags & 0x40) ? true : false; }
    bool GetFOEnableIdleChatterBehavior() const { return (PackData.iFOBehaviorFlags & 0x80) ? true : false; }
    bool GetFOEnableAvoidRadiationBehavior() const { return (PackData.iFOBehaviorFlags & 0x100) ? true : false; }
    bool GetFOEnableWorldInteractions() const { return (PackData.iFOBehaviorFlags & 0x200) ? true : false; }
    bool GetFOEnableIdleChatterOffforScene() const { return (PackData.iFOBehaviorFlags & 0x400) ? true : false; }
    unsigned int GetSecondLocationRadius();
public:
    static const unsigned int uiTypeID = PACK_ID;
protected:
    static SettingT<GameSettingCollection> * pCrimeTypeNames[0];
    PACKAGE_DATA PackData;  // 0x20
    TESPackageData * pPackData;  // 0x30
    PackageLocation * pPackLoc;  // 0x38
    PackageTarget * pPackTarg;  // 0x40
    BGSIdleCollection * pIdleCollection;  // 0x48
    PackageSchedule packSched;  // 0x50
    TESCondition packConditions;  // 0x60
    TESCombatStyle * pCombatStyle;  // 0x68
    TESQuest * pOwnerQuest;  // 0x70
    PackageEventAction OnBegin;  // 0x78
    PackageEventAction OnEnd;  // 0x90
    PackageEventAction OnChange;  // 0xa8
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE;  // 0xc0
    unsigned int uiRefCount;  // 0xc4
};

class GetObjectbyPackObjTypeFunctor {
public:
    GetObjectbyPackObjTypeFunctor(PACKAGE_OBJECT_TYPE aePackObjType) : ePackObjType(aePackObjType), pFoundObj(0), uiCount(0) {}
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    TESBoundObject *QFoundObj() const { return pFoundObj; }
    unsigned int QCount() const;
private:
    PACKAGE_OBJECT_TYPE ePackObjType;  // 0x0
    TESBoundObject * pFoundObj;  // 0x8
    unsigned int uiCount;  // 0x10
};
