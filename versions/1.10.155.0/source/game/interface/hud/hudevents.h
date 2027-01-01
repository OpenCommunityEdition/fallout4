#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/menus/hudtypes.h"
#include "game/interface/menus/statsmenuutils.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/misc/enums.h"

class Actor;
class BGSSoundDescriptorForm;
class BSTArrayHeapAllocator;
class TESObjectREFR;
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
    SaveLoadMessageTypeEvent(SaveLoadMessageType aValue) : BSTValueEvent(aValue) {}
    SaveLoadMessageTypeEvent(BSTValueEventFlag) {}
};

struct SaveLoadMessageStringData {
    SaveLoadMessageStringData(const char *apMessage, const char *apSoundIDString)
        : MessageString(apMessage), SoundIDString(apSoundIDString) {}

    BSFixedStringCS MessageString;
    BSFixedString SoundIDString;
};

class SaveLoadMessageStringEvent : public BSTValueEvent<SaveLoadMessageStringData> {
public:
    SaveLoadMessageStringEvent(const SaveLoadMessageStringData &arValue) : BSTValueEvent(arValue) {}
    SaveLoadMessageStringEvent(BSTValueEventFlag) {}
};

struct HUDNotificationDisplayData {
    BSFixedStringCS PrefixText;
    BSFixedStringCS MessageText;
};

class ShowingFeaturedItemVaultBoyEvent : public BSTValueEvent<bool> {
public:
    ShowingFeaturedItemVaultBoyEvent(bool aValue) : BSTValueEvent(aValue) {}
    ShowingFeaturedItemVaultBoyEvent(BSTValueEventFlag) {}
};

class DisplayFatigueWarningEvent : public BSTValueEvent<bool> {
public:
    DisplayFatigueWarningEvent(bool aValue) : BSTValueEvent(aValue) {}
    DisplayFatigueWarningEvent(BSTValueEventFlag) {}
};

class IsPipboyActiveEvent : public BSTValueEvent<bool> {
public:
    IsPipboyActiveEvent(bool aValue) : BSTValueEvent(aValue) {}
    IsPipboyActiveEvent(BSTValueEventFlag) {}
};

class CanDisplayNextHUDObjective : public BSTValueEvent<bool> {
public:
    CanDisplayNextHUDObjective(bool aValue) : BSTValueEvent(aValue) {}
    CanDisplayNextHUDObjective(BSTValueEventFlag) {}
};

class CanDisplayNextHUDMessage : public BSTValueEvent<bool> {
public:
    CanDisplayNextHUDMessage(bool aValue) : BSTValueEvent(aValue) {}
    CanDisplayNextHUDMessage(BSTValueEventFlag) {}
};

class HUDObjectiveDisplayEvent : public BSTValueEvent<nsHUDTypes::ObjectiveData> {
public:
    HUDObjectiveDisplayEvent(const nsHUDTypes::ObjectiveData &arValue) : BSTValueEvent(arValue) {}
    HUDObjectiveDisplayEvent(BSTValueEventFlag) {}
};

class HUDNotificationDisplayEvent : public BSTValueEvent<HUDNotificationDisplayData> {
public:
    HUDNotificationDisplayEvent(const HUDNotificationDisplayData &arValue) : BSTValueEvent(arValue) {}
    HUDNotificationDisplayEvent(BSTValueEventFlag) {}
};

class ShowingExperienceEvent : public BSTValueEvent<bool> {
public:
    ShowingExperienceEvent(bool aValue) : BSTValueEvent(aValue) {}
    ShowingExperienceEvent(BSTValueEventFlag) {}
};

class ObjectivesInWayOfXP : public BSTValueEvent<bool> {
public:
    ObjectivesInWayOfXP(bool aValue) : BSTValueEvent(aValue) {}
    ObjectivesInWayOfXP(BSTValueEventFlag) {}
};

class BlockPipboyOpeningEvent : public BSTValueEvent<bool> {
public:
    BlockPipboyOpeningEvent(bool aValue) : BSTValueEvent(aValue) {}
    BlockPipboyOpeningEvent(BSTValueEventFlag) {}
};

struct HUDPerkVaultBoyData {
    HUDPerkVaultBoyData()
        : pSoundForm(nullptr), VATSCritAppliedAnim(false), VATSCritFilledAnim(false), DialogueSpeechChallengeAnim(false) {}

