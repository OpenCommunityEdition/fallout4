#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/magic/dualvaluemodifiereffect.h"
#include "game/magic/enhanceweaponeffect.local.h"
#include "game/magic/valuemodifiereffect.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> sMagicEnhanceWeaponNoWeapon;
extern SettingT<GameSettingCollection> sMagicEnhanceWeaponWeaponEnchanted;

EnhanceWeaponEffect::EnhanceWeaponEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : DualValueModifierEffect(apCaster,
                                         apSpell, apEffect), pSecondaryActorValue(0) {}

void EnhanceWeaponEffect::Start() {
    if (!SetWeaponEnchantment())
        Dispel(true);
    else
        ValueModifierEffect::Start();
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
    if (QEffectSetting()->QAssociatedForm() && QEffectSetting()->QAssociatedForm()->GetFormTypeAsChar() == 24)
        return static_cast<EnchantmentItem *>(QEffectSetting()->QAssociatedForm());
    return 0;
}
