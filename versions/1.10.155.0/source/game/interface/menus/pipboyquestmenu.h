#pragma once
#include "game/interface/menus/pipboysubmenu.h"

namespace Scaleform { namespace GFx { class Value; }}

class PipboyQuestMenu : public PipboySubMenu {
public:
    PipboyQuestMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj);
    virtual void UpdateData();
    void PopulateObjectivesData(Scaleform::GFx::Value &arObjectiveArray, Scaleform::GFx::Value &arSelectedQuest,
                                Scaleform::GFx::Value &arQuestMenu);
    void ToggleQuestActiveStatus(Scaleform::GFx::Value &arSelectedQuest);
};
