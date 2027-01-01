#pragma once
#include "game/interface/menus/pipboysubmenu.h"

namespace Scaleform { namespace GFx { class Value; }}

class PipboyPerksMenu : public PipboySubMenu {
public:
    PipboyPerksMenu(Scaleform::GFx::Value & arDataObj, Scaleform::GFx::Value & arMenuObj);
    virtual void UpdateData();
};
