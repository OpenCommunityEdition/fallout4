#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventoryitem.local.h"
#include "shared/tesforms/objects/tesobject.h"

namespace BGSInventoryItemEvent { namespace { BSTEventSource<Event> &QEventSource(); } }

GetCountFunctor::GetCountFunctor() : uiCount(0) {}

BSContainer::ForEachResult GetCountFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    uiCount += arStack.QCount();
    return BSContainer::Continue;
}

unsigned int GetCountFunctor::QCount() const {
    return uiCount;
}

namespace {

GetWeightFunctor::GetWeightFunctor(TESBoundObject *apObject) : pObject(apObject), fWeight(0.0f) {}

float GetWeightFunctor::QTotal() const {
    return fWeight;
}

GetValueFunctor::GetValueFunctor(TESBoundObject *apObject) : pObject(apObject), iValue(0) {}

int GetValueFunctor::QTotal() const {
    return iValue;
}

}  // namespace

IsFlagSetFunctor::IsFlagSetFunctor(BGSInventoryItem::Stack::Flag aeFlag) : eFlag(aeFlag), eResult(BSContainer::Continue) {}

bool IsFlagSetFunctor::QResult() const {
    return eResult == BSContainer::Stop;
}

FindExtraFunctor::FindExtraFunctor(EXTRA_DATA_TYPE aeExtra) : cExtra(aeExtra), bFound(false) {}

bool FindExtraFunctor::QFound() const {
    return bFound;
}

IsFavoriteFunctor::IsFavoriteFunctor(unsigned int auiTargetStack) : uiTargetStack(auiTargetStack) {}

GetItemOwnershipFunctor::GetItemOwnershipFunctor() : pOwnershipForm(0) {}

BSContainer::ForEachResult GetItemOwnershipFunctor::operator()(const ExtraDataList &arExtra) {
    TESForm *pOwner = arExtra.GetOwner();
    pOwnershipForm = pOwner;
    return static_cast<BSContainer::ForEachResult>(!pOwner);
}

TESForm *GetItemOwnershipFunctor::QOwnershipForm() const {
    return pOwnershipForm;
}

GetStealValueFunctor::GetStealValueFunctor(bool abDefaultStolen, TESForm *apOwner, int aiItemValue, int aiAmountCounter) :
                                           bDefaultStolen(abDefaultStolen), pOwner(apOwner), iItemValue(aiItemValue),
                                           iAmountCounter(aiAmountCounter), iTotal(0) {}

int GetStealValueFunctor::QTotal() const {
    return iTotal;
}

SetPoisonFunctor::SetPoisonFunctor(AlchemyItem *apPoison, unsigned int auiUses) : pPoison(apPoison), uiUses(auiUses) {}

SetEnchantmentFunctor::SetEnchantmentFunctor(EnchantmentItem *apEnch, unsigned short ausCharge) : pEnch(apEnch), usCharge(ausCharge) {}

namespace BGSInventoryItemEvent {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace BGSInventoryItemEvent
