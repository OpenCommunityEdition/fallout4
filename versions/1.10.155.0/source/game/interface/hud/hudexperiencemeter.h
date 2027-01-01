#pragma once
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudnotificationevents.h"

class ExperienceMeterDisplayEvent;
namespace Scaleform { namespace GFx { class Value; }}

class HUDExperienceMeter : public HUDComponentBase {
public:
    HUDExperienceMeter(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
    virtual ~HUDExperienceMeter();
private:
    virtual void UpdateDisplayObject();
    BSGFxShaderFXTarget XPLabel;  // 0xf8
    BSGFxShaderFXTarget XPBar;  // 0x1a8
    BSGFxShaderFXTarget LevelUpText;  // 0x258
    BSGFxShaderFXTarget NumberText;  // 0x308
    BSTValueEventSink<ExperienceMeterDisplayEvent> ExperienceDisplayData;  // 0x3b8
    bool ShowingSyncedXP;  // 0x3e0
};
