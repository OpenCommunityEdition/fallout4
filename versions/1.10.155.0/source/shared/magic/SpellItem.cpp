#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/tesobject.h"

SpellItem::~SpellItem() {
    RemoveAllEffects();
}

void SpellItem::ClearData() {
    RemoveAllEffects();
}

void SpellItem::LoadChunkDataPostProcess(TESFile *apFile) {
    if (apFile->GetFormData()->sFormVersion < 34)
        data.SetCastingPerk(0);
}

void SpellItem::CopyMagicItemData(MagicItem *apCopy) {
    if (apCopy && apCopy->GetFormTypeAsChar() == GetFormTypeAsChar())
        data = static_cast<SpellItem *>(apCopy)->data;
}

void SpellItem::SetCastingType(MagicSystem::CastingType aeCastingType) {
    data.SetCastingType(aeCastingType);
    MagicItem::SetCastingType(aeCastingType);
}

void SpellItem::SetDelivery(MagicSystem::Delivery aeDelivery) {
    if (IsValidDelivery(aeDelivery)) {
        data.SetDelivery(aeDelivery);
        MagicItem::SetDelivery(aeDelivery);
    }
}

bool SpellItem::QSpellUsageIncreasesSkill() const {
    bool bResult = true;
    if ((data.QSpellType() - 2 & ~0x9) == 0 && data.QSpellType() != MagicSystem::ADDICTION)
        bResult = false;
    return bResult;
}

float SpellItem::GetRange() const {
    return data.QRange();
}

bool SpellItem::IsTwoHanded() const {
    BGSEquipSlot *pEquipSlot2 = GetEquipSlot(0);
    return pEquipSlot2 && pEquipSlot2->QUseAllParents();
}

void SpellItem::InitFromChunk(TESFile *apFile) {
    apFile->GetChunkDataStructStream(data);
}