    BSFixedString SwfName;
    const BGSSoundDescriptorForm * pSoundForm;
    bool VATSCritAppliedAnim;
    bool VATSCritFilledAnim;
    bool DialogueSpeechChallengeAnim;
};

class ShowingDialogueSpeechChallengeAnim : public BSTValueEvent<bool> {
public:
    ShowingDialogueSpeechChallengeAnim(bool aValue) : BSTValueEvent(aValue) {}
    ShowingDialogueSpeechChallengeAnim(BSTValueEventFlag) {}
};

class ShowingVATSCritAnim : public BSTValueEvent<bool> {
public:
    ShowingVATSCritAnim(bool aValue) : BSTValueEvent(aValue) {}
    ShowingVATSCritAnim(BSTValueEventFlag) {}
};

class ShowingPerkVaultBoyState : public BSTValueEvent<bool> {
public:
    ShowingPerkVaultBoyState(bool aValue) : BSTValueEvent(aValue) {}
    ShowingPerkVaultBoyState(BSTValueEventFlag) {}
};

class HUDPerkVaultBoySwfDisplayEvent : public BSTValueEvent<HUDPerkVaultBoyData> {
public:
    HUDPerkVaultBoySwfDisplayEvent(const HUDPerkVaultBoyData &arValue) : BSTValueEvent(arValue) {}
    HUDPerkVaultBoySwfDisplayEvent(BSTValueEventFlag) {}
};

class HUDQuestVaultBoySwfName : public BSTValueEvent<BSFixedString> {
public:
    HUDQuestVaultBoySwfName(const BSFixedString &arValue) : BSTValueEvent(arValue) {}
    HUDQuestVaultBoySwfName(BSTValueEventFlag) {}
};

class ShowingLongSubtitleEvent : public BSTValueEvent<bool> {
public:
    ShowingLongSubtitleEvent(bool aValue) : BSTValueEvent(aValue) {}
    ShowingLongSubtitleEvent(BSTValueEventFlag) {}
};

class ShowingWideSubtitleEvent : public BSTValueEvent<bool> {
public:
    ShowingWideSubtitleEvent(bool aValue) : BSTValueEvent(aValue) {}
    ShowingWideSubtitleEvent(BSTValueEventFlag) {}
};

class HasHUDMessagesEvent : public BSTValueEvent<bool> {
public:
    HasHUDMessagesEvent(bool aValue) : BSTValueEvent(aValue) {}
    HasHUDMessagesEvent(BSTValueEventFlag) {}
};

struct ShowHUDMessageEvent {
    ShowHUDMessageEvent(const char *apMessageText, const char *apSoundName, bool aCanBeThrottled, bool aIsWarningMessage,
                        bool aIsRadioMessage)
        : MessageText(apMessageText), SoundName(apSoundName), CanBeThrottled(aCanBeThrottled), IsWarningMessage(aIsWarningMessage),
          IsRadioMessage(aIsRadioMessage) {}

    BSFixedString MessageText;
    BSFixedString SoundName;
    bool CanBeThrottled;
    bool IsWarningMessage;
    bool IsRadioMessage;
};

class HUDMessageDisplayDataEvent : public BSTValueEvent<ShowHUDMessageEvent> {
public:
    HUDMessageDisplayDataEvent(const ShowHUDMessageEvent &arValue) : BSTValueEvent(arValue) {}
    HUDMessageDisplayDataEvent(BSTValueEventFlag) {}
};

struct ThrottleMessageData {
    ThrottleMessageData(const BSFixedString &arMessageText, unsigned int aThrottleTime)
        : MessageText(arMessageText), ThrottleTimer(aThrottleTime) {}

    ThrottleMessageData(const BSFixedString &arMessageText) : MessageText(arMessageText) {}

    BSFixedString MessageText;
    ManualCountdownTimer ThrottleTimer;
};

struct HUDRolloverIsCrime : public BSTValueEvent<bool> {
    HUDRolloverIsCrime(bool aValue) : BSTValueEvent(aValue) {}
    HUDRolloverIsCrime(BSTValueEventFlag) {}
};

