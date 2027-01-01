#pragma once
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudactorvaluemeterbase.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudradiationmodel.h"

class ShowingWideSubtitleEvent;
struct CurrentRadsPercentOfLethal;
namespace Scaleform { namespace GFx { class Value; }}

class HUDPlayerHealthMeter : public HUDActorValueMeterBase {
public:
    HUDPlayerHealthMeter(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
private:
    virtual void UpdateDisplayObject();
    virtual void SetColor();
    virtual bool CanBeVisible() const;
    virtual void SetPercent(bool abForce);
    void UpdateRadsBar();
    BSGFxShaderFXTarget RadsBar_mc;  // 0x408
    BSTValueEventSink<ShowingWideSubtitleEvent> ShowingWideSubtitle;  // 0x4b8
    BSTValueEventSink<CurrentRadsPercentOfLethal> RadsPercentOfLethal;  // 0x4d0
};
