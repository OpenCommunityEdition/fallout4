#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/menus/hudtypes.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/misc/enums.h"

class Actor;
class BGSSoundDescriptorForm;
class BSFixedString;
class BSTArrayHeapAllocator;
class HUDDirectionalHitIndicatorDataArray;
class HUDExplosiveIndicatorDataArray;
class ShowRolloverParameters;
class TESObjectREFR;
struct AutoLoadDoorRolloverData;
struct HUDDirectionalHitIndicatorData;
struct HUDEnemyHealthDisplayData;
struct HUDExplosiveAmmoCounterData;
struct HUDExplosiveIndicatorData;
struct HUDNotificationDisplayData;
struct HUDPerkVaultBoyData;
struct PlayerAmmoCounts;
struct SaveLoadMessageStringData;
struct ShowHUDMessageEvent;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;
namespace nsHUDTypes { class ObjectiveData; }
namespace nsStatsMenuUtils { class ConditionBoyFunctor; }

struct PlayerUpdateEvent {
};

struct RevertPlayerCharacterEvent {
};

struct EndLoadGameEvent {
};

struct ClearHUDMessagesEvent {
};

struct DoBeforeNewOrLoadCompletedEvent {
};

struct MeleeAttackJustReleasedEvent {
};

struct ClearQuickContainerEvent {
};

struct QueueSurvivalBumpDownMessage {
};

class SaveLoadMessageTypeEvent : public BSTValueEvent<SaveLoadMessageType> {
public:
    SaveLoadMessageTypeEvent(SaveLoadMessageType aValue);
    SaveLoadMessageTypeEvent(BSTValueEventFlag aValue);
};

struct SaveLoadMessageStringData {
    SaveLoadMessageStringData(const char * apMessage, const char * apSoundIDString);
    BSFixedStringCS MessageString;  // 0x0
    BSFixedString SoundIDString;  // 0x8
};

class SaveLoadMessageStringEvent : public BSTValueEvent<SaveLoadMessageStringData> {
public:
    SaveLoadMessageStringEvent(const SaveLoadMessageStringData & arValue);
    SaveLoadMessageStringEvent(BSTValueEventFlag arValue);
};

struct HUDNotificationDisplayData {
    BSFixedStringCS PrefixText;  // 0x0
    BSFixedStringCS MessageText;  // 0x8
};

class ShowingFeaturedItemVaultBoyEvent : public BSTValueEvent<bool> {
public:
    ShowingFeaturedItemVaultBoyEvent(bool aValue);
    ShowingFeaturedItemVaultBoyEvent(BSTValueEventFlag aValue);
};

class DisplayFatigueWarningEvent : public BSTValueEvent<bool> {
public:
    DisplayFatigueWarningEvent(bool aValue);
    DisplayFatigueWarningEvent(BSTValueEventFlag aValue);
};

class IsPipboyActiveEvent : public BSTValueEvent<bool> {
public:
    IsPipboyActiveEvent(bool aValue);
    IsPipboyActiveEvent(BSTValueEventFlag aValue);
};

class CanDisplayNextHUDObjective : public BSTValueEvent<bool> {
public:
    CanDisplayNextHUDObjective(bool aValue);
    CanDisplayNextHUDObjective(BSTValueEventFlag aValue);
};

class CanDisplayNextHUDMessage : public BSTValueEvent<bool> {
public:
    CanDisplayNextHUDMessage(bool aValue);
    CanDisplayNextHUDMessage(BSTValueEventFlag aValue);
};

class HUDObjectiveDisplayEvent : public BSTValueEvent<nsHUDTypes::ObjectiveData> {
public:
    HUDObjectiveDisplayEvent(const nsHUDTypes::ObjectiveData & arValue);
    HUDObjectiveDisplayEvent(BSTValueEventFlag arValue);
};

class HUDNotificationDisplayEvent : public BSTValueEvent<HUDNotificationDisplayData> {
public:
    HUDNotificationDisplayEvent(const HUDNotificationDisplayData & arValue);
    HUDNotificationDisplayEvent(BSTValueEventFlag arValue);
};

class ShowingExperienceEvent : public BSTValueEvent<bool> {
public:
    ShowingExperienceEvent(bool aValue);
    ShowingExperienceEvent(BSTValueEventFlag aValue);
};

class ObjectivesInWayOfXP : public BSTValueEvent<bool> {
public:
    ObjectivesInWayOfXP(bool aValue);
    ObjectivesInWayOfXP(BSTValueEventFlag aValue);
};

