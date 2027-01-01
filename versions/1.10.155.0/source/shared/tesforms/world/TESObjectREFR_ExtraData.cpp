#include "bsmain/bsmultibound.h"
#include "game/ai/actor.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_extradata.local.h"

SettingT<GameSettingCollection> iCalcLevelAdjustDown("iCalcLevelAdjustDown", 1);
SettingT<GameSettingCollection> iCalcLevelAdjustUp("iCalcLevelAdjustUp", 1);

namespace {

CalculateFirstFreeMarkerFunctor::CalculateFirstFreeMarkerFunctor(TESObjectREFR &arFurnitureRef, const Actor *apActorC,
                                                                 ExtraReservedMarkers *apReservedMarkerExtraData) : pActorC(apActorC),
                                                                 rFurRef(arFurnitureRef), uiMarkerid(0xFFFFFFFF),
                                                                 pReservedMarkerExtraData(apReservedMarkerExtraData) {}

unsigned int CalculateFirstFreeMarkerFunctor::QFoundMarker() const {
    return uiMarkerid;
}

CheckFurnitureInteractingStateFunctor::CheckFurnitureInteractingStateFunctor(TESObjectREFR &arFurnitureRef) : rFurRef(arFurnitureRef),
                                                                             AllActorsReadyAndMarkersFull(true) {}

bool CheckFurnitureInteractingStateFunctor::QAllActorsReadyAndMarkersFull() const {
    return AllActorsReadyAndMarkersFull;
}

}  // namespace

void TESObjectREFR::SetEndDistanceCap(float afVal) {
    if (data.pObjectReference->GetFormTypeAsChar() == 34)
        spExtraList->SetLightEndDistanceCap(afVal);
}

float TESObjectREFR::GetLightVolumetricIntensity() const {
    if (data.pObjectReference->GetFormTypeAsChar() == 34)
        return spExtraList->GetLightVolumetricIntensity();
    return 0.0f;
}

void TESObjectREFR::SetLightVolumetricIntensity(float afVal) {
    if (data.pObjectReference->GetFormTypeAsChar() == 34)
        spExtraList->SetLightVolumetricIntensity(afVal);
}

bool TESObjectREFR::QVerticesInsideMultiboundRecurse(NiAVObject *apObject, BSMultiBound *apMulti, bool &abFoundGeom, bool abAllVertices) {
    return false;
}

void TESObjectREFR::ShowWaterCurrentGeometry(bool abShow) const {}
