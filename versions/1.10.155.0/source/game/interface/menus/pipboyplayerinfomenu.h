#pragma once
#include "game/interface/menus/pipboysubmenu.h"

class BSFixedStringCS;
namespace Scaleform { namespace GFx { class Value; }}

class PipboyPlayerInfoMenu : public PipboySubMenu {
public:
    PipboyPlayerInfoMenu(Scaleform::GFx::Value & arDataObj, Scaleform::GFx::Value & arMenuObj);
    virtual void UpdateData();
private:
    static const BSFixedStringCS ScaleformCurrentHealthKeySC;
    static const BSFixedStringCS ScaleformMaxHealthKeySC;
    static const BSFixedStringCS ScaleformInventoryEncumbranceKeySC;
    static const BSFixedStringCS ScaleformMaxInventoryEncumbranceKeySC;
    static const BSFixedStringCS ScaleformGoldKeySC;
    static const BSFixedStringCS ScaleformPerkPointsKeySC;
    static const BSFixedStringCS ScaleformStaminaKeySC;
    static const BSFixedStringCS ScaleformMaxStaminaKeySC;
    static const BSFixedStringCS ScaleformActionPointKeySC;
    static const BSFixedStringCS ScaleformMaxActionPointKeySC;
    static const BSFixedStringCS ScaleformLevelKeySC;
    static const BSFixedStringCS ScaleformExperienceKeySC;
    static const BSFixedStringCS ScaleformExperiencePercentKeySC;
    static const BSFixedStringCS ScaleformPlayerNameKeySC;
    static const BSFixedStringCS ScaleformDateMonthKeySC;
    static const BSFixedStringCS ScaleformDateDayKeySC;
    static const BSFixedStringCS ScaleformDateYearKeySC;
    static const BSFixedStringCS ScaleformTimeHourKeySC;
    static const BSFixedStringCS ScaleformTotalDamageKeySC;
    static const BSFixedStringCS ScaleformTotalResistKeySC;
    static const BSFixedStringCS ScaleformSlotResistKeySC;
    static const BSFixedStringCS ScaleformTypeKeySC;
    static const BSFixedStringCS ScaleformValueKeySC;
    static const BSFixedStringCS ScaleformCurrentHPGainKeySC;
};
