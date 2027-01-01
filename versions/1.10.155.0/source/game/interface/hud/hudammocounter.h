#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/uidebug.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/hudtypes.h"
#include "shared/misc/enums.h"
#ifdef BETAVERSION
class HUDAmmoCountOverlay;
#endif

class PlayerAmmoCountEvent;
class PlayerCrosshairModeEvent;
class PlayerSetWeaponStateEvent;
class PlayerWeaponReloadEvent;
struct HUDExplosiveAmmoCounterData;
template <class T> class BSTEventSource;
namespace Scaleform { namespace GFx { class Value; }}

#ifdef BETAVERSION
class HUDAmmoCounter : public HUDComponentBase, public nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay> > {
#else
class HUDAmmoCounter : public HUDComponentBase, public nsUIDebug::UIDebugLogger_NoOp {
#endif
public:
    HUDAmmoCounter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
protected:
    virtual void UpdateDisplayObject();
    BSGFxDisplayObject ClipCount_tf;
    BSGFxDisplayObject ReserveCount_tf;
    BSTOptional<unsigned int> CurrentClipCount;
    BSTOptional<unsigned int> CurrentReserveCount;
    BSTOptional<CrosshairMode> CurrentCrosshairMode;
    BSTOptional<WEAPON_STATE> CurrentWeaponState;
    BSTValueEventSink<PlayerAmmoCountEvent> NextAmmoCount;
    BSTValueEventSink<PlayerWeaponReloadEvent> PlayerReloadedEvent;
    BSTValueEventSink<PlayerCrosshairModeEvent> CrosshairModeEvent;
    BSTValueEventSink<PlayerSetWeaponStateEvent> WeaponStateEvent;
};

class HUDExplosiveAmmoCounter : public HUDComponentBase, public BSTEventSink<HUDExplosiveAmmoCounterData> {
public:
    HUDExplosiveAmmoCounter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
    virtual ~HUDExplosiveAmmoCounter();
protected:
    virtual void UpdateDisplayObject();
    virtual BSEventNotifyControl ProcessEvent(const HUDExplosiveAmmoCounterData &, BSTEventSource<HUDExplosiveAmmoCounterData> *);
    unsigned int ExplosiveCount;
    ExplosiveAmmoType ExplosiveType;
    bool ShowCount;
    BSGFxDisplayObject AvailableCount_tf;
    BSGFxDisplayObject TypeIcon_mc;
};
