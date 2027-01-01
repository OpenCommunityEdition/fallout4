#pragma once
#include "game/interface/menus/pipboysubmenu.h"

class PipboyRadioController;
namespace Scaleform { namespace GFx { class Value; }}

class PipboyRadioMenu : public PipboySubMenu {
public:
    PipboyRadioMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj);
    virtual void UpdateData();
    void ToggleRadioMode();
    bool QRadioModeOn() const { return bRadioModeOn; }
protected:
    PipboyRadioController &QRadioController() const;
    bool bRadioModeOn;
};
