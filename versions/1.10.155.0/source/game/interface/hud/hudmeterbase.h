#pragma once
#include <memory>
#include "bscore/bstoptional.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudcomponentbase.h"

class BSFixedStringCS;
class HUDDataBase;
struct HUDModeInitParams;
namespace Scaleform { namespace GFx { class Value; }}

class HUDMeterBase : public HUDComponentBase {
public:
    HUDMeterBase(const Scaleform::GFx::Value & arFlashObject, const char * apMemberPath, const HUDModeInitParams & arHUDModeParams);
protected:
    void SetMeterPercent(float afPercent);
    void SetBackgroundPercent(float afPercent);
    void SetLabel(const char * apLabel, bool aUpperCase);
    void SetMeterFlashing(bool abFlashing);
    void SetMeterGhostPercent(float);
    BSGFxShaderFXTarget DisplayText;  // 0xf8
    BSGFxShaderFXTarget BarMC;  // 0x1a8
    BSGFxShaderFXTarget BracketMC;  // 0x258
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > OptionalBarMC;  // 0x308
    BSTOptional<BSFixedStringCS> CurrentLabelText;  // 0x310
};

class HUDMeter : public HUDMeterBase {
public:
    virtual void SetPercent(bool abForce);
    virtual void SetForceVisible(bool abForceVisible);
    virtual float CalculatePercent();
    HUDMeter(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName, const HUDModeInitParams & arInitParams);
    void SetDisplayTime(unsigned int auiTime);
protected:
    virtual void UpdateDisplayObject();
    virtual bool ProcessHUDMessage(const HUDDataBase & arHUDDataBase);
    float fOldPercent;  // 0x320
    unsigned int uiDisplayTime;  // 0x324
    HUDMeterType eHUDMeterType;  // 0x328
    bool bForceVisible;  // 0x32c
};
