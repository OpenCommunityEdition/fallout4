#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsconstructibleobject.local.h"
#include "shared/tesforms/objects/tesobject.h"

namespace {

SettingT<GameSettingCollection> iCraftingAptitudeComponentPrimary("iCraftingAptitudeComponentPrimary", 50);
SettingT<GameSettingCollection> iCraftingAptitudeComponentSecondary("iCraftingAptitudeComponentSecondary", 30);
SettingT<GameSettingCollection> iCraftingAptitudeComponentTertiary("iCraftingAptitudeComponentTertiary", 20);

}  // namespace

BGSConstructibleObject::ConstructibleObjectData::ConstructibleObjectData() : usNumConstructed(1), WorkshopPriority(0) {}

bool BGSConstructibleObject::ConstructibleObjectData::operator==(const BGSConstructibleObject::ConstructibleObjectData &arData) {
    return usNumConstructed == arData.usNumConstructed && WorkshopPriority == arData.WorkshopPriority;
}

unsigned int BGSConstructibleObject::CalcPlayerAptitudeForItem() const {
    return 0;
}

namespace {

RecipeFinder::RecipeFinder(const TESForm *apSearch) : pSearch(apSearch), pFound(0) {}

ComponentFinder::ComponentFinder(BGSComponent *apComp, unsigned int auiRequiredCount, BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutArray, BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *apRequiredItemsA) : pSearchComp(apComp), pOutItemsA(apOutArray), pRequiredItemsA(apRequiredItemsA), uiRequiredCount(auiRequiredCount), uiStillNeeded(auiRequiredCount), EvaluatingScrapItems(true) {}

void ComponentFinder::SetEvalScrapItems(bool aEvalScrap) {
    EvaluatingScrapItems = aEvalScrap;
}

}  // namespace

bool BGSConstructibleObject::RequiredItemArrayHasItem(unsigned int auiItemIndex, const BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutItemA, unsigned int *apiOutNeedsMore) const {
    return RequiredItemArrayHasItem(pRequiredItemA, auiItemIndex, apOutItemA, apiOutNeedsMore);
}
