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
    HUDFatigueWarning(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
private:
    virtual void UpdateDisplayObject();
    virtual bool CanBeVisible() const;
    BSGFxShaderFXTarget FatigueWarning_tf;  // 0xf8
    BSGFxShaderFXTarget FatigueHead_mc;  // 0x1a8
    BSTValueEventSink<DisplayFatigueWarningEvent> ShowFatigueWarning;  // 0x258
    BSTValueEventSink<ShowingWideSubtitleEvent> ShowingWideSubtitle;  // 0x270
};
