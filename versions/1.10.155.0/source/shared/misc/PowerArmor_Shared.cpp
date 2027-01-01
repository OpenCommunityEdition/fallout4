#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectweap.h"

namespace PowerArmor { extern BGSDefaultObject PowerArmorLinkedFurnitureKeywordDO_SC; }
namespace PowerArmor { extern BGSDefaultObject BatteryKeywordDO_SC; }
namespace PowerArmor { extern BGSDefaultObject FurnitureKeywordDO_SC; }
namespace PowerArmor { extern BGSDefaultObject PipboyLightOverrideKeywordDO_SC; }
namespace PowerArmor { extern BGSDefaultObject ArmorKeywordDO_SC; }
namespace PowerArmor { extern BGSDefaultObject FrameKeywordDO_SC; }
namespace PowerArmor { extern BGSDefaultObject PreventCoreStealingKeywordDO_SC; }
namespace PowerArmor { extern BGSDefaultObject PreventArmorDamage_SC; }
namespace PowerArmor { extern BGSDefaultObject PreventExitTriggerKeywordDO_SC; }
namespace PowerArmor { extern BGSDefaultObject CoreEjectCountdownStartSoundDO_SC; }
namespace PowerArmor { extern BGSDefaultObject CoreEjectCountdownSoundDO_SC; }
namespace PowerArmor { extern BGSDefaultObject CoreEjectSoundDO_SC; }
namespace PowerArmor { extern BGSDefaultObject PowerDownSoundDO_SC; }
namespace PowerArmor { extern BGSDefaultObject BatteryCritcalSoundDO_SC; }
namespace PowerArmor { extern BGSDefaultObject BatteryRechargeSoundDO_SC; }
namespace PowerArmor { extern BGSDefaultObject BatteryDrainSoundDO_SC; }
namespace PowerArmor { extern BGSDefaultObject BatteryMaximumSoundDO_SC; }
namespace PowerArmor { extern BGSDefaultObject BatteryDepletedSoundDO_SC; }
namespace PowerArmor { extern BGSDefaultObject InteriorHumSoundDO_SC; }
namespace PowerArmor { extern BGSDefaultObject BatteryAutoLoadSoundDO_SC; }
namespace PowerArmor { extern BGSDefaultObject PowerArmorRaceDO_SC; }
namespace PowerArmor { extern BGSDefaultObject PipboyLightOverrideDO_SC; }
namespace PowerArmor { extern BGSDefaultObject DefaultFrameDO_SC; }
namespace PowerArmor { extern BGSDefaultObject DefaultFrameFurnitureDO_SC; }
namespace PowerArmor { extern BGSDefaultObject BatteryDamageRateValueDO_SC; }
namespace PowerArmor { extern BGSDefaultObject CombatStyleDO_SC; }
namespace PowerArmor { extern BGSDefaultObject DefaultBatteryObject_SC; }
namespace PowerArmor { extern BGSDefaultObject InteriorSoundCategorySnapshot; }
namespace PowerArmor { extern BGSDefaultObject FusionCoreLaunchPerkDO_SC; }
namespace PowerArmor { extern BGSDefaultObject FusionCoreLaunchWeaponDO_SC; }

