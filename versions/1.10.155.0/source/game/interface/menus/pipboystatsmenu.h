#pragma once
#include "bsaudio/bssoundhandle.h"
#include "game/interface/menus/pipboysubmenu.h"

namespace Scaleform { namespace GFx { class Value; }}

class PipboyStatsMenu : public PipboySubMenu {
public:
    PipboyStatsMenu(Scaleform::GFx::Value & arDataObj, Scaleform::GFx::Value & arMenuObj);
    virtual void UpdateData();
    void UpdateActiveEffects();
    void UseStimpak();
    void UseRadaway();
    void PlayPerkSound(unsigned int aPerkID);
    void StopPerkSound();
protected:
    BSSoundHandle hPerkSound;  // 0x18
};
