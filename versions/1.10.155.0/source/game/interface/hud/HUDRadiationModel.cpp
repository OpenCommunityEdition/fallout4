#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstimer.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudradiationmodel.h"
#include "game/interface/pipboymanager.h"
#include "game/magic/activeeffect.h"

extern SettingT<INISettingCollection> uRadRadiationSoundFadeMS;
extern SettingT<INISettingCollection> uRadiationSoundDurationMS;
namespace PlayerActiveEffectChanged { void UnregisterSink(BSTEventSink<PlayerActiveEffectChanged::Event> *apSink); }
extern SettingT<INISettingCollection> uRadWarningDisplayTimeMS;
namespace PowerArmor { bool QActorInPowerArmor(const Actor &arActor); }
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

HUDRadiationModel::~HUDRadiationModel() {
    if (&BSTGlobalEvent::EventSource<EndLoadGameEvent>::QInstance())
        BSTGlobalEvent::EventSource<EndLoadGameEvent>::QInstance().UnregisterSink(this);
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

void HUDRadiationModel::LogRadiationSources() {}

BSEventNotifyControl HUDRadiationModel::ProcessEvent(const EndLoadGameEvent &arEndLoadGameEvent,
                                                     BSTEventSource<EndLoadGameEvent> *apTEventSource) {
    AcquireActiveRadiationEffects();
    return Continue;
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
