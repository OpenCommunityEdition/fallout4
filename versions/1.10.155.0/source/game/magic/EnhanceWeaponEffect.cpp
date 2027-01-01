#include "bscore/bscoretypes.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/magic/activeeffect.h"
#include "game/magic/dualvaluemodifiereffect.h"
#include "game/magic/enhanceweaponeffect.local.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magictarget.h"
#include "game/magic/valuemodifiereffect.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/xgamesetting.h"

#undef BS_FILE
#define BS_FILE "Magic\\EnhanceWeaponEffect.cpp"
extern SettingT<GameSettingCollection> sMagicEnhanceWeaponNoWeapon;
extern SettingT<GameSettingCollection> sMagicEnhanceWeaponWeaponEnchanted;
namespace { bool CheckEnhanceWeaponTarget(ActiveEffectFactory::CheckTargetArgs &); }
namespace MagicSystem { unsigned int RegisterNoCastReason(const char *(*apFunction)()); }

ActiveEffect *EnhanceWeaponEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext tempMemContext(MC_GAME_EFFECTS, true, BS_FILE, 55);
    return new EnhanceWeaponEffect(apCaster, apSpell, apEffect);
}

EnhanceWeaponEffect::EnhanceWeaponEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : DualValueModifierEffect(apCaster,
                                         apSpell, apEffect), pSecondaryActorValue(0) {}

void EnhanceWeaponEffect::Start() {
    if (!SetWeaponEnchantment())
        Dispel(true);
    else
        ValueModifierEffect::Start();
}

bool EnhanceWeaponEffect::CheckCast(MagicCaster *apCaster, MagicItem *, EffectItem *, unsigned int &auiReason) {
    static unsigned int uiNoWeaponReason = 0xFFFFFFFF;
    static unsigned int uiWeaponEnchantedReason = 0xFFFFFFFF;

    bool bresult = false;
    Actor *pcasterActor = apCaster ? apCaster->GetCasterAsActor() : nullptr;
    if (pcasterActor && pcasterActor->GetCurrentAIProcess()) {
        bool bfound = false;
        bool ballEnchanted = true;
        pcasterActor->GetCurrentAIProcess()->ForEachEquippedWeapon([&](const EquippedWeapon &arWeapon) -> BSContainer::ForEachResult {
            ballEnchanted = pcasterActor->GetCurrentWeaponEnchantment(arWeapon.QEquipIndex()) != nullptr;
            bfound = true;
            return ballEnchanted ? BSContainer::Continue : BSContainer::Stop;
        });

        if (!bfound || !pcasterActor->GetWeaponMagicDrawn()) {
            if (uiNoWeaponReason == 0xFFFFFFFF)
                uiNoWeaponReason = MagicSystem::RegisterNoCastReason(GetNoWeaponString);
            auiReason = uiNoWeaponReason;
        } else if (ballEnchanted) {
            if (uiWeaponEnchantedReason == 0xFFFFFFFF)
                uiWeaponEnchantedReason = MagicSystem::RegisterNoCastReason(GetWeaponEnchantedString);
            auiReason = uiWeaponEnchantedReason;
        } else {
            bresult = true;
        }
    }
    return bresult;
}

float EnhanceWeaponEffect::GetSecondaryAVWeight() const {
    return 1.0f;
}

const ActorValueInfo *EnhanceWeaponEffect::GetAdditionalActorValue() const {
    return pSecondaryActorValue;
}

const char *EnhanceWeaponEffect::GetNoWeaponString() {
    return sMagicEnhanceWeaponNoWeapon.String();
}

const char *EnhanceWeaponEffect::GetWeaponEnchantedString() {
    return sMagicEnhanceWeaponWeaponEnchanted.String();
}

EnchantmentItem *EnhanceWeaponEffect::GetAssociatedEnchantment() {
    EnchantmentItem *penchantment = nullptr;
    if (QEffectSetting()->QAssociatedForm() && QEffectSetting()->QAssociatedForm()->GetFormType() == ENCH_ID)
        penchantment = static_cast<EnchantmentItem *>(QEffectSetting()->QAssociatedForm());
    return penchantment;
}

void EnhanceWeaponEffect::SetActorValues(const ActorValueInfo *apPrimary, const ActorValueInfo *apSecondary) {
    SetActorValue(apPrimary);
    pSecondaryActorValue = apSecondary;
}

bool EnhanceWeaponEffect::SetWeaponEnchantment() {
    EnchantmentItem *penchantment = GetAssociatedEnchantment();
    if (QTarget() && penchantment) {
        Actor *ptargetActor = QTarget()->GetTargetAsActor();
        if (ptargetActor) {
            unsigned int uiequipMask = 0;
            ptargetActor->GetCurrentAIProcess()->ForEachEquippedWeapon([&](const EquippedWeapon &arEquippedWeapon) -> BSContainer::ForEachResult {
                if (!ptargetActor->GetCurrentWeaponEnchantment(arEquippedWeapon.QEquipIndex())) {
                    ptargetActor->SetCurrentWeaponEnchantment(penchantment, arEquippedWeapon.QEquipIndex());
                    ptargetActor->SetSelectedSpell(ptargetActor->GetMagicCastingSource(arEquippedWeapon.QEquipIndex()), penchantment);
                }
                uiequipMask |= 1 << arEquippedWeapon.QEquipIndex().QIndex();
                return BSContainer::Continue;
            });

            if (uiequipMask > 1 && !(uiequipMask & 1))
                SetActorValues(&ActorValue::QLEFT_WEAPON_SPEED_MULT(), nullptr);
            else if (uiequipMask == 1)
                SetActorValues(&ActorValue::QWEAPON_SPEED_MULT(), nullptr);
            else
                SetActorValues(&ActorValue::QWEAPON_SPEED_MULT(), &ActorValue::QLEFT_WEAPON_SPEED_MULT());
            return true;
        }
    }
    return false;
}

namespace {

ActiveEffectFactory::AutoAERegistrar enhanceWeaponRegistrar(EffectArchetypes::ENHANCE_WEAPON, EnhanceWeaponEffect::Instantiate,
    EnhanceWeaponEffect::CheckCast, CheckEnhanceWeaponTarget);

}  // namespace
