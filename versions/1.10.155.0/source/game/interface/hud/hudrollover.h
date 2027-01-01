#pragma once
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/components/buttonhintbar.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/menus/buttonbarmenu.h"

class ControlsRemappedEvent;
class HUDRolloverStateEvent;
class MultiActivateUseRolloverEvent;
class ShowRolloverParameters;
struct HUDRolloverIsCrime;
namespace Scaleform { namespace GFx { class Value; }}

class HUDRollover : public HUDComponentBase {
public:
    HUDRollover(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
private:
    virtual void UpdateDisplayObject();
    void ShowRollover(const ShowRolloverParameters & arRolloverParams);
    void HideRollover();
    void ShowActivateButton(const char * apText);
    void SetActivateButtonEnabled(bool aEnabled);
    void ShowSecondaryButton(const char * apText);
    void SetSecondaryButtonEnabled(bool aEnabled);
    void SetLegendaryIconVisible(bool abVisible);
    void SetTaggedForSearchIconVisible(bool abVisible);
    void HideActivateButton();
    void HideSecondaryButton();
    void ShowRolloverNoun(const char * apText);
    void HideRolloverNoun();
    void RefreshRolloverIconsFromMappings();
    BSGFxShaderFXTarget RolloverName_tf;  // 0xf8
    ButtonHintBar ButtonHintbar_mc;  // 0x1a8
    BSGFxShaderFXTarget LegendaryIcon_mc;  // 0x280
    BSGFxShaderFXTarget TaggedForSearchIcon_mc;  // 0x330
    ButtonHintData ActivateButton;  // 0x3e0
    ButtonHintData SecondaryButton;  // 0x478
    BSTValueEventSink<HUDRolloverStateEvent> CurrentRolloverState;  // 0x510
    BSTValueEventSink<HUDRolloverIsCrime> RolloverIsCrime;  // 0x558
    BSTValueEventSink<ControlsRemappedEvent> ControllerRemappedEvent;  // 0x570
    BSTValueEventSink<MultiActivateUseRolloverEvent> MultiActivateUseRollover;  // 0x588
};
