#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstevent.h"
#include "bsmain/setting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventoryitem.local.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/objects/tesobject.h"

namespace BGSInventoryItemEvent { namespace { BSTEventSource<Event> &QEventSource(); } }
extern SettingT<GameSettingCollection> sMissingName;

BGSInventoryItem::BGSInventoryItem(TESBoundObject *apObject, const BGSInventoryItem::Stack &arStack) : pObject(apObject) {
    arStack.MakeDeepCopy(spStackData);
}

BGSInventoryItem::BGSInventoryItem(const BGSInventoryItem &arItem) : pObject(arItem.pObject) {
    arItem.spStackData->MakeDeepCopy(spStackData);
}

BGSInventoryItem::BGSInventoryItem(BGSInventoryItem &&arItem) : pObject(arItem.pObject), spStackData(arItem.spStackData) {
    arItem.pObject = 0;
    arItem.spStackData = 0;
}

BGSInventoryItem::~BGSInventoryItem() {}

void BGSInventoryItem::ShareWith(BGSInventoryItem &arRhs) const {
    arRhs.pObject = pObject;
    arRhs.spStackData = spStackData;
}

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

BGSInventoryItem::Stack::Stack(const ExtraDataList *apExtra, unsigned int auiCount, unsigned short ausFlags) :
                               spExtra(const_cast<ExtraDataList *>(apExtra)), uiCount(auiCount), usFlags(ausFlags) {}

BGSInventoryItem::Stack::Stack(const BGSInventoryItem::Stack &arSourceStack) : spExtra(arSourceStack.spExtra),
                               uiCount(arSourceStack.uiCount), usFlags(arSourceStack.usFlags) {}

BGSInventoryItem::Stack::~Stack() {}

bool BGSInventoryItem::Stack::operator==(const BGSInventoryItem::Stack &arCompStack) const {
    return ((arCompStack.usFlags ^ usFlags) & ~0x17) == 0 && !spExtra->CompareListForContainer(*arCompStack.spExtra);
}

bool BGSInventoryItem::Stack::IsUIEqual(const BGSInventoryItem::Stack &arCompStack) const {
    return ((arCompStack.usFlags ^ usFlags) & ~0x17) == 0 && !spExtra->CompareListForUI(*arCompStack.spExtra);
}

bool BGSInventoryItem::Stack::HasKeyword(const BGSKeyword *apKeyword, const BGSKeywordForm *apBaseKeywords) const {
    return spExtra->HasKeyWordOnAlias(apKeyword) || (apBaseKeywords && apBaseKeywords->HasKeyword(apKeyword, spExtra->GetInstanceData()));
}

MatchEquippedAndFavoriteDataFunctor::MatchEquippedAndFavoriteDataFunctor(BGSInventoryItem::Stack *apSourceStack) :
                                                                         spSourceStack(apSourceStack) {
    bShouldSplitStacks = false;
}

const char *BGSInventoryItem::GetDisplayFullName(TESBoundObject &arObject, const ExtraDataList &arExtra) {
    ExtraTextDisplayData *pTextData = arExtra.GetTextData();
    const char *pValue = pTextData ? pTextData->GetDisplayName(&arObject).QString() : TESFullName::GetFullName(&arObject);
    if (pValue && *pValue != 0)
        return pValue;
    return sMissingName.String();
}

const char *BGSInventoryItem::GetDisplayFullName(const ExtraDataList &auiStackID) const {
    TESBoundObject *pObject2 = pObject;
    ExtraTextDisplayData *pTextData = auiStackID.GetTextData();
    const char *pValue = pTextData ? pTextData->GetDisplayName(pObject2).QString() : TESFullName::GetFullName(pObject2);
    if (pValue && *pValue != 0)
        return pValue;
    return sMissingName.String();
}

void BGSInventoryItem::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    MergeStacks();
}

FindExtraFunctor::FindExtraFunctor(EXTRA_DATA_TYPE aeExtra) : cExtra(aeExtra), bFound(false) {}

BSContainer::ForEachResult FindExtraFunctor::operator()(const ExtraDataList &arExtra) {
    if (arExtra.HasExtra(cExtra)) {
        bFound = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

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

void BGSInventoryItem::StackDataWriteFunctor::WriteData(TESBoundObject &arBaseObj, BGSInventoryItem::Stack &arStack) {
    BGSInventoryItem::InventoryCS.Lock();
    WriteDataImpl(arBaseObj, arStack);
    BGSInventoryItem::InventoryCS.Unlock();
}

void BGSInventoryItem::ClearEquipFlagsFunctor::WriteDataImpl(TESBoundObject &arBoundObject, BGSInventoryItem::Stack &arStack) {
    arStack.usFlags &= ~0xF;
}

void BGSInventoryItem::SetHealthFunctor::WriteDataImpl(TESBoundObject &arBoundObject, BGSInventoryItem::Stack &arStack) {
    arStack.spExtra->SetHealthPerc(fHealth);
}

bool BGSInventoryItem::CompareExtraDataFunctor::CompareData(const BGSInventoryItem::Stack &arStack) {
    return pExtra && pExtra->CompareListForContainer(*arStack.spExtra);
}

bool BGSInventoryItem::HasExtraDataFunctor::CompareData(const BGSInventoryItem::Stack &arStack) {
    return arStack.spExtra->HasExtra(cExtraType);
}

bool BGSInventoryItem::FindEquippedStackFunctor::CompareData(const BGSInventoryItem::Stack &arStack) {
    return (arStack.usFlags & 7) != 0;
}

bool BGSInventoryItem::IsUIEquivalentStackFunctor::CompareData(const BGSInventoryItem::Stack &arStack) {
    return spModelStack != &arStack && ((spModelStack->usFlags ^ arStack.usFlags) & ~0x17) == 0 &&
        !spModelStack->spExtra->CompareListForUI(*arStack.spExtra);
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
