#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatinventory.local.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/scrollitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"

extern SettingT<GameSettingCollection> fCombatInventoryOptimalRangeCollisionOffset;
extern SettingT<GameSettingCollection> fCombatInventoryOptimalRangeMultMin;

void CombatEquippedItem::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Save(apSaveGameBuffer, spItem);
    fEquippedTimeStamp.SaveGame(apSaveGameBuffer);
}

void CombatEquippedItem::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatFormObject *pLoad = CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer,
        BGSLoadFormBuffer>::Load(apLoadGameBuffer);
    spItem = static_cast<CombatInventoryItem *>(pLoad);
    fEquippedTimeStamp.LoadGame(apLoadGameBuffer);
}

void CombatInventory::Clear() {
    DesiredEquipment.Clear();
    CurrentEquipment.Clear();
    EquippedItemArray.Clear(true);
    for (unsigned int i = 0; i < CombatInventoryItem::CATEGORY_COUNT; i++)
        InventoryArray[i].Clear(true);
}

bool FindEquippedItemFunctor::operator()(const CombatEquippedItem &arEquippedItem, const CombatInventoryItem *apItem) const {
    return arEquippedItem.QItem() == apItem;
}

bool CombatInventory::AddInventoryItem(const BGSObjectInstance &arItem, const BGSInventoryItem &arInventoryItem) {
    bool bResult = false;
    if (arInventoryItem.QObject()->GetFormTypeAsChar() != ALCH_ID || !arInventoryItem.IsQuestObject(0)) {
        if (AddItem(arItem)) {
            StoreItemData(arItem, arInventoryItem);
            bResult = true;
        }
    }
    return bResult;
}

bool CombatInventory::CanUseInventoryItem(const BGSInventoryItem &arInventoryItem) const {
    bool bresult = true;
    if (arInventoryItem.QObject()->GetFormTypeAsChar() == ALCH_ID) {
        if (arInventoryItem.IsQuestObject(0))
            bresult = false;
    }
    return bresult;
}

bool CombatInventory::AddScroll(ScrollItem *apScroll) {
    BGSEquipSlot *pEquipSlotForForm = BGSEquipType::GetEquipSlotForForm(apScroll, 0);
    if (CheckSlot(pEquipSlotForForm))
        return AddItem(CreateMagicInventoryItem(CombatInventoryItem::SCROLL, apScroll, apScroll), pEquipSlotForForm);
    return false;
}

int CompareSortedItems(const BSTTuple<float, CombatInventoryItem *> &arItem1, const BSTTuple<float, CombatInventoryItem *> &arItem2) {
    int iValue = -1;
    if (arItem2.First < arItem1.First)
        iValue = 1;
    return iValue;
}

float CombatSortedInventoryItemArray::CalcSortKey(float afScore, unsigned int auiIndex) const {
    return afScore - static_cast<float>(auiIndex) * 0.0001f;
}

bool CombatInventory::CheckItemRestricted(const CombatInventoryItem *apItem) const {
    return (uiItemRestrictions & (1 << apItem->QType())) > 0;
}

CalculateDesiredEquipmentScoreFunctor::CalculateDesiredEquipmentScoreFunctor(CombatInventory *apInventory) : pInventory(apInventory) {}

float CalculateDesiredEquipmentScoreFunctor::operator()(CombatInventoryItem *apItem) const {
    return pInventory->CalculateDesiredEquipmentScore(apItem);
}

CalculateCurrentEquipmentScoreFunctor::CalculateCurrentEquipmentScoreFunctor(CombatInventory *apInventory) : pInventory(apInventory) {}

float CalculateCurrentEquipmentScoreFunctor::operator()(CombatInventoryItem *apItem) const {
    return pInventory->CalculateCurrentEquipmentScore(apItem);
}

float CombatInventory::CalculateOptimalRange(float afOptimalRange) const {
    float fValue = afOptimalRange < fCombatInventoryOptimalRangeMultMin.Float() ? afOptimalRange :
        fCombatInventoryOptimalRangeMultMin.Float();
    if (afOptimalRange * fOptimalRangeMult > fValue)
        return afOptimalRange * fOptimalRangeMult;
    return fValue;
}