namespace PowerArmor {

SettingT<GameSettingCollection> fWorkbenchMaxPowerArmorDistance("fPowerArmorWorkbenchMaxPowerArmorDistance:General", 500.0f);

BGSKeyword *GetLinkedFurnitureKeyword() {
    if (PowerArmorLinkedFurnitureKeywordDO_SC.QForm() && PowerArmorLinkedFurnitureKeywordDO_SC.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<BGSKeyword *>(PowerArmorLinkedFurnitureKeywordDO_SC.QForm());
    return 0;
}

BGSKeyword *GetBatteryKeyword() {
    if (BatteryKeywordDO_SC.QForm() && BatteryKeywordDO_SC.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<BGSKeyword *>(BatteryKeywordDO_SC.QForm());
    return 0;
}

BGSKeyword *GetFurnitureKeyword() {
    if (FurnitureKeywordDO_SC.QForm() && FurnitureKeywordDO_SC.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<BGSKeyword *>(FurnitureKeywordDO_SC.QForm());
    return 0;
}

BGSKeyword *GetPipboyLightOverrideKeyword() {
    if (PipboyLightOverrideKeywordDO_SC.QForm() && PipboyLightOverrideKeywordDO_SC.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<BGSKeyword *>(PipboyLightOverrideKeywordDO_SC.QForm());
    return 0;
}

BGSKeyword *GetArmorKeyword() {
    if (ArmorKeywordDO_SC.QForm() && ArmorKeywordDO_SC.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<BGSKeyword *>(ArmorKeywordDO_SC.QForm());
    return 0;
}

BGSKeyword *GetFrameKeyword() {
    if (FrameKeywordDO_SC.QForm() && FrameKeywordDO_SC.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<BGSKeyword *>(FrameKeywordDO_SC.QForm());
    return 0;
}

BGSKeyword *GetPreventCoreStealingKeyword() {
    if (PreventCoreStealingKeywordDO_SC.QForm() && PreventCoreStealingKeywordDO_SC.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<BGSKeyword *>(PreventCoreStealingKeywordDO_SC.QForm());
    return 0;
}

BGSKeyword *GetPreventArmorDamageKeyword() {
    if (PreventArmorDamage_SC.QForm() && PreventArmorDamage_SC.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<BGSKeyword *>(PreventArmorDamage_SC.QForm());
    return 0;
}

BGSKeyword *GetPreventExitTriggerKeyword() {
    if (PreventExitTriggerKeywordDO_SC.QForm() && PreventExitTriggerKeywordDO_SC.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<BGSKeyword *>(PreventExitTriggerKeywordDO_SC.QForm());
    return 0;
}

BGSSoundDescriptorForm *GetCoreEjectCountdownStartSound() {
    if (CoreEjectCountdownStartSoundDO_SC.QForm() && CoreEjectCountdownStartSoundDO_SC.QForm()->GetFormTypeAsChar() == -124)
        return static_cast<BGSSoundDescriptorForm *>(CoreEjectCountdownStartSoundDO_SC.QForm());
    return 0;
}

BGSSoundDescriptorForm *GetCoreEjectCountdownSound() {
    if (CoreEjectCountdownSoundDO_SC.QForm() && CoreEjectCountdownSoundDO_SC.QForm()->GetFormTypeAsChar() == -124)
        return static_cast<BGSSoundDescriptorForm *>(CoreEjectCountdownSoundDO_SC.QForm());
    return 0;
}

BGSSoundDescriptorForm *GetCoreEjectSound() {
    if (CoreEjectSoundDO_SC.QForm() && CoreEjectSoundDO_SC.QForm()->GetFormTypeAsChar() == -124)
        return static_cast<BGSSoundDescriptorForm *>(CoreEjectSoundDO_SC.QForm());
    return 0;
}

BGSSoundDescriptorForm *GetPowerDownSoundSound() {
    if (PowerDownSoundDO_SC.QForm() && PowerDownSoundDO_SC.QForm()->GetFormTypeAsChar() == -124)
        return static_cast<BGSSoundDescriptorForm *>(PowerDownSoundDO_SC.QForm());
    return 0;
}

BGSSoundDescriptorForm *GetBatteryCriticalSound() {
    if (BatteryCritcalSoundDO_SC.QForm() && BatteryCritcalSoundDO_SC.QForm()->GetFormTypeAsChar() == -124)
        return static_cast<BGSSoundDescriptorForm *>(BatteryCritcalSoundDO_SC.QForm());
    return 0;
}

BGSSoundDescriptorForm *GetBatteryRechargeSound() {
    if (BatteryRechargeSoundDO_SC.QForm() && BatteryRechargeSoundDO_SC.QForm()->GetFormTypeAsChar() == -124)
        return static_cast<BGSSoundDescriptorForm *>(BatteryRechargeSoundDO_SC.QForm());
    return 0;
}

BGSSoundDescriptorForm *GetBatteryDrainSound() {
    if (BatteryDrainSoundDO_SC.QForm() && BatteryDrainSoundDO_SC.QForm()->GetFormTypeAsChar() == -124)
        return static_cast<BGSSoundDescriptorForm *>(BatteryDrainSoundDO_SC.QForm());
    return 0;
}

BGSSoundDescriptorForm *GetBatteryMaximumSound() {
    if (BatteryMaximumSoundDO_SC.QForm() && BatteryMaximumSoundDO_SC.QForm()->GetFormTypeAsChar() == -124)
        return static_cast<BGSSoundDescriptorForm *>(BatteryMaximumSoundDO_SC.QForm());
    return 0;
}

BGSSoundDescriptorForm *GetBatteryDepletedSound() {
    if (BatteryDepletedSoundDO_SC.QForm() && BatteryDepletedSoundDO_SC.QForm()->GetFormTypeAsChar() == -124)
        return static_cast<BGSSoundDescriptorForm *>(BatteryDepletedSoundDO_SC.QForm());
    return 0;
}

BGSSoundDescriptorForm *GetInteriorHumSound() {
    if (InteriorHumSoundDO_SC.QForm() && InteriorHumSoundDO_SC.QForm()->GetFormTypeAsChar() == -124)
        return static_cast<BGSSoundDescriptorForm *>(InteriorHumSoundDO_SC.QForm());
    return 0;
}

BGSSoundDescriptorForm *GetBatteryAutoLoadSound() {
    if (BatteryAutoLoadSoundDO_SC.QForm() && BatteryAutoLoadSoundDO_SC.QForm()->GetFormTypeAsChar() == -124)
        return static_cast<BGSSoundDescriptorForm *>(BatteryAutoLoadSoundDO_SC.QForm());
    return 0;
}

TESRace *GetPowerArmorRace() {
    if (PowerArmorRaceDO_SC.QForm() && PowerArmorRaceDO_SC.QForm()->GetFormTypeAsChar() == 17)
        return static_cast<TESRace *>(PowerArmorRaceDO_SC.QForm());
    return 0;
}

TESObjectLIGH *GetPipboyLightOverride() {
    if (PipboyLightOverrideDO_SC.QForm() && PipboyLightOverrideDO_SC.QForm()->GetFormTypeAsChar() == 34)
        return static_cast<TESObjectLIGH *>(PipboyLightOverrideDO_SC.QForm());
    return 0;
}

TESObjectARMO *GetDefaultFrame() {
    if (DefaultFrameDO_SC.QForm() && DefaultFrameDO_SC.QForm()->GetFormTypeAsChar() == 29)
        return static_cast<TESObjectARMO *>(DefaultFrameDO_SC.QForm());
    return 0;
}

TESFurniture *GetDefaultFrameFurniture() {
    if (DefaultFrameFurnitureDO_SC.QForm() && DefaultFrameFurnitureDO_SC.QForm()->GetFormTypeAsChar() == 42)
        return static_cast<TESFurniture *>(DefaultFrameFurnitureDO_SC.QForm());
    return 0;
}

ActorValueInfo *GetBatteryDamageRateValue() {
    if (BatteryDamageRateValueDO_SC.QForm() && BatteryDamageRateValueDO_SC.QForm()->GetFormTypeAsChar() == 98)
        return static_cast<ActorValueInfo *>(BatteryDamageRateValueDO_SC.QForm());
    return 0;
}

TESCombatStyle *GetCombatStyle() {
    if (CombatStyleDO_SC.QForm() && CombatStyleDO_SC.QForm()->GetFormTypeAsChar() == 83)
        return static_cast<TESCombatStyle *>(CombatStyleDO_SC.QForm());
    return 0;
}

TESAmmo *GetDefaultBatteryObject() {
    if (DefaultBatteryObject_SC.QForm() && DefaultBatteryObject_SC.QForm()->GetFormTypeAsChar() == 44)
        return static_cast<TESAmmo *>(DefaultBatteryObject_SC.QForm());
    return 0;
}

BGSSoundCategorySnapshot *GetInteriorSoundCategorySnapshot() {
    if (InteriorSoundCategorySnapshot.QForm() && InteriorSoundCategorySnapshot.QForm()->GetFormTypeAsChar() == -104)
        return static_cast<BGSSoundCategorySnapshot *>(InteriorSoundCategorySnapshot.QForm());
    return 0;
}

BGSPerk *GetFusionCoreLaunchPerk() {
    if (FusionCoreLaunchPerkDO_SC.QForm() && FusionCoreLaunchPerkDO_SC.QForm()->GetFormTypeAsChar() == 95)
        return static_cast<BGSPerk *>(FusionCoreLaunchPerkDO_SC.QForm());
    return 0;
}

TESObjectWEAP *GetFusionCoreLaunchWeapon() {
    if (FusionCoreLaunchWeaponDO_SC.QForm() && FusionCoreLaunchWeaponDO_SC.QForm()->GetFormTypeAsChar() == 43)
        return static_cast<TESObjectWEAP *>(FusionCoreLaunchWeaponDO_SC.QForm());
    return 0;
}

}  // namespace PowerArmor
