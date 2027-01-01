#include <float.h>
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatmagiccaster.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatutilities.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tescombatstyle.h"

extern SettingT<GameSettingCollection> fCombatInventoryMeleeEquipRange;
extern SettingT<GameSettingCollection> fCombatInventoryThrownEquipRange;
extern SettingT<GameSettingCollection> fCombatInventoryGrenadeEquipRange;
extern SettingT<GameSettingCollection> fCombatInventoryShieldEquipRange;
extern SettingT<GameSettingCollection> fCombatInventoryTorchEquipRange;
extern SettingT<GameSettingCollection> fCombatInventoryOptimalRangePercent;
extern SettingT<GameSettingCollection> fCombatInventoryRangedScoreMult;
extern SettingT<GameSettingCollection> fCombatRangedDistance;

namespace {

AutoRegisterCombatObject<CombatInventoryItemMelee> registerCombatInventoryItemMelee;
AutoRegisterCombatObject<CombatInventoryItemRanged> registerCombatInventoryItemRanged;
AutoRegisterCombatObject<CombatInventoryItemGrenade> registerCombatInventoryItemGrenade;
AutoRegisterCombatObject<CombatInventoryItemThrown> registerCombatInventoryItemThrown;
AutoRegisterCombatObject<CombatInventoryItemShield> registerCombatInventoryItemShield;
AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock> registerCombatInventoryItemOneHandedBlock;
AutoRegisterCombatObject<CombatInventoryItemTorch> registerCombatInventoryItemTorch;

}  // namespace

float CombatInventoryItem::GetMinRange() const {
    return 0.0f;
}

float CombatInventoryItem::GetMaxRange() const {
    return 0.0f;
}

float CombatInventoryItem::GetOptimalRange() const {
    return 0.0f;
}

float CombatInventoryItem::GetEquipRange() const {
    return FLT_MAX;
}

CombatInventoryItem::TYPE CombatInventoryItem::GetType() const {
    return NONE;
}

CombatInventoryItem::TYPE CombatInventoryItem::GetEquipType(unsigned int) const {
    return static_cast<CombatInventoryItem::TYPE>(Flags.GetValue(4, 0xF));
}

bool CombatInventoryItem::CheckBusy(CombatController *) const {
    return false;
}

bool CombatInventoryItem::CheckShouldEquip(CombatController *apCombatController) const {
    return !apCombatController->IsFleeing();
}

bool CombatInventoryItem::GetResource(CombatController *, CombatInventoryItemResource &) const {
    return false;
}

void CombatInventoryItem::Equip(CombatController *) const {
}

void CombatInventoryItem::Unequip(CombatController *) const {
}

bool CombatInventoryItem::IsValid() const {
    return Item.QObject() != 0;
}

bool CombatInventoryItemComposite::IsValid() const {
    return Item.QObject() && pSecondaryItem;
}

float CombatInventoryItemMelee::GetMaxRange() const {
    return fMaxRange;
}

float CombatInventoryItemMelee::GetOptimalRange() const {
    return fCombatInventoryOptimalRangePercent.uValue.f * fMaxRange;
}

CombatInventoryItem::TYPE CombatInventoryItemMelee::GetType() const {
    return MELEE;
}

CombatInventoryItem::CATEGORY CombatInventoryItemMelee::GetCategory() const {
    BGSObjectInstance instance = Item;
    return static_cast<CombatInventoryItem::CATEGORY>(CombatUtilities::IsSecondaryItem(instance) ? 5 : 0);
}

CombatInventoryItemMelee *CombatInventoryItemMelee::Clone() const {
    return new CombatInventoryItemMelee(*this);
}

float CombatInventoryItemRanged::GetMinRange() const {
    return Range.QMinRange();
}

float CombatInventoryItemRanged::GetMaxRange() const {
    return Range.QMaxRange();
}

float CombatInventoryItemRanged::GetOptimalRange() const {
    return fOptimalRange;
}

float CombatInventoryItemRanged::GetEquipRange() const {
    return Range.QMaxRange();
}

CombatInventoryItem::TYPE CombatInventoryItemRanged::GetType() const {
    return RANGED;
}

