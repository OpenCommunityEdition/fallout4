#include <stdlib.h>
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremessage.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstimer.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/debug/overlay/hudmenuoverlay.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudradiationmodel.h"
#include "game/interface/pipboymanager.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "shared/ai/actorvalue.h"
#include "shared/magic/effectsetting.h"

extern SettingT<INISettingCollection> uRadRadiationSoundFadeMS;
extern SettingT<INISettingCollection> uRadiationSoundDurationMS;
extern SettingT<INISettingCollection> bAccumulateInstantDamage;
extern SettingT<INISettingCollection> fPowerArmorEnvironmentalRadsMultiplier;
extern SettingT<INISettingCollection> sRadSoundTierThresholds;
extern SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS;
const unsigned int HUDRadiationModel::MaxNumSoundTiersSC = 26;
namespace PowerArmor { bool QActorInPowerArmor(const Actor &arActor); }
namespace PlayerActiveEffectChanged { void RegisterSink(BSTEventSink<PlayerActiveEffectChanged::Event> *apSink); }
namespace PlayerActiveEffectChanged { void UnregisterSink(BSTEventSink<PlayerActiveEffectChanged::Event> *apSink); }
extern SettingT<INISettingCollection> uRadWarningDisplayTimeMS;
namespace nsStatsMenuUtils { float CalculateRadiationDamagePercentOfLethal(); }

SettingT<INISettingCollection> bAccumulateInstantDamage("bAccumulateInstantDamage:Interface", false);
SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS("uInstantRadiationDisplayDurationMS:Interface", 1000u);
SettingT<INISettingCollection> uRadRadiationSoundFadeMS("uRadRadiationSoundFadeMS:Interface", 250u);
SettingT<INISettingCollection> uRadWarningDisplayTimeMS("uRadWarningDisplayTimeMS:Interface", 1000u);
SettingT<INISettingCollection> uRadiationSoundDurationMS("uRadiationSoundDurationMS:Interface", 2000u);
SettingT<INISettingCollection> fPowerArmorEnvironmentalRadsMultiplier("fPowerArmorEnvironmentalRadsMultiplier:Interface", 5.0f);

bool PlayerRadiationDamageData::operator==(const PlayerRadiationDamageData &arRHS) const {
    return spEffect == arRHS.spEffect;
}

PlayerRadiationDamageData::PlayerRadiationDamageData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect) :
                                                     spEffect(arspEffect) {}

bool PlayerRadiationDamageData::IsActive() const {
    return spEffect && spEffect->IsActive();
}

bool PlayerRadiationDamageData::IsRadsEffect() const {
    if (spEffect) {
        const EffectSetting &reffectSetting = mustDeref(spEffect->QEffectSetting());
        if (ActorValue::QRADS() == *reffectSetting.QPrimaryAV() || ActorValue::QRADS() == *reffectSetting.QSecondaryAV())
            return true;
        return false;
    }
    return false;
}

bool PlayerRadiationDamageData::IsIngestionDamage() const {
    bool isIngestionDamage = false;
    if (spEffect) {
        const EffectSetting &reffectSetting = mustDeref(spEffect->QEffectSetting());
        isIngestionDamage = ActorValue::QRAD_INGESTION_RESISTANCE() == *reffectSetting.GetResistanceVariable();
    }
    return isIngestionDamage;
}

float PlayerRadiationDamageData::GetDamageAmount() const {
    float damageAmount = 0.0f;
    if (spEffect) {
        const EffectSetting &reffectSetting = mustDeref(spEffect->QEffectSetting());
        const float magnitude = mustDeref(spEffect).GetMagnitude();
        if (ActorValue::QRADS() == *reffectSetting.QPrimaryAV())
            damageAmount = magnitude;
        if (ActorValue::QRADS() == *reffectSetting.QSecondaryAV())
            damageAmount += magnitude * reffectSetting.GetSecondaryAVWeight();
    }
    return damageAmount;
}

HUDRadiationModel::HUDRadiationModel() : CurrSoundTier(0) {
    PlayerActiveEffectChanged::RegisterSink(this);
    BSTGlobalEvent::RegisterSink<EndLoadGameEvent>(this);
    AcquireActiveRadiationEffects();
    InitializeRadSoundTierThreshholds();
}

