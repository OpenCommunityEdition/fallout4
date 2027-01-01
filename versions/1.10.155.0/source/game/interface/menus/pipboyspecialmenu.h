#pragma once
#include "game/interface/menus/pipboysubmenu.h"

namespace Scaleform { namespace GFx { class Value; }}

class PipboySpecialMenu : public PipboySubMenu {
public:
    PipboySpecialMenu(Scaleform::GFx::Value & arDataObj, Scaleform::GFx::Value & arMenuObj);
    virtual void UpdateData();
};
