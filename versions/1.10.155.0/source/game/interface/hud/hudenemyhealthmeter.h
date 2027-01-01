#pragma once
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmeterbase.h"

class HUDEnemyHealthDisplayEvent;
namespace Scaleform { namespace GFx { class Value; }}

class HUDEnemyHealthMeter : public HUDMeter {
public:
    HUDEnemyHealthMeter(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
private:
    virtual void UpdateDisplayObject();
    BSTValueEventSink<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;  // 0x330
    BSGFxShaderFXTarget LegendaryIcon_mc;  // 0x368
    BSGFxShaderFXTarget SkullIcon_mc;  // 0x418
    float LegendaryWidth;  // 0x4c8
    float SkullWidth;  // 0x4cc
};
