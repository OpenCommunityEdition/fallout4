#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsconstructibleobject.local.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;

namespace {

SettingT<GameSettingCollection> iCraftingAptitudeComponentPrimary("iCraftingAptitudeComponentPrimary", 50);
SettingT<GameSettingCollection> iCraftingAptitudeComponentSecondary("iCraftingAptitudeComponentSecondary", 30);
SettingT<GameSettingCollection> iCraftingAptitudeComponentTertiary("iCraftingAptitudeComponentTertiary", 20);

}  // namespace

BGSConstructibleObject::ConstructibleObjectData::ConstructibleObjectData() : usNumConstructed(1), WorkshopPriority(0) {}

bool BGSConstructibleObject::ConstructibleObjectData::operator==(const BGSConstructibleObject::ConstructibleObjectData &arData) {
    return usNumConstructed == arData.usNumConstructed && WorkshopPriority == arData.WorkshopPriority;
}

void BGSConstructibleObject::InitializeData() {
    pCreatedItem = 0;
    pBenchKeyword = 0;
    pRequiredItemA = 0;
}

bool BGSConstructibleObject::CanBeCreatedOnWorkbench(TESFurniture *apBench, bool abCheckConditions) const {
    if (apBench) {
        bool bHasKeyword = apBench->HasKeyword(pBenchKeyword, 0);
        if (bHasKeyword && Conditions.GetConditionItems() && abCheckConditions)
            return Conditions.IsTrue(pPlayer, pPlayer);
        return bHasKeyword;
    }
    return false;
}

bool BGSConstructibleObject::PlayerPassesConditions() const {
    return !Conditions.GetConditionItems() || Conditions.IsTrue(pPlayer, pPlayer);
}

unsigned int BGSConstructibleObject::CalcPlayerAptitudeForItem() const {
    return 0;
}

namespace {

RecipeFinder::RecipeFinder(const TESForm *apSearch) : pSearch(apSearch), pFound(0) {}

BGSConstructibleObject *RecipeFinder::QFound() const {
    return pFound;
}

ComponentFinder::ComponentFinder(BGSComponent *apComp, unsigned int auiRequiredCount,
                                 BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutArray,
                                 BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>,
                                 BSTArrayHeapAllocator> *apRequiredItemsA) : pSearchComp(apComp), pOutItemsA(apOutArray),
                                 pRequiredItemsA(apRequiredItemsA), uiRequiredCount(auiRequiredCount), uiStillNeeded(auiRequiredCount),
                                 EvaluatingScrapItems(true) {}

unsigned int ComponentFinder::QStillNeeded() const {
    return uiStillNeeded;
}

bool ComponentFinder::QHasRequired() const {
    return uiStillNeeded == 0;
}

void ComponentFinder::SetEvalScrapItems(bool aEvalScrap) {
    EvaluatingScrapItems = aEvalScrap;
}

}  // namespace

bool BGSConstructibleObject::RefHasRequiredItems(TESObjectREFR &arRef,
                                                 BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutItemA,
                                                 bool aRepairing) const {
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pRequiredItemA2 = pRequiredItemA;
    return arRef.MakeInventoryChanges() && ListHasRequiredItems(pRequiredItemA2, *arRef.QInventoryList(), apOutItemA, aRepairing);
}

bool BGSConstructibleObject::RefHasRequiredItems(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>,
                                                 BSTArrayHeapAllocator> *apRequiredItemA, TESObjectREFR &arRef,
                                                 BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutItemA, bool aRepairing) {
    return arRef.MakeInventoryChanges() && ListHasRequiredItems(apRequiredItemA, *arRef.QInventoryList(), apOutItemA, aRepairing);
}

bool BGSConstructibleObject::RequiredItemArrayHasItem(unsigned int auiItemIndex,
                                                      const BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutItemA,
                                                      unsigned int *apiOutNeedsMore) const {
    return RequiredItemArrayHasItem(pRequiredItemA, auiItemIndex, apOutItemA, apiOutNeedsMore);
}