class ShowRolloverParameters {
public:
    bool operator==(const ShowRolloverParameters &arRHS) const {
        return RolloverNoun == arRHS.RolloverNoun && ActivateButtonText == arRHS.ActivateButtonText &&
               ActivateButtonTextSecondary == arRHS.ActivateButtonTextSecondary && ActivateButtonEnabled == arRHS.ActivateButtonEnabled &&
               SecondaryButtonEnabled == arRHS.SecondaryButtonEnabled && Holotape == arRHS.Holotape && Legendary == arRHS.Legendary &&
               TaggedForSearch == arRHS.TaggedForSearch && InputContextOverride == arRHS.InputContextOverride;
    }

    BSFixedString RolloverNoun;
    BSFixedString ActivateButtonText;
    BSFixedString ActivateButtonTextSecondary;
    bool ActivateButtonEnabled;
    bool SecondaryButtonEnabled;
    bool Holotape;
    bool Legendary;
    bool TaggedForSearch;
    UserEvents::INPUT_CONTEXT_ID InputContextOverride;
};

class HUDRolloverStateEvent : public BSTValueEvent<ShowRolloverParameters> {
public:
    HUDRolloverStateEvent(const ShowRolloverParameters &arValue) : BSTValueEvent(arValue) {}
    HUDRolloverStateEvent(BSTValueEventFlag) {}
};

class CompanionMenuEnabled : public BSTValueEvent<bool> {
public:
    CompanionMenuEnabled(bool aValue) : BSTValueEvent(aValue) {}
    CompanionMenuEnabled(BSTValueEventFlag) {}
};

class MultiActivateUseRolloverEvent : public BSTValueEvent<MultiActivateRolloverMode> {
public:
    MultiActivateUseRolloverEvent(MultiActivateRolloverMode aValue) : BSTValueEvent(aValue) {}
    MultiActivateUseRolloverEvent(BSTValueEventFlag) {}
};

struct AutoLoadDoorRolloverData {
    AutoLoadDoorRolloverData(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &ahAutoLoadDoor,
                             const BGSLocalizedString &arDoorRolloverText)
        : hAutoLoadDoor(ahAutoLoadDoor), DoorRolloverText(arDoorRolloverText) {}

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAutoLoadDoor;
    BGSLocalizedString DoorRolloverText;
};

struct AutoLoadDoorRolloverEvent : public BSTValueEvent<AutoLoadDoorRolloverData> {
    AutoLoadDoorRolloverEvent(const AutoLoadDoorRolloverData &arValue) : BSTValueEvent(arValue) {}
    AutoLoadDoorRolloverEvent(BSTValueEventFlag) {}
};

struct HUDCommmandModeEvent : public BSTValueEvent<bool> {
    HUDCommmandModeEvent(bool aValue) : BSTValueEvent(aValue) {}
    HUDCommmandModeEvent(BSTValueEventFlag) {}
};

struct HUDReinitializedEvent : public BSTValueEvent<bool> {
    HUDReinitializedEvent() : BSTValueEvent(true) {}
    HUDReinitializedEvent(BSTValueEventFlag) {}
};

struct PickRefStateChangedEvent : public BSTValueEvent<bool> {
    PickRefStateChangedEvent() : BSTValueEvent(true) {}
    PickRefStateChangedEvent(BSTValueEventFlag) {}
};

class ConditionBoyEvent : public BSTValueEvent<nsStatsMenuUtils::ConditionBoyFunctor> {
public:
    ConditionBoyEvent(const nsStatsMenuUtils::ConditionBoyFunctor &arValue) : BSTValueEvent(arValue) {}
    ConditionBoyEvent(BSTValueEventFlag) {}
};

class VATSCommandTargetEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > {
public:
    VATSCommandTargetEvent(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arValue) : BSTValueEvent(arValue) {}
    VATSCommandTargetEvent(BSTValueEventFlag) {}
};

class PlayerActivatePickRefEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > {
public:
    PlayerActivatePickRefEvent(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arValue) : BSTValueEvent(arValue) {}
    PlayerActivatePickRefEvent(BSTValueEventFlag) {}
};

class VATSForcedEnemyHealthPercentEvent : public BSTValueEvent<float> {
public:
    VATSForcedEnemyHealthPercentEvent(float aValue) : BSTValueEvent(aValue) {}
    VATSForcedEnemyHealthPercentEvent(BSTValueEventFlag) {}
};

class PlayerWeaponReloadEvent : public BSTValueEvent<bool> {
public:
    PlayerWeaponReloadEvent() : BSTValueEvent(true) {}
};

