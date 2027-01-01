#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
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

BGSDefaultObject PowerArmorLinkedFurnitureKeywordDO_SC("PowerArmorLinkedFurnitureKeyword_DO", KYWD_ID,
                                                       "Keyword that marks the link from an actor to the power armor furniture they are using or will use");

BGSDefaultObject BatteryKeywordDO_SC("PowerArmorBatteryKeyword_DO", KYWD_ID, "Keyword used to identify power armor battery misc objects");

BGSDefaultObject FurnitureKeywordDO_SC("PowerArmorKeyword_DO", KYWD_ID,
                                       "Keyword present on furniture that when activated causes a special race swap to occur on the activator");

BGSDefaultObject PipboyLightOverrideKeywordDO_SC("PipboyLightOverrideKeyword_DO", KYWD_ID,
                                                 "Keyword that if present on an actor specifies the actor uses the pipboy override light");

BGSDefaultObject ArmorKeywordDO_SC("PowerArmorArmorKeyword_DO", KYWD_ID,
                                   "Keyword found on armor made to be worn over the power armor frame");

BGSDefaultObject FrameKeywordDO_SC("PowerArmorFrameKeyword_DO", KYWD_ID, "Keyword necessary on base power armor frame armor objects");

BGSDefaultObject PreventCoreStealingKeywordDO_SC("PowerArmorPreventCoreStealingKeyword_DO", KYWD_ID,
                                                 "If this keyword is present on an actor's armor the player will be unable to steal their fusion core");

BGSDefaultObject PreventArmorDamage_SC("PowerArmorPreventArmorDamageKeyword_DO", KYWD_ID,
                                       "If this keyword is present on an actor, power armor they wear will never take damage");

BGSDefaultObject PreventExitTriggerKeywordDO_SC("PowerArmorPreventExitTriggerKeyword_DO", KYWD_ID,
                                                "If this keyword is present on a trigger, nobody will be able to exit power armor inside the trigger");

BGSDefaultObject CoreEjectCountdownStartSoundDO_SC("PowerArmorCoreEjectCountdownStartSound_DO", SNDR_ID,
                                                   "Sound played when battery health has reached zero and the core ejection sequence has started");

BGSDefaultObject CoreEjectCountdownSoundDO_SC("PowerArmorCoreCountdownSound_DO", SNDR_ID,
                                              "Sound played with each passing second of the core ejection sequence countdown");

BGSDefaultObject CoreEjectSoundDO_SC("PowerArmorCoreEjectSound_DO", SNDR_ID, "Sound played when fusion core is actually ejected");

BGSDefaultObject PowerDownSoundDO_SC("PowerArmorPowerDownSound_DO", SNDR_ID,
                                     "Sound played after the core has ejected as the armor begins to grind to a halt");

BGSDefaultObject BatteryCritcalSoundDO_SC("PowerArmorBatteryCriticalSound_DO", SNDR_ID,
                                          "Sound played when the battery health becomes critically low");

BGSDefaultObject BatteryRechargeSoundDO_SC("PowerArmorBatteryRechargeSound_DO", SNDR_ID,
                                           "Sound played when the battery charge begins to recharge");

BGSDefaultObject BatteryDrainSoundDO_SC("PowerArmorBatteryDrainSound_DO", SNDR_ID, "Sound played when the battery charge begins to drain");

BGSDefaultObject BatteryMaximumSoundDO_SC("PowerArmorBatteryLevelMaximumSound_DO", SNDR_ID,
                                          "Sound played when the battery charge reaches its maximum");

BGSDefaultObject BatteryDepletedSoundDO_SC("PowerArmorBatteryLevelDepleted_DO", SNDR_ID,
                                           "Sound played when the battery charge is completely depleted");

BGSDefaultObject InteriorHumSoundDO_SC("PowerArmorInteriorHumSound_DO", SNDR_ID, "Looping sound played while in 1st person in power armor");

BGSDefaultObject BatteryAutoLoadSoundDO_SC("PowerArmorBatteryAutoLoadSound_DO", SNDR_ID,
                                           "Sound that plays when a fusion core is automatically inserted after one is completely drained while the user is in power armor");

BGSDefaultObject PowerArmorRaceDO_SC("PowerArmorRace_DO", RACE_ID, "Race used for visuals for actors when they are in power armor");
BGSDefaultObject DefaultFrameDO_SC("PowerArmorDefaultFrameArmor_DO", ARMO_ID, "Default power armor frame armor object");
BGSDefaultObject DefaultFrameFurnitureDO_SC("PowerArmorDefaultFrameFurniture_DO", FURN_ID, "default empty frame furniture");

BGSDefaultObject BatteryDamageRateValueDO_SC("PowerArmorBatteryDamageRateValue_DO", AVIF_ID,
                                             "Rate at which the power armor battery takes damage");

BGSDefaultObject PipboyLightOverrideDO_SC("PipboyLightOverride_DO", LIGH_ID,
                                          "Light used instead of the pipboy light if the PipboyLightOverrideKeyword is present. Used for power armor helmet light");

BGSDefaultObject CombatStyleDO_SC("PowerArmorCombatStyle_DO", CSTY_ID, "Combat style used by all actors while they are inside power armor");
BGSDefaultObject DefaultBatteryObject_SC("PowerArmorDefaultBatteryObject_DO", AMMO_ID, "Default power armor battery object");

BGSDefaultObject InteriorSoundCategorySnapshot("PowerArmorInteriorSoundCategorySnapshot_DO", SCSN_ID,
                                               "Sound category snapshot applied when in 1st person in power armor");

BGSDefaultObject FusionCoreLaunchPerkDO_SC("PowerArmorFusionCoreLaunchPerk_DO", PERK_ID,
                                           "Perk that allows the player to fire the fusion core out the back of his power armor like a weapon");

BGSDefaultObject FusionCoreLaunchWeaponDO_SC("PowerArmorFusionCoreLaunchWeapon_DO", WEAP_ID,
                                             "Weapon used to fire the fusion core out of the back of the power armor");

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
