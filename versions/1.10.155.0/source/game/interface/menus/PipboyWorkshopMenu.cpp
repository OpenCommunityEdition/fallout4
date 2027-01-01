#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/pipboysubmenu.h"
#include "game/interface/menus/pipboyworkshopmenu.h"
#include "scaleform/gfx/gfx_player.h"

const BSFixedStringCS PipboyWorkshopMenu::ScaleformRootObjKeySC("WorkshopsList");
const BSFixedStringCS PipboyWorkshopMenu::ScaleformTextKeySC("text");
const BSFixedStringCS PipboyWorkshopMenu::ScaleformValueKeySC("value");
const BSFixedStringCS PipboyWorkshopMenu::ScaleformSanctuaryInfoListKeySC("workshopData");
const BSFixedStringCS PipboyWorkshopMenu::ScaleformRatingKeySC("rating");
const BSFixedStringCS PipboyWorkshopMenu::ScaleformRaiderKeySC("raider");
const BSFixedStringCS PipboyWorkshopMenu::ScaleformMapMarkerIDKeySC("mapMarkerID");

PipboyWorkshopMenu::PipboyWorkshopMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj) : PipboySubMenu(arDataObj,
                                       arMenuObj) {}
