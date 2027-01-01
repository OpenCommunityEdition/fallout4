#include "bscore/bstarray.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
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

float EnchantmentItem::GetChargeTime() const {
    MagicSystem::SpellType kStaffEnchantment = MagicSystem::STAFF_ENCHANTMENT;
    float fresult = 0.0f;
    if (const_cast<EnchantmentItem *>(this)->GetSpellType() == kStaffEnchantment) {
        float fChargeTime = data.QChargeTime();
        if (const_cast<EnchantmentItem *>(this)->IsAutoCalc()) {
            for (unsigned int i = 0; i < listOfEffects.QSize(); ++i) {
                EffectSetting *pEffectSetting = (&listOfEffects.GetFirst())[i]->QEffectSetting();
                if (!(&listOfEffects.GetFirst())[i]->IsDisabled() && pEffectSetting->QSpellmakingChargeTime() > fresult)
                    fresult = pEffectSetting->QSpellmakingChargeTime();
            }
            return fresult;
        }
        return fChargeTime;
    }
    return fresult;
}

void EnchantmentItem::InitFromChunk(TESFile *apFile) {
    apFile->GetChunkDataStructStream(data);
}