float CombatInventoryItemThrown::GetEquipRange() const {
    return fCombatInventoryThrownEquipRange.uValue.f + Range.QMaxRange();
}

float CombatInventoryItemGrenade::GetEquipRange() const {
    return fCombatInventoryGrenadeEquipRange.uValue.f + Range.QMaxRange();
}

CombatInventoryItem::CATEGORY CombatInventoryItemGrenade::GetCategory() const {
    return SUPPORT;
}

float CombatInventoryItemShield::GetMaxRange() const {
    return fMaxRange;
}

float CombatInventoryItemShield::GetOptimalRange() const {
    return fCombatInventoryOptimalRangePercent.uValue.f * fMaxRange;
}

CombatInventoryItem::TYPE CombatInventoryItemShield::GetType() const {
    return BLOCK;
}

CombatInventoryItem::CATEGORY CombatInventoryItemShield::GetCategory() const {
    return DEFENSIVE;
}

CombatInventoryItem::CATEGORY CombatInventoryItemOneHandedBlock::GetCategory() const {
    return MISC;
}

float CombatInventoryItemOneHandedBlock::CalculateScore(CombatController *) const {
    return fScore;
}

float CombatInventoryItemTorch::GetMaxRange() const {
    return fMaxRange;
}

float CombatInventoryItemTorch::GetOptimalRange() const {
    return fCombatInventoryOptimalRangePercent.uValue.f * fMaxRange;
}

CombatInventoryItem::TYPE CombatInventoryItemTorch::GetType() const {
    return TORCH;
}

CombatInventoryItem::TYPE CombatInventoryItemTorch::GetEquipType(unsigned int) const {
    return BLOCK;
}

CombatInventoryItem::CATEGORY CombatInventoryItemTorch::GetCategory() const {
    return DEFENSIVE;
}

CombatInventoryItem::TYPE CombatInventoryItemMagic::GetType() const {
    return MAGIC;
}

bool CombatInventoryItemMagic::CheckShouldEquip(CombatController *) const {
    return true;
}

float CombatInventoryItemMagic::GetMinRange() const {
    return Range.QMinRange();
}

float CombatInventoryItemMagic::GetMaxRange() const {
    return Range.QMaxRange();
}

float CombatInventoryItemMagic::GetOptimalRange() const {
    return Range.CalculateRange(fCombatInventoryOptimalRangePercent.uValue.f);
}

float CombatInventoryItemMagic::GetEquipRange() const {
    return Range.QMaxRange() > 0.0f ? Range.QMaxRange() : FLT_MAX;
}

bool CombatInventoryItemMagic::IsValid() const {
    if (Item.QObject() && pEffect)
        return true;
    return false;
}

CombatInventoryItem::TYPE CombatInventoryItemStaff::GetType() const {
    return STAFF;
}

CombatInventoryItem::TYPE CombatInventoryItemPotion::GetType() const {
    return POTION;
}

bool CombatInventoryItemPotion::CheckBusy(CombatController *) const {
    return false;
}

CombatInventoryItem::TYPE CombatInventoryItemScroll::GetType() const {
    return SCROLL;
}

unsigned int CombatInventoryItemSlot::GetSlotCount() const {
    return pEquipSlot ? const_cast<BGSEquipSlot *>(pEquipSlot)->GetBaseSlotCount() : 0;
}

unsigned int CombatInventoryItemSlot::GetSlotIndex(const BGSEquipSlot *apSlot) const {
    const BGSEquipSlot *o = pEquipSlot;
    if (o && o != apSlot)
        return const_cast<BGSEquipSlot *>(o)->GetBaseSlotIndex(apSlot);
    return 0;
}

void CombatInventoryItemSlot::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(pEquipSlot);
    apLoadGameBuffer->LoadData(reinterpret_cast<short *>(&Slot), 2);
    apLoadGameBuffer->LoadData(&Slot.usRequiredSlots, 2);
}

void CombatInventoryItem::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::SaveGame(apSaveGameBuffer);
    Item.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fScore, sizeof(fScore), 0);
    Slot.SaveGame(apSaveGameBuffer);
    Flags.SaveGame(apSaveGameBuffer);
}