float CombatInventory::CalculateModifiedOptimalRange(const CombatInventoryItem *apItem) const {
    float foptimalRange = const_cast<CombatInventoryItem *>(apItem)->GetOptimalRange();
    float factorCollisionExtentsOffset = foptimalRange >= fCombatInventoryOptimalRangeMultMin.uValue.f ? fCombatInventoryOptimalRangeMultMin.uValue.f : foptimalRange;
    float fModifiedRange = foptimalRange * fOptimalRangeMult;
    if (fModifiedRange <= factorCollisionExtentsOffset)
        fModifiedRange = factorCollisionExtentsOffset;
    float fClearance = fActorCollisionExtents - fActorExtents + fCombatInventoryOptimalRangeCollisionOffset.uValue.f;
    if (fModifiedRange > 0.0f && fModifiedRange < fClearance) {
        float fMinRange = const_cast<CombatInventoryItem *>(apItem)->GetMaxRange();
        return fClearance >= fMinRange ? fMinRange : fClearance;
    }
    return fModifiedRange;
}

float CombatInventory::CalculateCurrentMaximumRange(CombatInventoryItem::CATEGORY aeCategory) const {
    CombatInventoryItem *pCurrentMaximumRangeItem = FindCurrentMaximumRangeItem(aeCategory);
    if (pCurrentMaximumRangeItem)
        return pCurrentMaximumRangeItem->GetMaxRange();
    return 0.0f;
}

void CombatInventory::CalculateCurrentMaximumRanges(CombatInventoryItem::CATEGORY aeCategory, float &arfMaximumRange,
    float &arfMaximumOptimalRange) const {
    CombatInventoryItem *pitem = FindCurrentMaximumRangeItem(aeCategory);
    float fallbackTime = 0.0f;
    arfMaximumRange = pitem ? pitem->GetMaxRange() : fallbackTime;
    arfMaximumOptimalRange = pitem ? CalculateModifiedOptimalRange(pitem) : fallbackTime;
}

float CombatInventory::GetMaximumScore(CombatInventoryItem::CATEGORY aeCategory) const {
    CombatInventoryItem *pCurrentMaximumScoreItem = FindCurrentMaximumScoreItem(aeCategory);
    if (pCurrentMaximumScoreItem)
        return pCurrentMaximumScoreItem->QScore();
    return 0.0f;
}

CombatInventoryResourceManager::CombatInventoryResourceManager(Actor *apOwner, const CombatInventory *apInventory, float afRequiredMult,
    float afRegenTime) : fRequiredMult(afRequiredMult) {
    pOwner = apOwner;
    pInventory = apInventory;
    fRegenTime = afRegenTime;
}

CombatInventoryResourceManager::ActorValueEntry::ActorValueEntry(const ActorValueInfo *apActorValue, float afValue, float afRegenRate) :
                                                                 pActorValue(apActorValue), fValue(afValue), fCurrentValue(afValue),
                                                                 fRegenRate(afRegenRate) {}

bool CombatInventoryResourceManager::CheckResource(CombatInventoryItem *apItem) {
    CombatInventoryItemResource kCombatInventoryItemResource(0, 0.0f);
    if (apItem->GetResource(pInventory->QCombatController(), kCombatInventoryItemResource)) {
        CombatInventoryResourceManager::ActorValueEntry &kActorValueEntry = GetActorValueEntry(apItem,
            kCombatInventoryItemResource.QActorValue());
        if (kCombatInventoryItemResource.QValue() * fRequiredMult >= kActorValueEntry.fCurrentValue &&
            kCombatInventoryItemResource.QValue() >= kActorValueEntry.fRegenRate * fRegenTime)
            return false;
        kActorValueEntry.fCurrentValue -= kCombatInventoryItemResource.QValue();
        return true;
    }
    return true;
}

bool CombatInventoryResourceManager::CheckResourceUnused(CombatInventoryItem *apItem) {
    CombatInventoryItemResource kCombatInventoryItemResource(0, 0.0f);
    if (apItem->GetResource(pInventory->QCombatController(), kCombatInventoryItemResource)) {
        CombatInventoryResourceManager::ActorValueEntry &kActorValueEntry = GetActorValueEntry(apItem,
            kCombatInventoryItemResource.QActorValue());
        if (kActorValueEntry.fCurrentValue == kActorValueEntry.fValue) {
            kActorValueEntry.fCurrentValue -= kCombatInventoryItemResource.QValue();
            return true;
        }
        return false;
    }
    return true;
}

bool FindResourceFunctor::operator()(const CombatInventoryResourceManager::ActorValueEntry &arEntry1,
                                   const CombatInventoryResourceManager::ActorValueEntry &arEntry2) const {
    return arEntry1.pActorValue == arEntry2.pActorValue;
}
