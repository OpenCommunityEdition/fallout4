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

class PlayerAmmoCountEvent;
class PlayerCrosshairModeEvent;
class PlayerSetWeaponStateEvent;
class PlayerWeaponReloadEvent;
struct HUDExplosiveAmmoCounterData;
template <class T> class BSTEventSource;
namespace Scaleform { namespace GFx { class Value; }}

class HUDAmmoCounter : public HUDComponentBase, public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDAmmoCounter(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
protected:
    virtual void UpdateDisplayObject();
    BSGFxDisplayObject ClipCount_tf;  // 0xf8
    BSGFxDisplayObject ReserveCount_tf;  // 0x148
    BSTOptional<unsigned int> CurrentClipCount;  // 0x198
    BSTOptional<unsigned int> CurrentReserveCount;  // 0x1a0
    BSTOptional<CrosshairMode> CurrentCrosshairMode;  // 0x1a8
    BSTOptional<WEAPON_STATE> CurrentWeaponState;  // 0x1b0
    BSTValueEventSink<PlayerAmmoCountEvent> NextAmmoCount;  // 0x1b8
    BSTValueEventSink<PlayerWeaponReloadEvent> PlayerReloadedEvent;  // 0x1d8
    BSTValueEventSink<PlayerCrosshairModeEvent> CrosshairModeEvent;  // 0x1f0
    BSTValueEventSink<PlayerSetWeaponStateEvent> WeaponStateEvent;  // 0x210
};

class HUDExplosiveAmmoCounter : public HUDComponentBase, public BSTEventSink<HUDExplosiveAmmoCounterData> {
public:
    HUDExplosiveAmmoCounter(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
    virtual ~HUDExplosiveAmmoCounter();
protected:
    virtual void UpdateDisplayObject();
    virtual BSEventNotifyControl ProcessEvent(const HUDExplosiveAmmoCounterData &, BSTEventSource<HUDExplosiveAmmoCounterData> *);
    unsigned int ExplosiveCount;  // 0x100
    ExplosiveAmmoType ExplosiveType;  // 0x104
    bool ShowCount;  // 0x108
    BSGFxDisplayObject AvailableCount_tf;  // 0x110
    BSGFxDisplayObject TypeIcon_mc;  // 0x160
};
