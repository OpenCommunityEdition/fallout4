#pragma once
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudmeterbase.h"
#include "scaleform/gfx/gfx_player.h"

class ActorValueInfo;
class HUDDataBase;
struct HUDModeInitParams;
namespace Scaleform { namespace GFx { class Value; }}

class HUDActorValueMeterBase : public HUDMeter {
protected:
    virtual void OnBeginFlashingMeter();
    virtual void OnFinishedFlashingMeter();
    virtual const ActorValueInfo * GetValueInfo() const;
    virtual bool CanPlaySoundEffects() const;
public:
    HUDActorValueMeterBase(const ActorValueInfo & arInfo, const Scaleform::GFx::Value & arFlashObject, const char * apMemberName, const HUDModeInitParams & arInitParams);
    virtual float CalculatePercent();
protected:
    void BeginFlashingMeterBar();
    void onBarFlashedDark(const Scaleform::GFx::FunctionHandler::Params &);
    void onBarFlashedBright(const Scaleform::GFx::FunctionHandler::Params &);
    void onBarFlashingDone(const Scaleform::GFx::FunctionHandler::Params &);
    virtual bool ProcessHUDMessage(const HUDDataBase & arHUDDataBase);
    BSGFxShaderFXTarget MeterBarInternal_mc;  // 0x330
    BSFixedString BarFlashStartSound;  // 0x3e0
    BSFixedString BarFlashedBrightSound;  // 0x3e8
    BSFixedString BarFlashedDarkSound;  // 0x3f0
    const ActorValueInfo * pActorValue;  // 0x3f8
    bool MeterBarFlashing;  // 0x400
};
