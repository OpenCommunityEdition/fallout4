#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/hud/hudactiveeffectsmodel.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/pipboyinventorydata.h"
#include "game/magic/activeeffect.h"

namespace nsPipboyStatsData { bool ShouldStoreEffectData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &, PipboyInventoryData::ITEM_ICON_ID); }
namespace nsHUDActiveEffects { extern SettingT<INIPrefSettingCollection> uHUDActiveEffectWidget; }
namespace PlayerActiveEffectChanged { void UnregisterSink(BSTEventSink<Event> *); }

namespace nsHUDActiveEffects {

unsigned int GetDefaultSetting() {
    return 2;
}

SettingT<INIPrefSettingCollection> uHUDActiveEffectWidget("uHUDActiveEffectWidget:Interface", 2u);

unsigned int ClampSetting(unsigned int aSetting) {
    return aSetting > 2 ? 2 : aSetting;
}

unsigned int GetCurrentSetting() {
    return uHUDActiveEffectWidget.UInt() > 2 ? 2 : uHUDActiveEffectWidget.UInt();
}

}  // namespace nsHUDActiveEffects

bool PlayerActiveEffectData::operator==(const PlayerActiveEffectData &arRHS) const {
    return spEffect == arRHS.spEffect;
}

bool PlayerActiveEffectData::ShouldStore() const {
    return nsPipboyStatsData::ShouldStoreEffectData(spEffect, eEffectID);
}

PipboyInventoryData::ITEM_ICON_ID PlayerActiveEffectData::QItemIconID() const {
    return eEffectID;
}

PlayerActiveEffectIcons::PlayerActiveEffectIcons() {
    pEffectIconA[0] = 0;
    pEffectIconA[1] = 0;
    pEffectIconA[2] = 0;
    pEffectIconA[3] = 0;
}

bool PlayerActiveEffectIcons::operator==(const PlayerActiveEffectIcons &arRHS) const {
    return memcmp(this, &arRHS, 32) == 0;
}

unsigned __int64 PlayerActiveEffectIcons::GetMergedField() const {
    return pEffectIconA[3] | pEffectIconA[2] | pEffectIconA[1] | pEffectIconA[0];
}

bool PlayerActiveEffectIcons::HasIcons() const {
    return (pEffectIconA[3] | pEffectIconA[2] | pEffectIconA[1] | pEffectIconA[0]) != 0;
}

HUDActiveEffectsModel::~HUDActiveEffectsModel() {
    if (&BSTGlobalEvent::EventSource<EndLoadGameEvent>::QInstance())
        BSTGlobalEvent::EventSource<EndLoadGameEvent>::QInstance().UnregisterSink(this);
    PlayerActiveEffectChanged::UnregisterSink(this);
}

BSEventNotifyControl HUDActiveEffectsModel::ProcessEvent(const EndLoadGameEvent &arEndLoadGameEvent,
                                                         BSTEventSource<EndLoadGameEvent> *apTEventSource) {
    PopulateActiveEffects();
    return Continue;
}