void HUDRadiationModel::AcquireActiveRadiationEffects() {
    if (pPlayer) {
        auto addActiveRadiationEffectsFunc = [this](const BSTSmartPointer<ActiveEffect> &arspEffect) {
            PlayerRadiationDamageData damageData(arspEffect);
            if (damageData.IsActive() && damageData.IsRadsEffect())
                AddActiveEffect(damageData);
            return BSContainer::Continue;
        };
        pPlayer->ForEachActiveEffect(addActiveRadiationEffectsFunc);
    }
}

HUDRadiationModel::~HUDRadiationModel() {
    BSTGlobalEvent::UnregisterSink<EndLoadGameEvent>(this);
    PlayerActiveEffectChanged::UnregisterSink(this);
}

void HUDRadiationModel::UpdateHUDModel() {
    BSAutoLock<BSSpinLock> lock(RadiationDamageArrayLock);

    UI_DEBUG_CALCULATION(hasInstantDamage, [&]() { return !IngestionDamageA.QEmpty(); });
    UI_DEBUG_CALCULATION(instantDamageValue, [&]() { return CalculateIngestionDamage(); });

    // The Pipboy covers the widget, unless it is that of a power armor.
    UI_DEBUG_CALCULATION(suppressShowingEnvironmentalDamage, [&]() {
        return PipboyManager::QInstance().QPipboyActive() && !PowerArmor::QActorInPowerArmor(*pPlayer);
    });
    UI_DEBUG_CALCULATION(hasEnvironmentalRadiation, [&]() { return !EnvironmentalDamageA.QEmpty(); });
    UI_DEBUG_CALCULATION(showEnvironmentalDamage, [&]() { return hasEnvironmentalRadiation() && !suppressShowingEnvironmentalDamage(); });
    UI_DEBUG_CALCULATION(numEnvironmentalSources, [&]() { return showEnvironmentalDamage() ? EnvironmentalDamageA.QSize() : 0; });
    UI_DEBUG_CALCULATION(environmentalDamage, [&]() { return CalculateEnvironmentalDamage(); });

    ConditionalSetValue(EnvironmentalRadiationSourceCount, numEnvironmentalSources(), SET_VALUE_IF_DIFFERENT);

    if (showEnvironmentalDamage())
        RadWarningDisplayTimer.StartCountdownMS(uRadWarningDisplayTimeMS.UInt());

    UI_DEBUG_CALCULATION(showRadiationWarning, [&]() { return hasInstantDamage() || showEnvironmentalDamage(); });
    if (showRadiationWarning()) {
        auto getRadDisplayAmount = [&]() -> float {
            float retVal = 0.0f;
            if (hasInstantDamage())
                retVal += instantDamageValue();
            if (showEnvironmentalDamage())
                retVal += environmentalDamage();
            return retVal;
        };
        UI_DEBUG_CALCULATION(nextPerFrameRadsDosage, [&]() { return getRadDisplayAmount(); });
        ConditionalSetValue(PerFrameRadsDosage, nextPerFrameRadsDosage(), SET_VALUE_IF_DIFFERENT);
    } else if (!RadWarningDisplayTimer.QIsActiveAndCountingDown()) {
        ConditionalClearValue(PerFrameRadsDosage, CLEAR_VALUE_IF_HAS_VALUE);
    }

    UI_DEBUG_CALCULATION(nextPlayerRadsPercentOfLethal, [&]() { return nsStatsMenuUtils::CalculateRadiationDamagePercentOfLethal(); });
    ConditionalSetValue(CurrentPlayerRadsPercent, nextPlayerRadsPercentOfLethal(), SET_VALUE_IF_DIFFERENT);

    if (IngestionRadiationTimer.QIsActiveAndCountdownComplete()) {
        IngestionDamageA.Clear(true);
        IngestionRadiationTimer.DeactivateTimer();
    }

    UpdateRadsSound();

    LogRadiationSources();

    SendDebugLogEvent();
}

