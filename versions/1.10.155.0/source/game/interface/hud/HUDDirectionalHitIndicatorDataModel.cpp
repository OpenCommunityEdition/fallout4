#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "game/interface/hud/huddirectionalhitindicatordatamodel.h"
#include "game/interface/hud/hudmodes.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

SettingT<GameSettingCollection> uDirectionalHitIndicatorLifespan("uDirectionalHitIndicatorLifespan", 1000u);

HUDDirectionalHitIndicatorDataModel::HUDDirectionalHitIndicatorDataModel() : ValidHUDModes(nsHUDModes::QDirectionalHitIndicatorsModesA()) {
    BSTGlobalEvent::RegisterSink<HUDModeEvent>(this);
    TESObjectREFR_Events::RegisterForHit(this);
}

HUDDirectionalHitIndicatorDataModel::~HUDDirectionalHitIndicatorDataModel() {
    if (&BSTGlobalEvent::EventSource<HUDModeEvent>::QInstance())
        BSTGlobalEvent::EventSource<HUDModeEvent>::QInstance().UnregisterSink(this);
    TESObjectREFR_Events::UnregisterForHit(this);
}

BSEventNotifyControl HUDDirectionalHitIndicatorDataModel::ProcessEvent(const HUDModeEvent &arHUDModeEvent,
                                                                       BSTEventSource<HUDModeEvent> *apTEventSource) {
    ValidHUDModes.OnHUDModesChanged(*arHUDModeEvent.pCurrentHUDModes);
    return Continue;
}