class BlockPipboyOpeningEvent : public BSTValueEvent<bool> {
public:
    BlockPipboyOpeningEvent(bool aValue);
    BlockPipboyOpeningEvent(BSTValueEventFlag aValue);
};

struct HUDPerkVaultBoyData {
    HUDPerkVaultBoyData();
    BSFixedString SwfName;  // 0x0
    const BGSSoundDescriptorForm * pSoundForm;  // 0x8
    bool VATSCritAppliedAnim;  // 0x10
    bool VATSCritFilledAnim;  // 0x11
    bool DialogueSpeechChallengeAnim;  // 0x12
};

class ShowingDialogueSpeechChallengeAnim : public BSTValueEvent<bool> {
public:
    ShowingDialogueSpeechChallengeAnim(bool aValue);
    ShowingDialogueSpeechChallengeAnim(BSTValueEventFlag aValue);
};

class ShowingVATSCritAnim : public BSTValueEvent<bool> {
public:
    ShowingVATSCritAnim(bool aValue);
    ShowingVATSCritAnim(BSTValueEventFlag aValue);
};

class ShowingPerkVaultBoyState : public BSTValueEvent<bool> {
public:
    ShowingPerkVaultBoyState(bool aValue);
    ShowingPerkVaultBoyState(BSTValueEventFlag aValue);
};

class HUDPerkVaultBoySwfDisplayEvent : public BSTValueEvent<HUDPerkVaultBoyData> {
public:
    HUDPerkVaultBoySwfDisplayEvent(const HUDPerkVaultBoyData & arValue);
    HUDPerkVaultBoySwfDisplayEvent(BSTValueEventFlag arValue);
};

class HUDQuestVaultBoySwfName : public BSTValueEvent<BSFixedString> {
public:
    HUDQuestVaultBoySwfName(const BSFixedString & arValue);
    HUDQuestVaultBoySwfName(BSTValueEventFlag arValue);
};

class ShowingLongSubtitleEvent : public BSTValueEvent<bool> {
public:
    ShowingLongSubtitleEvent(bool aValue);
    ShowingLongSubtitleEvent(BSTValueEventFlag aValue);
};

class ShowingWideSubtitleEvent : public BSTValueEvent<bool> {
public:
    ShowingWideSubtitleEvent(bool aValue);
    ShowingWideSubtitleEvent(BSTValueEventFlag aValue);
};

class HasHUDMessagesEvent : public BSTValueEvent<bool> {
public:
    HasHUDMessagesEvent(bool aValue);
    HasHUDMessagesEvent(BSTValueEventFlag aValue);
};

struct ShowHUDMessageEvent {
    ShowHUDMessageEvent(const char * apMessageText, const char * apSoundName, bool aCanBeThrottled, bool aIsWarningMessage, bool aIsRadioMessage);
    BSFixedString MessageText;  // 0x0
    BSFixedString SoundName;  // 0x8
    bool CanBeThrottled;  // 0x10
    bool IsWarningMessage;  // 0x11
    bool IsRadioMessage;  // 0x12
};

class HUDMessageDisplayDataEvent : public BSTValueEvent<ShowHUDMessageEvent> {
public:
    HUDMessageDisplayDataEvent(const ShowHUDMessageEvent & arValue);
    HUDMessageDisplayDataEvent(BSTValueEventFlag arValue);
};

struct ThrottleMessageData {
    ThrottleMessageData(const BSFixedString & arMessageText, unsigned int aThrottleTime);
    ThrottleMessageData(const BSFixedString & arMessageText);
    BSFixedString MessageText;  // 0x0
    ManualCountdownTimer ThrottleTimer;  // 0x8
};

struct HUDRolloverIsCrime : public BSTValueEvent<bool> {
    HUDRolloverIsCrime(bool aValue);
    HUDRolloverIsCrime(BSTValueEventFlag aValue);
};

class ShowRolloverParameters {
public:
    bool operator==(const ShowRolloverParameters & arRHS) const;
    BSFixedString RolloverNoun;  // 0x0
    BSFixedString ActivateButtonText;  // 0x8
    BSFixedString ActivateButtonTextSecondary;  // 0x10
    bool ActivateButtonEnabled;  // 0x18
    bool SecondaryButtonEnabled;  // 0x19
    bool Holotape;  // 0x1a
    bool Legendary;  // 0x1b
    bool TaggedForSearch;  // 0x1c
    UserEvents::INPUT_CONTEXT_ID InputContextOverride;  // 0x20
};

