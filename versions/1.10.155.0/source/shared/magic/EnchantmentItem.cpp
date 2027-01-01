#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/objects/tesobject.h"

EnchantmentItem::~EnchantmentItem() {
    RemoveAllEffects();
}

void EnchantmentItem::ClearData() {
    RemoveAllEffects();
}

void EnchantmentItem::CopyMagicItemData(MagicItem *apCopy) {
    if (apCopy && apCopy->GetFormTypeAsChar() == GetFormTypeAsChar())
        data = static_cast<EnchantmentItem *>(apCopy)->data;
}

void EnchantmentItem::SetCastingType(MagicSystem::CastingType aeCastingType) {
    data.SetCastingType(aeCastingType);
    MagicItem::SetCastingType(aeCastingType);
}

void EnchantmentItem::SetDelivery(MagicSystem::Delivery aeDelivery) {
    if (IsValidDelivery(aeDelivery)) {
        data.SetDelivery(aeDelivery);
        MagicItem::SetDelivery(aeDelivery);
    }
}

void EnchantmentItem::InitFromChunk(TESFile *apFile) {
    apFile->GetChunkDataStructStream(data);
}