void CombatInventoryItem::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::LoadGame(apLoadGameBuffer);
    Item.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fScore, sizeof(fScore));
    Slot.LoadGame(apLoadGameBuffer);
    Flags.LoadGame(apLoadGameBuffer);
}

void CombatInventoryItemComposite::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatInventoryItem::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(pSecondaryItem, 0);
}

void CombatInventoryItemComposite::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatInventoryItem::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(pSecondaryItem);
}

float CombatInventoryItemMelee::GetEquipRange() const {
    return fCombatInventoryMeleeEquipRange.uValue.f + fMaxRange;
}

void CombatInventoryItemMelee::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatInventoryItem::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fMaxRange, sizeof(fMaxRange), 0);
}

void CombatInventoryItemMelee::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatInventoryItem::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fMaxRange, sizeof(fMaxRange));
}

TESAmmo *CombatInventoryItemRanged::QAmmo() const {
    return static_cast<TESAmmo *>(pSecondaryItem);
}

CombatInventoryItem::TYPE CombatInventoryItemRanged::GetEquipType(unsigned int auiSlotIndex) const {
    if (!auiSlotIndex)
        return RANGED;
    if (auiSlotIndex == 1)
        return MELEE;
    return NONE;
}

void CombatInventoryItemRanged::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatInventoryItemComposite::LoadGame(apLoadGameBuffer);
    Range.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fOptimalRange, 4);
}

CombatInventoryItemThrown::CombatInventoryItemThrown(const BGSObjectInstance &arItem, TESForm *apAmmo, float afScore,
    const CombatRange &arRange) : CombatInventoryItemRanged(arItem, apAmmo, afScore, arRange) {
}

float CombatInventoryItemShield::GetEquipRange() const {
    return fCombatInventoryShieldEquipRange.uValue.f + fMaxRange;
}

void CombatInventoryItemShield::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatInventoryItem::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fMaxRange, sizeof(fMaxRange), 0);
}

void CombatInventoryItemShield::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatInventoryItem::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fMaxRange, sizeof(fMaxRange));
}

float CombatInventoryItemTorch::GetEquipRange() const {
    return fCombatInventoryTorchEquipRange.uValue.f + fMaxRange;
}

void CombatInventoryItemTorch::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatInventoryItem::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fMaxRange, sizeof(fMaxRange), 0);
}

void CombatInventoryItemTorch::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatInventoryItem::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fMaxRange, sizeof(fMaxRange));
}

CombatInventoryItem::TYPE CombatInventoryItemMagic::GetEquipType(unsigned int auiSlotIndex) const {
    if (Slot.QEquipSlot()->QUseAllParents()) {
        if (auiSlotIndex)
            return NONE;
        return static_cast<CombatInventoryItem::TYPE>(Flags.GetValue(4, 0xF));
    }
    return static_cast<CombatInventoryItem::TYPE>(Flags.GetValue(4, 0xF));
}

float CombatInventoryItemMagic::CalculateScore(CombatController *apCombatController) const {
    int edi = Flags.GetValue(4, 0xF);
    float xmm = const_cast<CombatInventoryItemMagic *>(this)->GetMaxRange();
    MagicItem *rax = const_cast<CombatInventoryItemMagic *>(this)->GetMagic();
    return CalculateScore(apCombatController, rax, static_cast<CombatInventoryItem::TYPE>(edi), xmm);
}

float CombatInventoryItemMagic::CalculateScore(CombatController *apCombatController, MagicItem *apMagic,
    CombatInventoryItem::TYPE aeType, float afMaxRange) {
    float fscore = -1.0f;
    if (apMagic) {
        CombatMagicItemData itemData(apMagic, apCombatController);
        if (itemData.GatherData()) {
            fscore = 1.0f;
            switch (aeType) {
            case MAGIC:
                fscore = apCombatController->GetCurrentCombatStyle()->QMagicScoreMult();
                break;
            case STAFF:
                fscore = apCombatController->GetCurrentCombatStyle()->QStaffScoreMult();
                break;
            }
            if (afMaxRange > fCombatRangedDistance.uValue.f)
                fscore *= fCombatInventoryRangedScoreMult.uValue.f;
            fscore *= itemData.QTotalScore();
        }
    }
    return fscore;
}
