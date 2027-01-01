#pragma once
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"

class DisplayFatigueWarningEvent;
class ShowingWideSubtitleEvent;
namespace Scaleform { namespace GFx { class Value; }}

class HUDFatigueWarning : public HUDComponentBase {
public:
    HUDFatigueWarning(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
private:
    virtual void UpdateDisplayObject();
    virtual bool CanBeVisible() const;
    BSGFxShaderFXTarget FatigueWarning_tf;
    BSGFxShaderFXTarget FatigueHead_mc;
    BSTValueEventSink<DisplayFatigueWarningEvent> ShowFatigueWarning;
    BSTValueEventSink<ShowingWideSubtitleEvent> ShowingWideSubtitle;
};