float HUDRadiationModel::CalculateIngestionDamage() {
    BSAutoLock<BSSpinLock> autoLock(RadiationDamageArrayLock);
    float instantDamage = 0.0f;
    for (const PlayerRadiationDamageData &data : IngestionDamageA)
        instantDamage += data.GetDamageAmount();
    return instantDamage;
}

float HUDRadiationModel::CalculateEnvironmentalDamage() {
    BSAutoLock<BSSpinLock> autoLock(RadiationDamageArrayLock);
    float environmentalDamage = 0.0f;
    auto accumulateDamageAndRemoveInactive = [&](const PlayerRadiationDamageData &arData, bool &abRemove) {
        const float damageAmount = arData.GetDamageAmount();
        abRemove = !arData.spEffect->IsActive() || damageAmount <= 0.0f;
        if (!abRemove)
            environmentalDamage += damageAmount;
        return BSContainer::Continue;
    };
    EnvironmentalDamageA.ConditionalRemove(accumulateDamageAndRemoveInactive, true);
    if (PowerArmor::QActorInPowerArmor(*pPlayer))
        environmentalDamage *= fPowerArmorEnvironmentalRadsMultiplier.Float();
    return environmentalDamage;
}

void HUDRadiationModel::LogRadiationSources() {
#ifdef BETAVERSION
    BSAutoLock<BSSpinLock> autoLock(RadiationDamageArrayLock);
    auto logDamageData = [this](const PlayerRadiationDamageData &arData) {
        BSStaticStringT<384> logstring;
        auto valstring = nsUIDebug::ConstructDebugStringMaker(arData);
        logstring.SPrintF("   %s", valstring.QString());
        LogStringsArena.Add(std::move(logstring));
    };

    BSStaticStringT<384> logstring;
    logstring.SPrintF("EnvironmentalDamageA.QSize() == [%u]:", EnvironmentalDamageA.QSize());
    LogStringsArena.Add(logstring);
    for (const PlayerRadiationDamageData &data : EnvironmentalDamageA)
        logDamageData(data);

    const unsigned __int64 timeLeft = IngestionRadiationTimer.QIsActiveAndCountingDown() ? IngestionRadiationTimer.GetTimeLeft() : 0;
    logstring.SPrintF("IngestionRadiationTimer [%llu] milliseconds", timeLeft);
    LogStringsArena.Add(logstring);

    logstring.SPrintF("IngestionDamageA.QSize() == [%u]:", IngestionDamageA.QSize());
    LogStringsArena.Add(logstring);
    for (const PlayerRadiationDamageData &data : IngestionDamageA)
        logDamageData(data);

    logstring.SPrintF("CurrentSoundTier = %u", CurrSoundTier);
    LogStringsArena.Add(logstring);
    logstring.SPrintF("CurrentSoundString = %s", CurrentRadiationSoundString.QString());
    LogStringsArena.Add(logstring);
    logstring.SPrintF("RadsSoundTimer Time Active = %s", RadsSoundTimer.QIsActive() ? "true" : "false");
    LogStringsArena.Add(logstring);
    logstring.SPrintF("RadsSoundTimer Time Left MS = %llu", RadsSoundTimer.GetTimeLeft());
    LogStringsArena.Add(logstring);
#endif
}

BSEventNotifyControl HUDRadiationModel::ProcessEvent(const PlayerActiveEffectChanged::Event &arEvent,
                                                     BSTEventSource<PlayerActiveEffectChanged::Event> *) {
    PlayerRadiationDamageData damageData(arEvent.spEffect);
    if (damageData.IsRadsEffect()) {
        switch (arEvent.eStatus) {
        case PlayerActiveEffectChanged::ADDED:
            if (damageData.IsActive())
                AddActiveEffect(damageData);
            break;
        case PlayerActiveEffectChanged::REMOVED:
            if (damageData.IsActive())
                RemoveActiveEffect(damageData);
            break;
        case PlayerActiveEffectChanged::ACTIVE_STATUS_CHANGED:
            if (damageData.IsActive())
                AddActiveEffect(damageData);
            else
                RemoveActiveEffect(damageData);
            break;
        }
    }
    return Continue;
}

BSEventNotifyControl HUDRadiationModel::ProcessEvent(const EndLoadGameEvent &arEndLoadGameEvent,
                                                     BSTEventSource<EndLoadGameEvent> *apTEventSource) {
    AcquireActiveRadiationEffects();
    return Continue;
}

