#pragma once
#include "game/interface/menus/pipboysubmenu.h"

class BSFixedStringCS;
namespace Scaleform { namespace GFx { class Value; }}

class PipboyWorkshopMenu : public PipboySubMenu {
public:
    PipboyWorkshopMenu(Scaleform::GFx::Value & arDataObj, Scaleform::GFx::Value & arMenuObj);
    virtual void UpdateData();
private:
    static const BSFixedStringCS ScaleformRootObjKeySC;
    static const BSFixedStringCS ScaleformTextKeySC;
    static const BSFixedStringCS ScaleformValueKeySC;
    static const BSFixedStringCS ScaleformSanctuaryInfoListKeySC;
    static const BSFixedStringCS ScaleformRatingKeySC;
    static const BSFixedStringCS ScaleformRaiderKeySC;
    static const BSFixedStringCS ScaleformMapMarkerIDKeySC;
};
