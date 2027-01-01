#pragma once
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

class PlayerCrosshairModeEvent;
struct HUDRolloverIsCrime;
namespace Scaleform { namespace GFx { class Value; }}

class HUDCrosshair : public HUDComponentBase {
public:
    class FXCrosshairBase : public BSGFxShaderFXTarget {
    public:
        class FXCrosshairTicks : public BSGFxShaderFXTarget {
        public:
            FXCrosshairTicks(const Scaleform::GFx::Value & arValue);
        private:
            BSGFxShaderFXTarget Tick_Up_mc;  // 0xb0
            BSGFxShaderFXTarget Tick_Down_mc;  // 0x160
            BSGFxShaderFXTarget Tick_Left_mc;  // 0x210
            BSGFxShaderFXTarget Tick_Right_mc;  // 0x2c0
        };
        FXCrosshairBase(const Scaleform::GFx::Value & arValue);
    private:
        HUDCrosshair::FXCrosshairBase::FXCrosshairTicks CrosshairTicks_mc;  // 0xb0
        BSGFxShaderFXTarget CrosshairClips_mc;  // 0x420
    };
    HUDCrosshair(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
    virtual ~HUDCrosshair();
private:
    virtual void UpdateDisplayObject();
    void UpdateCrosshairColor();
    void UpdateCrosshairAlpha();
    void UpdateReticleState();
    void UpdateSpreadReticleRadius();
    void SetMenuVisibleRect(const NiPoint2 & arTopLeft, const NiPoint2 & arBottomRight);
    void SetExtents(float afMaxRadius, float afMinRadius);
    void SetRadius(float afConeRadius);
    float ConvertScreenToMenuPixels(float afScreenPixelCoord);
    HUDCrosshair::FXCrosshairBase CrosshairBase_mc;  // 0xf8
    BSTValueEventSink<PlayerCrosshairModeEvent> CrosshairModeEvent;  // 0x5c8
    BSTValueEventSink<HUDRolloverIsCrime> RolloverIsCrime;  // 0x5e8
    BSFixedStringCS CurrentReticleState;  // 0x600
    NiPoint2 TopLeft;  // 0x608
    NiPoint2 BottomRight;  // 0x610
    float fScreenWidth;  // 0x618
    float fMinRadius;  // 0x61c
    float fMaxRadius;  // 0x620
    float fOldRadius;  // 0x624
    float CrosshairAlphaPercent;  // 0x628
    bool CrosshairSettingEnabled;  // 0x62c
};