void HUDRadiationModel::AddActiveEffect(const PlayerRadiationDamageData &arDamageData) {
    BSAutoLock<BSSpinLock> autoLock(RadiationDamageArrayLock);
    if (arDamageData.IsIngestionDamage()) {
        if (!bAccumulateInstantDamage.Bool())
            IngestionDamageA.Clear(true);
        IngestionDamageA.Add(arDamageData);
        IngestionRadiationTimer.StartCountdownMS(uInstantRadiationDisplayDurationMS.UInt());
    } else {
        const unsigned int index = Find(EnvironmentalDamageA, arDamageData);
        if (index == 0xFFFFFFFF)
            EnvironmentalDamageA.Add(arDamageData);
    }
}

void HUDRadiationModel::RemoveActiveEffect(const PlayerRadiationDamageData &arDamageData) {
    BSAutoLock<BSSpinLock> autoLock(RadiationDamageArrayLock);
    const unsigned int index = Find(EnvironmentalDamageA, arDamageData);
    if (index != 0xFFFFFFFF)
        EnvironmentalDamageA.RemoveFast(index, 1);
}

unsigned int HUDRadiationModel::GetTierForRads() const {
    unsigned int tier = 0;
    if (PerFrameRadsDosage.QHasValue()) {
        const float curRads = PerFrameRadsDosage.QValue();
        tier = FindFirstGreaterEqualSorted(RadSoundTierThresholds, curRads);
        tier = tier == 0xFFFFFFFF ? RadSoundTierThresholds.QSize() + 1 : tier + 1;
    }
    return tier;
}

void HUDRadiationModel::GenerateCurrentSoundString() {
    CurrentRadiationSoundString.SPrintF("UIPipboyRadiation%cSD", static_cast<char>('A' + CurrSoundTier - 1));
}

void HUDRadiationModel::UpdateRadsSound() {
    unsigned int soundTier = GetTierForRads();
    if (soundTier != CurrSoundTier) {
        RadsSoundHndl.FadeOutAndRelease(uRadRadiationSoundFadeMS.UInt());
        if (!soundTier)
            RadsSoundTimer.DeactivateTimer();
    }
    if (soundTier != CurrSoundTier || RadsSoundTimer.QIsActiveAndCountdownComplete()) {
        CurrSoundTier = soundTier;
        if (soundTier && !RadsSoundHndl.IsPaused()) {
            CurrentRadiationSoundString.SPrintF("UIPipboyRadiation%cSD", static_cast<int>(static_cast<char>(65 + CurrSoundTier - 1)));
            BSAudioManager::QInstance().GetSoundHandleByName(RadsSoundHndl, CurrentRadiationSoundString.QString(), 0.0f, 16, 0);
            RadsSoundHndl.Play();
            RadsSoundTimer.StartCountdownMS(static_cast<int>(uRadiationSoundDurationMS.UInt()));
        }
    }
}

void HUDRadiationModel::InitializeRadSoundTierThreshholds() {
    const char *ptoParse = sRadSoundTierThresholds.String();
    if (ptoParse) {
        const unsigned __int64 bufSize = BSstrlen(ptoParse) + 1;
        if (bufSize > 1) {
            MemoryManager::AutoScrapBuffer buf(bufSize, 8);
            char *ptokenizedLine = static_cast<char *>(buf.QPtr());
            BSstrcpy(ptokenizedLine, bufSize, ptoParse);
            char *ptokContext = nullptr;
            char *pcurToken = BSstrtok(ptokenizedLine, ",", &ptokContext);
            while (pcurToken && RadSoundTierThresholds.QSize() < MaxNumSoundTiersSC) {
                char *pstopChar = nullptr;
                const float fvalue = static_cast<float>(BSstrtod(pcurToken, &pstopChar));
                if (fvalue <= 0.0f && pcurToken == pstopChar)
                    break;
                RadSoundTierThresholds.Add(fvalue);
                pcurToken = BSstrtok(nullptr, ",", &ptokContext);
            }
            QuickSort(RadSoundTierThresholds);
        }
    }
}
