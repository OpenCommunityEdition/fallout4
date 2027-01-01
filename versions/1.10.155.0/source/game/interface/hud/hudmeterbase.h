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
    HUDMeterBase(const Scaleform::GFx::Value &arFlashObject, const char *apMemberPath, const HUDModeInitParams &arHUDModeParams);
protected:
    void SetMeterPercent(float afPercent);
    void SetBackgroundPercent(float afPercent);
    void SetLabel(const char *apLabel, bool aUpperCase);
    void SetMeterFlashing(bool abFlashing);
    void SetMeterGhostPercent(float);
    BSGFxShaderFXTarget DisplayText;
    BSGFxShaderFXTarget BarMC;
    BSGFxShaderFXTarget BracketMC;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > OptionalBarMC;
    BSTOptional<BSFixedStringCS> CurrentLabelText;
};

class HUDMeter : public HUDMeterBase {
public:
    virtual void SetPercent(bool abForce);
    virtual void SetForceVisible(bool abForceVisible) { bForceVisible = abForceVisible; }
    virtual float CalculatePercent();
    HUDMeter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName, const HUDModeInitParams &arInitParams);
    void SetDisplayTime(unsigned int auiTime) { uiDisplayTime = auiTime; }
protected:
    virtual void UpdateDisplayObject();
    virtual bool ProcessHUDMessage(const HUDDataBase &arHUDDataBase);
    float fOldPercent;
    unsigned int uiDisplayTime;
    HUDMeterType eHUDMeterType;
    bool bForceVisible;
};
