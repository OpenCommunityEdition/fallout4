#pragma once
#include "game/interface/menus/pipboysubmenu.h"

class PipboyRadioController;
namespace Scaleform { namespace GFx { class Value; }}

class PipboyRadioMenu : public PipboySubMenu {
public:
    PipboyRadioMenu(Scaleform::GFx::Value & arDataObj, Scaleform::GFx::Value & arMenuObj);
    virtual void UpdateData();
    void ToggleRadioMode();
    bool QRadioModeOn() const;
protected:
    PipboyRadioController & QRadioController() const;
    bool bRadioModeOn;  // 0x18
};
