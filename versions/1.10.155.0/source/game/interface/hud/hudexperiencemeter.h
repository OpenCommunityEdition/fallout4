#pragma once
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudnotificationevents.h"

class ExperienceMeterDisplayEvent;
namespace Scaleform { namespace GFx { class Value; }}

class HUDExperienceMeter : public HUDComponentBase {
public:
    HUDExperienceMeter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
    virtual ~HUDExperienceMeter();
private:
    virtual void UpdateDisplayObject();
    BSGFxShaderFXTarget XPLabel;
    BSGFxShaderFXTarget XPBar;
    BSGFxShaderFXTarget LevelUpText;
    BSGFxShaderFXTarget NumberText;
    BSTValueEventSink<ExperienceMeterDisplayEvent> ExperienceDisplayData;
    bool ShowingSyncedXP;
};
