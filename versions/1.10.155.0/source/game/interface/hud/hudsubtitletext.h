#pragma once
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/subtitlemanager.h"

class HUDSubtitleDisplayEvent;
class ShowingLongSubtitleEvent;
class ShowingWideSubtitleEvent;
namespace Scaleform { namespace GFx { class Value; }}

class HUDSubtitleText : public HUDComponentBase {
public:
    HUDSubtitleText(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
protected:
    virtual void UpdateDisplayObject();
    virtual void SetColor();
    BSGFxShaderFXTarget SpeakerName_tf;
    BSGFxShaderFXTarget SubtitleText_tf;
    BSTValueEventSink<HUDSubtitleDisplayEvent> SubtitleDisplayData;
    BSTValueEventSource<ShowingLongSubtitleEvent> ShowingLongSubtitle;
    BSTValueEventSource<ShowingWideSubtitleEvent> ShowingWideSubtitle;
    const unsigned int OriginalFontSize;
    const float OriginalSubtitleWidth;
    const float OriginalSubtitleHeight;
    const float OriginalSubtitleX;
    bool LongSubtitle;
    bool WideSubtitle;
};
