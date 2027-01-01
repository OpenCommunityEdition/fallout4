#pragma once
#include "bscore/bscoretypes.h"
#include "shared/ai/packagedefs.h"
#include "shared/ai/packageeventaction.h"
#include "shared/ai/packageschedule.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"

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
    virtual bool IsPackageOwner(Actor *);
    static TESPackage * CreatePackage(PTYPE aPackageType);
protected:
    TESPackage();
public:
    virtual ~TESPackage();
    unsigned int GetPackageFlags();
    void SetPackageFlags(unsigned int);
    void SetPCContinue(bool);
    void SetAlwaysRun(bool);
    void SetUseMaxSpeed(bool abVal);
    void SetAlwaysSneak(bool abVal);
    void SetAllowsSwim(bool abVal);
    void SetCombatAlert(bool abVal);
    void SetDrawWeaponFlag(bool abVal);
    void SetForceUnequipWeapon(bool abVal);
    void SetWearSleepOutfit(bool abVal);
    void SetMaintainSpeedThroughGoal(bool);
    void SetTreatAsPlayerFollower(bool);
    void SetRequestBlockIdles(bool);
    bool GetMustReachLocation() const;
    void SetMustReachLocation(bool abVal);
    bool GetMustComplete() const;
    void SetMustComplete(bool abVal);
    bool GetNoIdlesFlag() const;
    void SetNoIdlesFlag(bool);
    bool GetDefensive() const;
    void SetDefensive(bool abVal);
    bool GetWaiting() const;
    void SetWaiting(bool abVal);
    bool GetAllowFalls() const;
    void SetAllowFalls(bool abVal);
    bool GetPretendInCombat() const;
    void SetPretendInCombat(bool abVal);
    bool GetContinueDuringCombat() const;
    void SetContinueDuringCombat(bool abVal);
    bool GetGuardWarnBehavior() const;
    void SetGuardWarnBehavior(bool abVal);
    bool GetDialogueWait() const;
    void SetDialogueWait(bool abVal);
    bool QIgnoreCombat() const;
    void SetIgnoreCombat(bool abVal);
    bool GetNonOverriddenDrawWeaponFlag() const;
    bool GetNonOverriddenForceUnequipWeapon() const;
    unsigned short GetFOFlags() const;
    void SetFOEnableHellosToPlayer(bool abVal);
    void SetFOEnableRandomConversations(bool abVal);
    void SetFOEnableObserveCombatBehavior(bool abVal);
    void SetFOEnableGreetCorpseBehavior(bool abVal);
    void SetFOEnableReactionToPlayerActions(bool abVal);
    void SetFOEnableFriendlyFireComments(bool abVal);
    void SetFOEnableAggroRadiusBehavior(bool abVal);
    void SetFOEnableIdleChatterBehavior(bool abVal);
    void SetFOEnableAvoidRadiationBehavior(bool abVal);
    void SetFOEnableWorldInteractions(bool abVal);
    void SetFOEnableIdleChatterOffforScene(bool abVal);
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
    bool GuardGetTargetIsLinkedRef();
    void GuardSetTargetIsLinkedRef(bool);
    bool GuardGetContinueInCombatAtTarget();
    bool GuardGetContinueInCombatAtLocation();
    void GuardSetContinueInCombatAtTarget(bool);
    bool FleeNonCombatGetFleeFrom();
    void FleeNonCombatSetFleeFrom(bool);
    bool SandboxGetLocationIsLinkedRef() const;
    bool SandboxGetAllowEating() const;
    bool SandboxGetAllowSleeping() const;
    bool SandboxGetAllowConversation() const;
    bool SandboxGetAllowIdleMarkers() const;
    bool SandboxGetAllowFurniture() const;
    bool SandboxGetAllowWandering() const;
    void SandboxSetLocationIsLinkedRef(bool abVal);
    void SandboxSetAllowEating(bool abVal);
    void SandboxSetAllowSleeping(bool abVal);
    void SandboxSetAllowConversation(bool abVal);
    void SandboxSetAllowIdleMarkers(bool abVal);
    void SandboxSetAllowFurniture(bool abVal);
    void SandboxSetAllowWandering(bool abVal);
    bool UseItemGetReplaceAfterUse();
    void UseItemSetReplaceAfterUse(bool);
    bool UseItemGetSitDown();
    void UseItemSetSitDown(bool);
    bool AmbushGetHideWhileAmbushing();
    void AmbushSetHideWhileAmbushing(bool);
    bool AmbushGetLocationAtLinkedRef();
    void AmbushSetLocationAtLinkedRef(bool);
    bool SearchGetAllowBuying();
    void SearchSetAllowBuying(bool);
    bool SearchGetAllowKilling();
    void SearchSetAllowKilling(bool);
    bool SearchGetAllowStealing();
    void SearchSetAllowStealing(bool);
    bool LandGetAllowSearch();
    void LandSetAllowSearch(bool abVal);
    bool LandGetAllowSearchNearDest();
    void LandSetAllowSearchNearDest(bool aVal);
    bool FlyGetUseHeightOffset();
    void FlySetUseHeightOffset(bool abVal);
    bool QFlyProceduralCrashLand();
    void SetFlyProceduralCrashLand(bool abVal);
    bool QFlyProceduralFastTravelLand();
    void SetFlyProceduralFastTravelLand(bool abVal);
    bool IsScriptPackage();
    void SetScriptPackage(bool abVal);
    bool IsNeverToRun();
    void SetNeverRun(TESObjectREFR * pref, bool abVal);
    PTYPE GetPackType() const;
    PackageLocation * GetPackageLocation() const;
    PackageLocation * GetPackageSecondLocation();
    PackageLocation * GetPackageSearchLocation();
    PackageTarget * GetPackageTarget();
    PackageSchedule * GetPackageSchedule();
    TESCondition * GetPackageConditions();
    const TESCondition & QPackageConditionsConst() const;
    BGSIdleCollection * GetPackageIdles();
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
    TESIdleForm * GetOnBeginIdle();
    TESIdleForm * GetOnEndIdle();
    TESIdleForm * GetOnChangeIdle();
    TESTopicInfo * GetOnBeginTopicInfo(TESObjectREFR * apSpeaker) const;
    TESTopicInfo * GetOnEndTopicInfo(TESObjectREFR * apSpeaker) const;
    TESTopicInfo * GetOnChangeTopicInfo(TESObjectREFR * apSpeaker) const;
    TESCombatStyle * GetCombatStyle();
    void SetCombatStyle(TESCombatStyle * apStyle);
    TESQuest * QOwnerQuest() const;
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
    PACKAGE_PROCEDURE_TYPE GetProcedureType() const;
    void SetProcedureType(PACKAGE_PROCEDURE_TYPE aetype);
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
    unsigned int IncRefCount();
    unsigned int DecRefCount();
    virtual unsigned int GetRefCount() const;
    PACKAGE_PROCEDURE_TYPE GetPackProcedure();
    bool QualifyAsCurrentPackage(Actor * apActor);
    void InitializeChosenPackage(Actor * apActor);
    static bool FormMatchesPackageObjectType(TESForm * apForm, PACKAGE_OBJECT_TYPE aeType);
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm * apForm);
    virtual const char * GetObjectTypeName() const;
    float GetPackageRadiusActorToLocation(Actor * apMobileObject, bool abSecondLoc);
    float GetPackageRadiusActorToRefTarget(Actor *, bool);
    float GetPackageRadiusTargetToLocation(Actor * apMobileObject, bool abSecondLoc);
    bool GetDrawWeaponFlag();
    void RebuildProcedureTypeIfNecessary(TESObjectREFR * apLinkedRef);
protected:
    bool GetPCContinue() const;
    bool GetUsePrefSpeed() const;
    bool GetAlwaysSneak() const;
    bool GetAllowsSwim() const;
    bool GetCombatAlert() const;
    bool GetForceUnequipWeapon() const;
    bool GetWearSleepOutfit() const;
    bool GetMaintainSpeedThroughGoal() const;
    bool GetTreatAsPlayerFollower() const;
    bool GetRequestBlockIdles() const;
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
    unsigned int GetSecondLocationRadius();
public:
    static const unsigned int uiTypeID;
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
    GetObjectbyPackObjTypeFunctor(PACKAGE_OBJECT_TYPE aePackObjType);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    TESBoundObject * QFoundObj() const;
    unsigned int QCount() const;
private:
    PACKAGE_OBJECT_TYPE ePackObjType;  // 0x0
    TESBoundObject * pFoundObj;  // 0x8
    unsigned int uiCount;  // 0x10
};
