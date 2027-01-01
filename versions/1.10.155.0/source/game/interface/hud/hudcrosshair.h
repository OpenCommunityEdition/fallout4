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
            FXCrosshairTicks(const Scaleform::GFx::Value &arValue)
                : BSGFxShaderFXTarget(arValue), Tick_Up_mc(GetMember("Up")), Tick_Down_mc(GetMember("Down")),
                  Tick_Left_mc(GetMember("Left")), Tick_Right_mc(GetMember("Right")) {
                ShaderFXObjectsA.Add(&Tick_Up_mc);
                ShaderFXObjectsA.Add(&Tick_Down_mc);
                ShaderFXObjectsA.Add(&Tick_Left_mc);
                ShaderFXObjectsA.Add(&Tick_Right_mc);
            }

        private:
            BSGFxShaderFXTarget Tick_Up_mc;
            BSGFxShaderFXTarget Tick_Down_mc;
            BSGFxShaderFXTarget Tick_Left_mc;
            BSGFxShaderFXTarget Tick_Right_mc;
        };

        FXCrosshairBase(const Scaleform::GFx::Value &arValue)
            : BSGFxShaderFXTarget(arValue), CrosshairTicks_mc(GetMember("CrosshairTicks_mc")),
              CrosshairClips_mc(GetMember("CrosshairClips_mc")) {
            ShaderFXObjectsA.Add(&CrosshairTicks_mc);
            ShaderFXObjectsA.Add(&CrosshairClips_mc);
        }

    private:
        HUDCrosshair::FXCrosshairBase::FXCrosshairTicks CrosshairTicks_mc;
        BSGFxShaderFXTarget CrosshairClips_mc;
    };
    HUDCrosshair(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
    virtual ~HUDCrosshair() {}
private:
    virtual void UpdateDisplayObject();
    void UpdateCrosshairColor();
    void UpdateCrosshairAlpha();
    void UpdateReticleState();
    void UpdateSpreadReticleRadius();
    void SetMenuVisibleRect(const NiPoint2 &arTopLeft, const NiPoint2 &arBottomRight);
    void SetExtents(float afMaxRadius, float afMinRadius);
    void SetRadius(float afConeRadius);
    float ConvertScreenToMenuPixels(float afScreenPixelCoord);
    HUDCrosshair::FXCrosshairBase CrosshairBase_mc;
    BSTValueEventSink<PlayerCrosshairModeEvent> CrosshairModeEvent;
    BSTValueEventSink<HUDRolloverIsCrime> RolloverIsCrime;
    BSFixedStringCS CurrentReticleState;
    NiPoint2 TopLeft;
    NiPoint2 BottomRight;
    float fScreenWidth;
    float fMinRadius;
    float fMaxRadius;
    float fOldRadius;
    float CrosshairAlphaPercent;
    bool CrosshairSettingEnabled;
};