class HUDTutorialTextEvent : public BSTValueEvent<BSFixedString> {
public:
    HUDTutorialTextEvent(BSFixedString &arValue) : BSTValueEvent(arValue) {}
    HUDTutorialTextEvent(BSTValueEventFlag) {}
};

class CanShowTutorialMessageEvent : public BSTValueEvent<bool> {
public:
    CanShowTutorialMessageEvent(bool aValue) : BSTValueEvent(aValue) {}
    CanShowTutorialMessageEvent(BSTValueEventFlag) {}
};

class CompletedDisplayQuestUpdateEvent : public BSTValueEvent<bool> {
public:
    CompletedDisplayQuestUpdateEvent(bool aValue) : BSTValueEvent(aValue) {}
    CompletedDisplayQuestUpdateEvent(BSTValueEventFlag) {}
};

struct PlayerAmmoCounts {
    bool operator==(const PlayerAmmoCounts &arRHS) const { return ClipAmmo == arRHS.ClipAmmo && ReserveAmmo == arRHS.ReserveAmmo; }

    unsigned int ClipAmmo;
    unsigned int ReserveAmmo;
};

class PlayerAmmoCountEvent : public BSTValueEvent<PlayerAmmoCounts> {
public:
    PlayerAmmoCountEvent(const PlayerAmmoCounts &arValue) : BSTValueEvent(arValue) {}
    PlayerAmmoCountEvent(BSTValueEventFlag) {}
};

class PlayerCrosshairModeEvent : public BSTValueEvent<CrosshairMode> {
public:
    PlayerCrosshairModeEvent(CrosshairMode aeValue) : BSTValueEvent(aeValue) {}
    PlayerCrosshairModeEvent(BSTValueEventFlag) {}
};

class PlayerSetWeaponStateEvent : public BSTValueEvent<WEAPON_STATE> {
public:
    PlayerSetWeaponStateEvent(WEAPON_STATE aeValue) : BSTValueEvent(aeValue) {}
    PlayerSetWeaponStateEvent(BSTValueEventFlag) {}
};

class PipboyLightEvent : public BSTValueEvent<bool> {
public:
    PipboyLightEvent(bool aValue) : BSTValueEvent(aValue) {}
};

struct HUDEnemyHealthDisplayData {
    typedef BSFixedString TargetNameString;

    bool operator==(const HUDEnemyHealthDisplayData &arRHS) const {
        return TargetName == arRHS.TargetName && EnemyHealth == arRHS.EnemyHealth && BackgroundHealth == arRHS.BackgroundHealth &&
               UseHUDWarningColor == arRHS.UseHUDWarningColor && ShowLegendaryIcon == arRHS.ShowLegendaryIcon &&
               ShowSkullIcon == arRHS.ShowSkullIcon;
    }

    BSFixedString TargetName;
    float EnemyHealth;
    float BackgroundHealth;
    bool UseHUDWarningColor;
    bool ShowLegendaryIcon;
    bool ShowSkullIcon;
};

class HUDEnemyHealthDisplayEvent : public BSTValueEvent<HUDEnemyHealthDisplayData> {
public:
    HUDEnemyHealthDisplayEvent(const HUDEnemyHealthDisplayData &arValue) : BSTValueEvent(arValue) {}
    HUDEnemyHealthDisplayEvent(BSTValueEventFlag) {}
};

struct HUDExplosiveIndicatorData {
    HUDExplosiveIndicatorData(ExplosiveIndicatorType aType, float aDistanceSquared, float aAngleToPlayer)
        : IndicatorType(aType), DistanceSquared(aDistanceSquared), AngleToPlayer(aAngleToPlayer) {}

    HUDExplosiveIndicatorData() : IndicatorType(static_cast<ExplosiveIndicatorType>(0)), DistanceSquared(0.0f), AngleToPlayer(0.0f) {}

    HUDExplosiveIndicatorData &operator=(const HUDExplosiveIndicatorData &arData) {
        if (&arData != this) {
            IndicatorType = arData.IndicatorType;
            DistanceSquared = arData.DistanceSquared;
            AngleToPlayer = arData.AngleToPlayer;
        }
        return *this;
    }

    bool operator==(const HUDExplosiveIndicatorData &arData) const {
        return IndicatorType == arData.IndicatorType && DistanceSquared == arData.DistanceSquared && AngleToPlayer == arData.AngleToPlayer;
    }