class HUDRolloverStateEvent : public BSTValueEvent<ShowRolloverParameters> {
public:
    HUDRolloverStateEvent(const ShowRolloverParameters & arValue);
    HUDRolloverStateEvent(BSTValueEventFlag arValue);
};

class CompanionMenuEnabled : public BSTValueEvent<bool> {
public:
    CompanionMenuEnabled(bool aValue);
    CompanionMenuEnabled(BSTValueEventFlag aValue);
};

class MultiActivateUseRolloverEvent : public BSTValueEvent<MultiActivateRolloverMode> {
public:
    MultiActivateUseRolloverEvent(MultiActivateRolloverMode aValue);
    MultiActivateUseRolloverEvent(BSTValueEventFlag aValue);
};

struct AutoLoadDoorRolloverData {
    AutoLoadDoorRolloverData(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & ahAutoLoadDoor, const BGSLocalizedString & arDoorRolloverText);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAutoLoadDoor;  // 0x0
    BGSLocalizedString DoorRolloverText;  // 0x8
};

struct AutoLoadDoorRolloverEvent : public BSTValueEvent<AutoLoadDoorRolloverData> {
    AutoLoadDoorRolloverEvent(const AutoLoadDoorRolloverData & arValue);
    AutoLoadDoorRolloverEvent(BSTValueEventFlag arValue);
};

struct HUDCommmandModeEvent : public BSTValueEvent<bool> {
    HUDCommmandModeEvent(bool aValue);
    HUDCommmandModeEvent(BSTValueEventFlag aValue);
};

struct HUDReinitializedEvent : public BSTValueEvent<bool> {
    HUDReinitializedEvent();
    HUDReinitializedEvent(BSTValueEventFlag);
};

struct PickRefStateChangedEvent : public BSTValueEvent<bool> {
    PickRefStateChangedEvent();
    PickRefStateChangedEvent(BSTValueEventFlag);
};

class ConditionBoyEvent : public BSTValueEvent<nsStatsMenuUtils::ConditionBoyFunctor> {
public:
    ConditionBoyEvent(const nsStatsMenuUtils::ConditionBoyFunctor & arValue);
    ConditionBoyEvent(BSTValueEventFlag arValue);
};

class VATSCommandTargetEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > {
public:
    VATSCommandTargetEvent(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & arValue);
    VATSCommandTargetEvent(BSTValueEventFlag arValue);
};

class PlayerActivatePickRefEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > {
public:
    PlayerActivatePickRefEvent(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & arValue);
    PlayerActivatePickRefEvent(BSTValueEventFlag arValue);
};

class VATSForcedEnemyHealthPercentEvent : public BSTValueEvent<float> {
public:
    VATSForcedEnemyHealthPercentEvent(float aValue);
    VATSForcedEnemyHealthPercentEvent(BSTValueEventFlag aValue);
};

class PlayerWeaponReloadEvent : public BSTValueEvent<bool> {
public:
    PlayerWeaponReloadEvent();
};

class HUDTutorialTextEvent : public BSTValueEvent<BSFixedString> {
public:
    HUDTutorialTextEvent(BSFixedString & arValue);
    HUDTutorialTextEvent(BSTValueEventFlag arValue);
};

class CanShowTutorialMessageEvent : public BSTValueEvent<bool> {
public:
    CanShowTutorialMessageEvent(bool);
    CanShowTutorialMessageEvent(BSTValueEventFlag);
};

class CompletedDisplayQuestUpdateEvent : public BSTValueEvent<bool> {
public:
    CompletedDisplayQuestUpdateEvent(bool);
    CompletedDisplayQuestUpdateEvent(BSTValueEventFlag);
};

struct PlayerAmmoCounts {
    bool operator==(const PlayerAmmoCounts & arRHS) const;
    unsigned int ClipAmmo;  // 0x0
    unsigned int ReserveAmmo;  // 0x4
};

class PlayerAmmoCountEvent : public BSTValueEvent<PlayerAmmoCounts> {
public:
    PlayerAmmoCountEvent(const PlayerAmmoCounts & arValue);
    PlayerAmmoCountEvent(BSTValueEventFlag arValue);
};

class PlayerCrosshairModeEvent : public BSTValueEvent<CrosshairMode> {
public:
    PlayerCrosshairModeEvent(CrosshairMode aeValue);
    PlayerCrosshairModeEvent(BSTValueEventFlag aeValue);
};

