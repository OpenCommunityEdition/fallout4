#pragma once
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"

class HUDTutorialTextEvent;
namespace Scaleform { namespace GFx { class Value; }}

class HUDTutorialText : public HUDComponentBase {
public:
    HUDTutorialText(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
private:
    virtual void UpdateDisplayObject();
    BSTValueEventSink<HUDTutorialTextEvent> TutorialText;  // 0xf8
};
