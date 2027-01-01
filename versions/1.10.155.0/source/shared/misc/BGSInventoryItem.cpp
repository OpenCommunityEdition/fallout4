#include <math.h>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstevent.h"
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventoryitem.local.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/genericstack.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"

namespace GamePlayFormulas { float CalculateEnchantmentCost(float afBaseCost, float afEnchantpoints, float afMagicEffectpoints); }
namespace GamePlayFormulas { float CalculateItemValue(float afBaseValue, float afItemHealth); }
namespace BGSInventoryItemEvent { namespace { BSTEventSource<Event> &QEventSource(); } }
#undef BS_FILE
#define BS_FILE "..\\Shared\\misc\\BGSInventoryItem.cpp"
extern SettingT<GameSettingCollection> sMissingName;

BSCriticalSection BGSInventoryItem::InventoryCS;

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

unsigned int BGSInventoryItem::GetEquippedCount() const {
    unsigned int uiequippedCount = 0;
    ForEachStack([&](const Stack &arStack) -> BSContainer::ForEachResult {
        uiequippedCount += arStack.GetEquipSlots().GetSlotCount();
        return BSContainer::Continue;
    });
    return uiequippedCount;
}

unsigned int BGSInventoryItem::GetEquippedSlots(BSScrapArray<const BGSEquipSlot *> &arEquipSlotArray) const {
    ForEachStack([this, &arEquipSlotArray](const Stack &arStack) -> BSContainer::ForEachResult {
        if (arStack.IsEquipped()) {
            BGSObjectInstance object(QObject(), arStack.QExtra().GetInstanceData());
            arStack.GetEquipSlots().ForEachEquipSlotIndex([&](BGSInventoryEquipSlotIndex aSlotIndex) -> BSContainer::ForEachResult {
                arEquipSlotArray.Add(BGSEquipType::GetEquipSlot(object, aSlotIndex.QIndex()));
                return BSContainer::Continue;
            });
        }
        return BSContainer::Continue;
    });
    return arEquipSlotArray.QSize();
}

unsigned int BGSInventoryItem::GetEquippedStackID() const {
    GetEquippedStackFunctor func(pObject, 0);
    const_cast<BGSInventoryItem *>(this)->ForEachStack(func);
    return func.QFoundStack() ? func.QStackID() : -1;
}

IsFlagSetFunctor::IsFlagSetFunctor(BGSInventoryItem::Stack::Flag aeFlag) : eFlag(aeFlag), eResult(BSContainer::Continue) {}

bool IsFlagSetFunctor::QResult() const {
    return eResult == BSContainer::Stop;
}

BGSInventoryItem::Stack::Stack(const ExtraDataList *apExtra, unsigned int auiCount, unsigned short ausFlags) :
                               spExtra(const_cast<ExtraDataList *>(apExtra)), uiCount(auiCount), usFlags(ausFlags) {
    BSASSERT(497, apExtra != 0, "Setting null ExtraDataList in Stack constructor.");
}

BGSInventoryItem::Stack::Stack(const BGSInventoryItem::Stack &arSourceStack) : spExtra(arSourceStack.spExtra),
                               uiCount(arSourceStack.uiCount), usFlags(arSourceStack.usFlags) {
    BSASSERT(508, spExtra != 0, "Setting null ExtraDataList in Stack copy constructor.");
}

BGSInventoryItem::Stack::~Stack() {}

BGSInventoryItem::Stack &BGSInventoryItem::Stack::operator=(const BGSInventoryItem::Stack &arSourceStack) {
    spExtra = arSourceStack.spExtra;
    uiCount = arSourceStack.uiCount;
    usFlags = arSourceStack.usFlags;
    if (arSourceStack.spNextStack.GetPtr())
        spNextStack = new Stack(*arSourceStack.spNextStack);
    else
        spNextStack = 0;
    return *this;
}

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

void BGSInventoryItem::Stack::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (!spExtra)
        spExtra = new ExtraDataList;
    spExtra->LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&uiCount, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&usFlags, 2, 2);
    ExtraOutfitItem *pOutfitItem = spExtra->GetOutfitItem();
    if (pOutfitItem && !TESForm::GetFormByNumericID(pOutfitItem->iID)) {
        spExtra->RemoveExtra(pOutfitItem, true);
        --uiCount;
    }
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

bool IsFavoriteFunctor::CompareData(const BGSInventoryItem::Stack &arStack) {
    if (!uiTargetStack--)
        return arStack.QExtra().IsFavorite();
    return false;
}

void SetFavoriteFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().SetFavorite(cIndex);
}

void RemoveFavoriteFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().ClearFavorite();
}

namespace BGSInventoryItemUtils {

int GetInventoryValue(TESBoundObject *apBaseObj, const ExtraDataList &arExtra) {
    EnchantmentItem *pitemenc = TESEnchantableForm::GetFormEnchanting(apBaseObj, &arExtra);
    float fitemHealth = arExtra.GetHealthPerc();
    if (fitemHealth < 1.0f)
        fitemHealth = 1.0f;
    float fitemValue = GamePlayFormulas::CalculateItemValue(TESValueForm::GetFormValue(apBaseObj, arExtra.GetInstanceData()), fitemHealth);
    if (fitemValue > 0.0f && fitemValue < 1.0f)
        fitemValue = ceilf(fitemValue);
    int iretValue = static_cast<int>(fitemValue);
    int iValue = static_cast<int>(static_cast<float>(iretValue + (fitemValue - iretValue >= 0.5f)));
    if (pitemenc && iValue > 0) {
        if (!pitemenc->GetCastingType()) {
            float afValue = pitemenc->GetCost(0);
            int iOtherValue = static_cast<int>(afValue);
            iValue += static_cast<int>(static_cast<float>(iOtherValue + (afValue - iOtherValue >= 0.5f)));
        } else {
            float fBaseCharge = TESEnchantableForm::GetFormBaseCharge(apBaseObj, &arExtra);
            iValue = static_cast<int>(GamePlayFormulas::CalculateEnchantmentCost(iValue, fBaseCharge, pitemenc->GetCost(0)));
        }
    }
    return iValue;
}

}  // namespace BGSInventoryItemUtils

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

BSContainer::ForEachResult GetStealValueFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    TESForm *pextraOwner = arStack.QExtra().GetOwner();
    bool bcountIt = !pextraOwner && bDefaultStolen;
    bcountIt |= pextraOwner && pextraOwner == pOwner;
    if (bcountIt)
        iTotal += arStack.QCount() * iItemValue;
    iAmountCounter -= arStack.QCount();
    return static_cast<BSContainer::ForEachResult>(iAmountCounter > 0);
}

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

void SetPoisonFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().SetPoison(pPoison, uiUses);
}

SetEnchantmentFunctor::SetEnchantmentFunctor(EnchantmentItem *apEnch, unsigned short ausCharge) : pEnch(apEnch), usCharge(ausCharge) {}

void SetEnchantmentFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().SetEnchantmentData(pEnch, usCharge, false);
}

namespace BGSInventoryItemEvent {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace BGSInventoryItemEvent
