#pragma once
#include "game/interface/menus/pipboysubmenu.h"

namespace Scaleform { namespace GFx { class Value; }}

class PipboyLogMenu : public PipboySubMenu {
public:
    PipboyLogMenu(Scaleform::GFx::Value & arDataObj, Scaleform::GFx::Value & arMenuObj);
    virtual void UpdateData();
};
