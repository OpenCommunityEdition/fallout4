#include "bscore/bscoremath.inl"
#include "bscore/bsstring.h"
#include "bscore/bstglobalevent.h"
#include "bsmain/xinisetting.h"
#include "game/debug/overlay/hudmenuoverlay.h"
#include "game/interface/hud/hudammocounter.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/hudtypes.h"
#include "scaleform/gfx/gfx_player.h"

extern SettingT<INISettingCollection> uAmmoCounterFadeTimeMS;

SettingT<INISettingCollection> uAmmoCounterFadeTimeMS("uAmmoCounterFadeTimeMS:Interface", 10000u);

HUDAmmoCounter::HUDAmmoCounter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QAmmoTextModesA()), ClipCount_tf(GetMember("ClipCount_tf")),
      ReserveCount_tf(GetMember("ReserveCount_tf")) {
    DisableWidgetDisplay();
    ClipCount_tf.SetText(" ");
    ReserveCount_tf.SetText(" ");
}

void HUDAmmoCounter::UpdateDisplayObject() {
    UI_DEBUG_CALCULATION(ammoEvent, [&]() { return NextAmmoCount.CopyEventData(CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG); });
    UI_DEBUG_CALCULATION(ammoEventReceived, [&]() { return ammoEvent().QEventReceived(); });
    UI_DEBUG_CALCULATION(hasAmmoValue, [&]() { return ammoEvent().QHasValue(); });
    UI_DEBUG_CALCULATION(ammoCountStruct, [&]() { return ammoEvent().QValue(); });
    UI_DEBUG_CALCULATION(clipAmmo, [&]() { return ammoCountStruct().ClipAmmo; });
    UI_DEBUG_CALCULATION(reserveAmmo, [&]() { return ammoCountStruct().ReserveAmmo; });
    UI_DEBUG_CALCULATION(playerOutOfAmmo, [&]() { return hasAmmoValue() && clipAmmo() == 0 && reserveAmmo() == 0; });
    UI_DEBUG_CALCULATION(limitedClipAmmo, [&]() { return BSLimit(clipAmmo(), 0u, 999u); });
    UI_DEBUG_CALCULATION(limitedReserveAmmo, [&]() { return BSLimit(reserveAmmo(), 0u, 999u); });

    UI_DEBUG_CALCULATION(weaponReloaded, [&]() {
        return PlayerReloadedEvent.CopyEventData(CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG).QEventReceived();
    });

    UI_DEBUG_CALCULATION(weaponStateEvent, [&]() { return WeaponStateEvent.CopyEventData(CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG); });
    UI_DEBUG_CALCULATION(hasWeaponState, [&]() { return weaponStateEvent().QHasValue(); });
    UI_DEBUG_CALCULATION(weaponState, [&]() { return weaponStateEvent().QValue(); });

    UI_DEBUG_CALCULATION(crosshairEvent, [&]() { return CrosshairModeEvent.CopyEventData(CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG); });
    UI_DEBUG_CALCULATION(hasCrosshairMode, [&]() { return crosshairEvent().QHasValue(); });
    UI_DEBUG_CALCULATION(nextCrosshairMode, [&]() { return crosshairEvent().QValue(); });

    // These also store the new value.
    UI_DEBUG_CALCULATION(clipCountChanged, [&]() { return hasAmmoValue() && CurrentClipCount.SetValueIfDifferent(limitedClipAmmo()); });
    clipCountChanged();
    UI_DEBUG_CALCULATION(totalCountChanged, [&]() { return hasAmmoValue() && CurrentReserveCount.SetValueIfDifferent(limitedReserveAmmo()); });
    totalCountChanged();
    UI_DEBUG_CALCULATION(weaponStateChanged, [&]() { return hasWeaponState() && CurrentWeaponState.SetValueIfDifferent(weaponState()); });
    weaponStateChanged();
    UI_DEBUG_CALCULATION(crosshairModeChanged, [&]() { return hasCrosshairMode() && CurrentCrosshairMode.SetValueIfDifferent(nextCrosshairMode()); });
    crosshairModeChanged();

    UI_DEBUG_CALCULATION(hasWeaponReticle, [&]() { return CurrentCrosshairMode.QHasValue() && IsWeaponReticle(CurrentCrosshairMode.QValue()); });
    UI_DEBUG_CALCULATION(nextIsWeaponReticle, [&]() { return IsWeaponReticle(nextCrosshairMode()); });
    UI_DEBUG_CALCULATION(weaponReticleStateChanged, [&]() {
        return (!CurrentCrosshairMode.QHasValue() || hasWeaponReticle()) && crosshairModeChanged() && nextIsWeaponReticle();
    });

    // Without a gun in hand there is no ammunition to show.
    UI_DEBUG_CALCULATION(suppressAmmoCounter, [&]() {
        return !hasAmmoValue() || !hasCrosshairMode() || !hasWeaponState() || weaponState() == WEAPON_SHEATHING ||
               !CurrentCrosshairMode.QHasValue() || CurrentCrosshairMode.QValue() == CrosshairMode::INVALID ||
               CurrentCrosshairMode.QValue() == CrosshairMode::HOLSTERED || CurrentCrosshairMode.QValue() == CrosshairMode::MELEE ||
               CurrentCrosshairMode.QValue() == CrosshairMode::HAND_TO_HAND;
    });
    UI_DEBUG_CALCULATION(refreshTimer, [&]() {
        return !suppressAmmoCounter() && (ammoEventReceived() || weaponReloaded() || weaponStateChanged() || weaponReticleStateChanged() ||
                                          playerOutOfAmmo() || clipCountChanged() || totalCountChanged());
    });
    UI_DEBUG_CALCULATION(disableWidget, [&]() { return suppressAmmoCounter() && IsWidgetDisplayEnabled(); });

    if (disableWidget())
        DisableWidgetDisplay();

    if (refreshTimer())
        EnableWidgetDisplayMS(uAmmoCounterFadeTimeMS.UInt());

    if (clipCountChanged()) {
        BSStaticStringT<64> clipText;
        clipText.SPrintF("%03u", CurrentClipCount.QValue());
        ClipCount_tf.SetText(clipText);
    }

    if (totalCountChanged()) {
        BSStaticStringT<64> reserveText;
        reserveText.SPrintF("%03u", CurrentReserveCount.QValue());
        ReserveCount_tf.SetText(reserveText);
    }

    HUDComponentBase::UpdateDisplayObject();

    SendDebugLogEvent();
}

