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
    HUDSubtitleText(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
protected:
    virtual void UpdateDisplayObject();
    virtual void SetColor();
    BSGFxShaderFXTarget SpeakerName_tf;  // 0xf8
    BSGFxShaderFXTarget SubtitleText_tf;  // 0x1a8
    BSTValueEventSink<HUDSubtitleDisplayEvent> SubtitleDisplayData;  // 0x258
    BSTValueEventSource<ShowingLongSubtitleEvent> ShowingLongSubtitle;  // 0x288
    BSTValueEventSource<ShowingWideSubtitleEvent> ShowingWideSubtitle;  // 0x2a0
    const unsigned int OriginalFontSize;  // 0x2b8
    const float OriginalSubtitleWidth;  // 0x2bc
    const float OriginalSubtitleHeight;  // 0x2c0
    const float OriginalSubtitleX;  // 0x2c4
    bool LongSubtitle;  // 0x2c8
    bool WideSubtitle;  // 0x2c9
};
