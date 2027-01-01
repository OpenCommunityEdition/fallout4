#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudammocounter.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/hudtypes.h"

SettingT<INISettingCollection> uAmmoCounterFadeTimeMS("uAmmoCounterFadeTimeMS:Interface", 10000u);

HUDExplosiveAmmoCounter::~HUDExplosiveAmmoCounter() {
    if (&BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>::QInstance())
        BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>::QInstance().UnregisterSink(this);
}

BSEventNotifyControl HUDExplosiveAmmoCounter::ProcessEvent(const HUDExplosiveAmmoCounterData &arHUDExplosiveAmmoCounterData,
                                                           BSTEventSource<HUDExplosiveAmmoCounterData> *apTEventSource) {
    ExplosiveCount = arHUDExplosiveAmmoCounterData.Count;
    ExplosiveAmmoType eType = arHUDExplosiveAmmoCounterData.Type;
    ShowCount = true;
    ExplosiveType = eType;
    return Continue;
}