    ExplosiveIndicatorType IndicatorType;
    float DistanceSquared;
    float AngleToPlayer;
};

class HUDExplosiveIndicatorDataArray {
public:
    void operator=(const HUDExplosiveIndicatorDataArray &arArray) { arArray.ActiveExplosivesA.CopyTo(ActiveExplosivesA); }

    bool operator==(const HUDExplosiveIndicatorDataArray &arArray) const {
        return CompareArrays(arArray.ActiveExplosivesA, ActiveExplosivesA);
    }

    BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator> ActiveExplosivesA;
};

class ExplosiveIndicatorResultEvent : public BSTValueEvent<HUDExplosiveIndicatorDataArray> {
public:
    ExplosiveIndicatorResultEvent(const HUDExplosiveIndicatorDataArray &arValue) : BSTValueEvent(arValue) {}
    ExplosiveIndicatorResultEvent(BSTValueEventFlag) {}
};

struct HUDDirectionalHitIndicatorData {
    HUDDirectionalHitIndicatorData(unsigned __int64 aTimeHitOccurred, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahWhoHitMe,
                                   bool aIsNew)
        : TimeHitOccurred(aTimeHitOccurred), AngleToPlayer(0.0f), hWhoHitMe(ahWhoHitMe), IsNew(aIsNew) {}

    HUDDirectionalHitIndicatorData()
        : TimeHitOccurred(0), AngleToPlayer(0.0f), hWhoHitMe(BSUntypedPointerHandle<21, 5>::hNull), IsNew(true) {}

    HUDDirectionalHitIndicatorData &operator=(const HUDDirectionalHitIndicatorData &arData) {
        if (&arData != this) {
            AngleToPlayer = arData.AngleToPlayer;
            TimeHitOccurred = arData.TimeHitOccurred;
            hWhoHitMe = arData.hWhoHitMe;
            IsNew = arData.IsNew;
        }
        return *this;
    }

    bool operator==(const HUDDirectionalHitIndicatorData &arData) const {
        return TimeHitOccurred == arData.TimeHitOccurred && AngleToPlayer == arData.AngleToPlayer &&
               CalculatedAlpha == arData.CalculatedAlpha && hWhoHitMe == arData.hWhoHitMe && IsNew == arData.IsNew;
    }

    unsigned __int64 TimeHitOccurred;
    float AngleToPlayer;
    float CalculatedAlpha;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hWhoHitMe;
    bool IsNew;
};

class HUDDirectionalHitIndicatorDataArray {
public:
    void operator=(const HUDDirectionalHitIndicatorDataArray &arArray) { arArray.ActiveDirectionalHitsA.CopyTo(ActiveDirectionalHitsA); }

    bool operator==(const HUDDirectionalHitIndicatorDataArray &arArray) const {
        return CompareArrays(arArray.ActiveDirectionalHitsA, ActiveDirectionalHitsA);
    }

    BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> ActiveDirectionalHitsA;
};

class DirectionalHitIndicatorResultEvent : public BSTValueEvent<HUDDirectionalHitIndicatorDataArray> {
public:
    DirectionalHitIndicatorResultEvent(const HUDDirectionalHitIndicatorDataArray &arValue) : BSTValueEvent(arValue) {}
    DirectionalHitIndicatorResultEvent(BSTValueEventFlag) {}
};

struct HUDExplosiveAmmoCounterData {
    HUDExplosiveAmmoCounterData() : Type(ExplosiveAmmoType::GRENADE), Count(0) {}
    bool operator==(const HUDExplosiveAmmoCounterData &arRHS) const { return Type == arRHS.Type && Count == arRHS.Count; }

    ExplosiveAmmoType Type;
    unsigned int Count;
};

struct HUDExplosiveAmmoCounterEvent : public BSTValueEvent<HUDExplosiveAmmoCounterData> {
    HUDExplosiveAmmoCounterEvent(const HUDExplosiveAmmoCounterData &arValue) : BSTValueEvent(arValue) {}
    HUDExplosiveAmmoCounterEvent(BSTValueEventFlag) {}
};

struct PowerArmorLightData {
    PowerArmorLightData(bool aLightOn) : LightOn(aLightOn) {}

    bool LightOn;
};