class PlayerSetWeaponStateEvent : public BSTValueEvent<WEAPON_STATE> {
public:
    PlayerSetWeaponStateEvent(WEAPON_STATE aeValue);
    PlayerSetWeaponStateEvent(BSTValueEventFlag aeValue);
};

class PipboyLightEvent : public BSTValueEvent<bool> {
public:
    PipboyLightEvent(bool aValue);
};

struct HUDEnemyHealthDisplayData {
    typedef BSFixedString TargetNameString;
    bool operator==(const HUDEnemyHealthDisplayData & arRHS) const;
    BSFixedString TargetName;  // 0x0
    float EnemyHealth;  // 0x8
    float BackgroundHealth;  // 0xc
    bool UseHUDWarningColor;  // 0x10
    bool ShowLegendaryIcon;  // 0x11
    bool ShowSkullIcon;  // 0x12
};

class HUDEnemyHealthDisplayEvent : public BSTValueEvent<HUDEnemyHealthDisplayData> {
public:
    HUDEnemyHealthDisplayEvent(const HUDEnemyHealthDisplayData & arValue);
    HUDEnemyHealthDisplayEvent(BSTValueEventFlag arValue);
};

struct HUDExplosiveIndicatorData {
    HUDExplosiveIndicatorData(ExplosiveIndicatorType aType, float aDistanceSquared, float aAngleToPlayer);
    HUDExplosiveIndicatorData();
    HUDExplosiveIndicatorData & operator=(const HUDExplosiveIndicatorData & arData);
    bool operator==(const HUDExplosiveIndicatorData & arData) const;
    ExplosiveIndicatorType IndicatorType;  // 0x0
    float DistanceSquared;  // 0x4
    float AngleToPlayer;  // 0x8
};

class HUDExplosiveIndicatorDataArray {
public:
    void operator=(const HUDExplosiveIndicatorDataArray & arArray);
    bool operator==(const HUDExplosiveIndicatorDataArray & arArray) const;
    BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator> ActiveExplosivesA;  // 0x0
};

class ExplosiveIndicatorResultEvent : public BSTValueEvent<HUDExplosiveIndicatorDataArray> {
public:
    ExplosiveIndicatorResultEvent(const HUDExplosiveIndicatorDataArray & arValue);
    ExplosiveIndicatorResultEvent(BSTValueEventFlag arValue);
};

struct HUDDirectionalHitIndicatorData {
    HUDDirectionalHitIndicatorData(unsigned __int64 aTimeHitOccurred, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahWhoHitMe, bool aIsNew);
    HUDDirectionalHitIndicatorData();
    HUDDirectionalHitIndicatorData & operator=(const HUDDirectionalHitIndicatorData & arData);
    bool operator==(const HUDDirectionalHitIndicatorData & arData) const;
    unsigned __int64 TimeHitOccurred;  // 0x0
    float AngleToPlayer;  // 0x8
    float CalculatedAlpha;  // 0xc
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hWhoHitMe;  // 0x10
    bool IsNew;  // 0x14
};

class HUDDirectionalHitIndicatorDataArray {
public:
    void operator=(const HUDDirectionalHitIndicatorDataArray & arArray);
    bool operator==(const HUDDirectionalHitIndicatorDataArray & arArray) const;
    BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> ActiveDirectionalHitsA;  // 0x0
};

class DirectionalHitIndicatorResultEvent : public BSTValueEvent<HUDDirectionalHitIndicatorDataArray> {
public:
    DirectionalHitIndicatorResultEvent(const HUDDirectionalHitIndicatorDataArray & arValue);
    DirectionalHitIndicatorResultEvent(BSTValueEventFlag arValue);
};

struct HUDExplosiveAmmoCounterData {
    HUDExplosiveAmmoCounterData();
    bool operator==(const HUDExplosiveAmmoCounterData &) const;
    ExplosiveAmmoType Type;  // 0x0
    unsigned int Count;  // 0x4
};

struct HUDExplosiveAmmoCounterEvent : public BSTValueEvent<HUDExplosiveAmmoCounterData> {
    HUDExplosiveAmmoCounterEvent(const HUDExplosiveAmmoCounterData &);
    HUDExplosiveAmmoCounterEvent(BSTValueEventFlag);
};

struct PowerArmorLightData {
    PowerArmorLightData(bool aLightOn);
    bool LightOn;  // 0x0
};