HUDExplosiveAmmoCounter::HUDExplosiveAmmoCounter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QExplosiveAmmoTextModesA()), ExplosiveCount(0xFFFFFFFF),
      ExplosiveType(ExplosiveAmmoType::GRENADE), ShowCount(false), AvailableCount_tf(GetMember("AvailableCount_tf")),
      TypeIcon_mc(GetMember("TypeIcon_mc")) {
    BSTGlobalEvent::RegisterSink<HUDExplosiveAmmoCounterData>(this);
}

HUDExplosiveAmmoCounter::~HUDExplosiveAmmoCounter() {
    BSTGlobalEvent::UnregisterSink<HUDExplosiveAmmoCounterData>(this);
}

void HUDExplosiveAmmoCounter::UpdateDisplayObject() {
    if (ShowCount) {
        BSStaticStringT<64> availableText;
        unsigned int count = ExplosiveCount;
        BSClamp(count, 0u, 99u);
        availableText.SPrintF("%u", count);
        AvailableCount_tf.SetText(availableText);

        TypeIcon_mc.GotoAndStopI(static_cast<unsigned int>(ExplosiveType));

        EnableWidgetDisplayMS(uAmmoCounterFadeTimeMS.UInt());

        ShowCount = false;
    }

    HUDComponentBase::UpdateDisplayObject();
}

BSEventNotifyControl HUDExplosiveAmmoCounter::ProcessEvent(const HUDExplosiveAmmoCounterData &arEvent,
                                                           BSTEventSource<HUDExplosiveAmmoCounterData> *) {
    ExplosiveCount = arEvent.Count;
    ExplosiveType = arEvent.Type;
    ShowCount = true;
    return Continue;
}
