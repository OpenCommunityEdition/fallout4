#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboythrottlemanager.h"
#include "game/interface/pipboyworkshopdata.h"

const BSFixedString PipboyWorkshopData::TextKeySC("text");
const BSFixedString PipboyWorkshopData::ValueKeySC("value");
const BSFixedString PipboyWorkshopData::RatingKeySC("rating");
const BSFixedString PipboyWorkshopData::RaiderKeySC("raider");
const BSFixedString PipboyWorkshopData::MapMarkerIDKeySC("mapMarkerID");
const BSFixedString PipboyWorkshopData::WorkshopDataListKeySC("workshopData");
const BSFixedString PipboyWorkshopData::OwnedKeySC("owned");

PipboyWorkshopData::PipboyWorkshopData(PipboyThrottleManager &arThrottleManager, PipboyArray &arWorkshopArray) :
                                       PipboyDataGroup(arThrottleManager, arWorkshopArray), rWorkshopArray(arWorkshopArray) {}
