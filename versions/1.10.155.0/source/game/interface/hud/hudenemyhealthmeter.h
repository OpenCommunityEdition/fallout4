#pragma once
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmeterbase.h"

class HUDEnemyHealthDisplayEvent;
namespace Scaleform { namespace GFx { class Value; }}

class HUDEnemyHealthMeter : public HUDMeter {
public:
    HUDEnemyHealthMeter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
private:
    virtual void UpdateDisplayObject();
    BSTValueEventSink<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;
    BSGFxShaderFXTarget LegendaryIcon_mc;
    BSGFxShaderFXTarget SkullIcon_mc;
    float LegendaryWidth;
    float SkullWidth;
};
