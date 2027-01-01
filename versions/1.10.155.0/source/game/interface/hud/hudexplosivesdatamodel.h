#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmodes.h"

class ExplosiveIndicatorResultEvent;
struct HUDModeEvent;
template <class T> class BSTEventSource;

class HUDExplosivesDataModel : public BSTEventSink<HUDModeEvent> {
public:
    HUDExplosivesDataModel();
    virtual ~HUDExplosivesDataModel();
    void UpdateHUDModel();
private:
    virtual BSEventNotifyControl ProcessEvent(const HUDModeEvent &, BSTEventSource<HUDModeEvent> *);
    BSTValueEventSource<ExplosiveIndicatorResultEvent> CurrentExplosiveIndicators;  // 0x8
    HUDModes ValidHUDModes;  // 0x38
};
