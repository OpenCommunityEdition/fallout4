#include "game/ai/actor.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_extradata.local.h"

SettingT<GameSettingCollection> iCalcLevelAdjustDown("iCalcLevelAdjustDown", 1);
SettingT<GameSettingCollection> iCalcLevelAdjustUp("iCalcLevelAdjustUp", 1);

namespace {

CalculateFirstFreeMarkerFunctor::CalculateFirstFreeMarkerFunctor(TESObjectREFR &arFurnitureRef, const Actor *apActorC, ExtraReservedMarkers *apReservedMarkerExtraData) : pActorC(apActorC), rFurRef(arFurnitureRef), uiMarkerid(0xFFFFFFFF), pReservedMarkerExtraData(apReservedMarkerExtraData) {}

CheckFurnitureInteractingStateFunctor::CheckFurnitureInteractingStateFunctor(TESObjectREFR &arFurnitureRef) : rFurRef(arFurnitureRef), AllActorsReadyAndMarkersFull(true) {}

}  // namespace
