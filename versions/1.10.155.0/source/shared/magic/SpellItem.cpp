#include "bscore/bstarray.h"
#include "game/ai/actor.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsmenudisplayobject.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formulas/magicformulas.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesobject.h"

BGSDefaultObject SpellEquipSlot("Spell Equip Slot", 124, "Default Equip Slot for spells");
BGSDefaultObject NukaColaSpell_DO("NukaColaSpell_DO", 25, "Dummy spell indicating the effect of a nuka cola");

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

TESBoundObject *SpellItem::GetMenuDisplayObject() const {
    return pMenuDispObject;
}

void SpellItem::AdjustCost(float &arfCost, Actor *apActor) const {
    const ActorValueInfo *pinfo = const_cast<SpellItem *>(this)->GetAssociatedSkill();
    if (apActor && pinfo && pinfo->QType() == ActorValue::SKILL) {
        int index = static_cast<int>(apActor->GetClampedActorValue(*pinfo));
        arfCost = MagicFormulas::AdjustMagicSpellCost(apActor, arfCost, index);
    }
}

float SpellItem::GetChargeTime() const {
    float fresult = data.QChargeTime();
    if (IsAutoCalc()) {
        float maxMagnitude = 0.0f;
        for (unsigned int i = 0; i < listOfEffects.QSize(); ++i) {
            EffectSetting *pSetting = (&listOfEffects.GetFirst())[i]->QEffectSetting();
            if (!(&listOfEffects.GetFirst())[i]->IsDisabled()) {
                if (pSetting->QSpellmakingChargeTime() > maxMagnitude)
                    maxMagnitude = pSetting->QSpellmakingChargeTime();
            }
        }
        return maxMagnitude;
    }
    return fresult;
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

const ActorValueInfo *SpellItem::GetAssociatedSkill() const {
    MagicSystem::SpellType kind = data.QSpellType();
    const ActorValueInfo *association = 0;
    switch (kind) {
    case MagicSystem::POWER:
    case MagicSystem::LESSER_POWER:
    case MagicSystem::VOICE_POWER:
        break;
    default:
        EffectItem *peffect = const_cast<SpellItem *>(this)->GetCostliestEffect(MagicSystem::DELIVERY_COUNT, false);
        if (peffect) {
            EffectSetting *definition = peffect->QEffectSetting();
            association = definition->QAssociatedSkill();
        }
        break;
    }
    return association;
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
