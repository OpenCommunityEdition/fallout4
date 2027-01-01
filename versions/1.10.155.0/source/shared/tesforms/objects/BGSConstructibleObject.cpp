#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/workshop.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsconstructibleobject.local.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/teslevitem.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;
namespace  {
typedef TupleUtils::FirstObjectComparisonFunctor<TESBoundObject *, unsigned int> SameObjectFunctor;
}

namespace {

SettingT<GameSettingCollection> iCraftingAptitudeComponentPrimary("iCraftingAptitudeComponentPrimary", 50);
SettingT<GameSettingCollection> iCraftingAptitudeComponentSecondary("iCraftingAptitudeComponentSecondary", 30);
SettingT<GameSettingCollection> iCraftingAptitudeComponentTertiary("iCraftingAptitudeComponentTertiary", 20);

}  // namespace

BGSDefaultObject CraftedItemDLC03_DO("CraftedItemDLC03_DO", 4, "Keyword to designate an item that can be crafted in Far Harbor.");
BGSDefaultObject NukaColaRecipe_DO("NukaColaRecipe_DO", 4, "Keyword designating a recipe for a Nuka Cola flavor");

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
    bool bretval = false;
    if (apBench) {
        bretval = apBench->HasKeyword(pBenchKeyword, nullptr);
        if (bretval && !Conditions.IsEmpty() && abCheckConditions)
            bretval = Conditions.IsTrue(pPlayer, pPlayer);
    }
    return bretval;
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
                                 BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *apRequiredItemsA)
    : pSearchComp(apComp),
      pOutItemsA(apOutArray),
      pRequiredItemsA(apRequiredItemsA),
      uiRequiredCount(auiRequiredCount),
      uiStillNeeded(auiRequiredCount),
      EvaluatingScrapItems(true) {
}

BSContainer::ForEachResult ComponentFinder::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject() && arItem.QObject()->GetFormType() == MISC_ID && !arItem.GetExtraDataAt(0)->HasQuestObjectAlias()) {
        TESObjectMISC *pmisc = static_cast<TESObjectMISC *>(arItem.QObject());
        if (EvaluatingScrapItems == (pSearchComp->QScrapItem() == pmisc)) {
            unsigned int uihas = BGSTypedFormValuePair::GetFormValue(pmisc->QComponentData(), pSearchComp);
            if (uihas) {
                unsigned int uiitemcount = arItem.SumStackCounts();
                // Required items are used as they are, not for their components.
                unsigned int numUsedWithoutScrapping = 0;
                if (pRequiredItemsA)
                    numUsedWithoutScrapping = BGSTypedFormValuePair::GetFormValue(pRequiredItemsA, arItem.QObject());
                uiitemcount -= numUsedWithoutScrapping;

                unsigned int uiused = 0;
                unsigned int uitotalhas = uiitemcount * uihas;
                if (uiStillNeeded > uitotalhas) {
                    uiStillNeeded -= uitotalhas;
                    uiused = uiitemcount;
                } else {
                    uiused = uiStillNeeded / uihas;
                    if (uiStillNeeded % uihas)
                        ++uiused;
                    uiStillNeeded = 0;
                }

                if (pOutItemsA) {
                    unsigned int uiindex = Find(*pOutItemsA, arItem.QObject(), 0, SameObjectFunctor());
                    if (uiindex != 0xFFFFFFFF) {
                        BSTTuple<TESBoundObject *, unsigned int> data = pOutItemsA->GetAt(uiindex);
                        if (data.Second < uiused + numUsedWithoutScrapping) {
                            data.Second = uiused + numUsedWithoutScrapping;
                            pOutItemsA->SetAt(uiindex, data);
                        }
                    } else {
                        pOutItemsA->Add(arItem.QObject(), uiused);
                    }
                }
            }
        }
    }
    return uiStillNeeded > 0 ? BSContainer::Continue : BSContainer::Stop;
}

unsigned int ComponentFinder::QStillNeeded() const {
    return uiStillNeeded;
}

bool ComponentFinder::QHasRequired() const {
    return uiStillNeeded == 0;
}

void ComponentFinder::SetEvalScrapItems(bool aEvalScrap) {
    EvaluatingScrapItems = aEvalScrap;
}

static bool ListHasItem(const BGSInventoryList &arList, TESForm *apForm, unsigned int auiCount,
                        BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutItemA, unsigned int *apiOutNeedsMore,
                        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *apRequiredItemsA) {
    bool bhasit = false;
    if (apForm->GetFormType() == CMPO_ID) {
        ComponentFinder invfunc(static_cast<BGSComponent *>(apForm), auiCount, apOutItemA, apRequiredItemsA);
        invfunc.SetEvalScrapItems(true);
        arList.ForEach(invfunc);
        invfunc.SetEvalScrapItems(false);
        arList.ForEach(invfunc);
        bhasit = invfunc.QHasRequired();
        if (!bhasit && apiOutNeedsMore)
            *apiOutNeedsMore = invfunc.QStillNeeded();
    } else {
        if (apForm->IsBoundObject()) {
            TESBoundObject *pobject = static_cast<TESBoundObject *>(apForm);
            const unsigned int uihas = arList.GetCount(pobject) - arList.GetQuestItemCount(pobject);
            if (uihas >= auiCount) {
                bhasit = true;
                if (apOutItemA) {
                    unsigned int uiindex = Find(*apOutItemA, pobject, 0, SameObjectFunctor());
                    if (uiindex != 0xFFFFFFFF) {
                        BSTTuple<TESBoundObject *, unsigned int> data = apOutItemA->GetAt(uiindex);
                        if (data.Second < auiCount) {
                            data.Second = auiCount;
                            apOutItemA->SetAt(uiindex, data);
                        }
                    } else {
                        apOutItemA->Add(pobject, auiCount);
                    }
                }
            } else if (apiOutNeedsMore) {
                *apiOutNeedsMore = auiCount - uihas;
            }
        }
    }
    return bhasit;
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

bool BGSConstructibleObject::ListHasRequiredItems(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *apRequiredItemA,
                                                  const BGSInventoryList &arList,
                                                  BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutItemA, bool aRepairing) {
    bool bhasall = true;
    if (apOutItemA)
        apOutItemA->Clear(true);
    if (apRequiredItemA) {
        BGSTypedFormValuePair::ForEachPair(
            [&](TESForm *apForm, unsigned int auiCount) -> BSContainer::ForEachResult {
                unsigned int uicount = Workshop::AdjustComponentCount(aRepairing, auiCount);
                bhasall = ListHasItem(arList, apForm, uicount, apOutItemA, nullptr, apRequiredItemA) && bhasall;
                return BSContainer::Continue;
            },
            apRequiredItemA);
    }
    return bhasall;
}

bool BGSConstructibleObject::RequiredItemArrayHasItem(unsigned int auiItemIndex,
                                                      const BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutItemA,
                                                      unsigned int *apiOutNeedsMore) const {
    return RequiredItemArrayHasItem(pRequiredItemA, auiItemIndex, apOutItemA, apiOutNeedsMore);
}
