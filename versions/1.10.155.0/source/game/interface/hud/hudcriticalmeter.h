#pragma once
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudmeterbase.h"

namespace Scaleform { namespace GFx { class Value; }}

class HUDCriticalMeter : public HUDMeter {
public:
    HUDCriticalMeter(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
    virtual void SetForceVisible(bool abForceVisible);
private:
    virtual float CalculatePercent();
    virtual void SetPercent(bool abForce);
    BSGFxShaderFXTarget CritMeterStars_mc;  // 0x330
};
