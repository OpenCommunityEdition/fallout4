#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"

namespace GameScript { void CleanupTESObjectREFRBindings(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &); }
namespace GameScript { void CleanupActorBindings(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &); }
namespace GameScript { void CleanupTESQuestBindings(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &); }
namespace GameScript { void CleanupBGSSoundDescriptorFormBindings(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &); }
namespace GameScript { void CleanupDebugBindings(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &); }
namespace GameScript { void ClearTESObjectREFRBindingData(); }
namespace GameScript { bool SaveTESObjectREFRBindingData(BSStorage &); }
namespace GameScript { bool LoadTESObjectREFRBindingData(const BSStorage &); }
namespace GameScript {
void BindTESFormTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindAlchemyItemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSActionTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSAssociationTypeTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSComponentTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSConstructibleObjectTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSEncounterZoneTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSExplosionTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSHazardTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSHeadPartTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSIdleMarkerTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSImpactDataSetTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSInstanceNamingRulesTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSKeywordTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSLocationTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSLocationRefTypeTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSMessageTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSMusicTypeTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSNoteTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSOutfitTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSProjectileTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSReferenceEffectTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSSceneTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSShaderParticleGeometryDataTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSSoundCategoryTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSSoundCategorySnapshotTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSSoundOutputTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSTerminalTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSTalkingActivatorTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSTextureSetTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSVoiceTypeTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindEffectSettingTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindEnchantmentItemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindIngredientItemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindSpellItemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindScrollItemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESAmmoTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESClassTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESCombatStyleTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESEffectShaderTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESFactionTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESFloraTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESFurnitureTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESGlobalTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESIdleFormTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESImageSpaceModifierTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESKeyTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESLevCharacterTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESLevItemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESLevSpellTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESNPCTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectACTITypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectARMOTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectBOOKTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectCELLTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectCONTTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectDOORTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectLIGHTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectMISCTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectREFRTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectSTATTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectWEAPTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESPackageTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESQuestTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESRaceTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESShoutTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSSoundDescriptorFormTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESSoulGemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESTopicTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESTopicInfoTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESWordOfPowerTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindActorTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSBaseAliasTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSRefAliasTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSRefCollectionAliasTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSLocAliasTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindListFormTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindActiveEffectTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESWeatherTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSPerkTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESWorldSpaceTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSMovableStaticTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBSInputEnableLayerTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindActorValueTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindObjectModTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSCameraShotTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindScriptObjectToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindGameToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindUtilityToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindDebugToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindMathToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESFormToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectMISCToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSInstanceNamingRulesToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSKeywordToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSLocationToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSMessageToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSMusicTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSReferenceEffectToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSSceneToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSShaderParticleGeometryDataToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSSoundCategoryToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSSoundCategorySnapshotToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSTerminalToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindEffectSettingToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESEffectShaderToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESFactionToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESFurnitureToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESGlobalToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESImageSpaceModifierToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESLevCharacterToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESLevItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESLevSpellToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESNPCToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectACTIToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectCELLToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectREFRToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESObjectWEAPToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESPackageToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESQuestToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSSoundDescriptorFormToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESTopicToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESTopicInfoToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindActorToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSBaseAliasToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSRefAliasToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSRefCollectionAliasToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSLocAliasToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindListFormToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindSpellItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindScrollItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindActiveEffectToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindTESWeatherToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSPerkToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindIngredientItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindAlchemyItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindEnchantmentItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBGSEncounterZoneToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindBSInputEnableLayerToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
void BindActorValueToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &);
}  // namespace GameScript

namespace GameScript {

void BindEverythingToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    BindTESFormTypeToScript(apVM);
    BindAlchemyItemTypeToScript(apVM);
    BindBGSActionTypeToScript(apVM);
    BindBGSAssociationTypeTypeToScript(apVM);
    BindBGSComponentTypeToScript(apVM);
    BindBGSConstructibleObjectTypeToScript(apVM);
    BindBGSEncounterZoneTypeToScript(apVM);
    BindBGSExplosionTypeToScript(apVM);
    BindBGSHazardTypeToScript(apVM);
    BindBGSHeadPartTypeToScript(apVM);
    BindBGSIdleMarkerTypeToScript(apVM);
    BindBGSImpactDataSetTypeToScript(apVM);
    BindBGSInstanceNamingRulesTypeToScript(apVM);
    BindBGSKeywordTypeToScript(apVM);
    BindBGSLocationTypeToScript(apVM);
    BindBGSLocationRefTypeTypeToScript(apVM);
    BindBGSMessageTypeToScript(apVM);
    BindBGSMusicTypeTypeToScript(apVM);
    BindBGSNoteTypeToScript(apVM);
    BindBGSOutfitTypeToScript(apVM);
    BindBGSProjectileTypeToScript(apVM);
    BindBGSReferenceEffectTypeToScript(apVM);
    BindBGSSceneTypeToScript(apVM);
    BindBGSShaderParticleGeometryDataTypeToScript(apVM);
    BindBGSSoundCategoryTypeToScript(apVM);
    BindBGSSoundCategorySnapshotTypeToScript(apVM);
    BindBGSSoundOutputTypeToScript(apVM);
    BindBGSTerminalTypeToScript(apVM);
    BindBGSTalkingActivatorTypeToScript(apVM);
    BindBGSTextureSetTypeToScript(apVM);
    BindBGSVoiceTypeTypeToScript(apVM);
    BindEffectSettingTypeToScript(apVM);
    BindEnchantmentItemTypeToScript(apVM);
    BindIngredientItemTypeToScript(apVM);
    BindSpellItemTypeToScript(apVM);
    BindScrollItemTypeToScript(apVM);
    BindTESAmmoTypeToScript(apVM);
    BindTESClassTypeToScript(apVM);
    BindTESCombatStyleTypeToScript(apVM);
    BindTESEffectShaderTypeToScript(apVM);
    BindTESFactionTypeToScript(apVM);
    BindTESFloraTypeToScript(apVM);
    BindTESFurnitureTypeToScript(apVM);
    BindTESGlobalTypeToScript(apVM);
    BindTESIdleFormTypeToScript(apVM);
    BindTESImageSpaceModifierTypeToScript(apVM);
    BindTESKeyTypeToScript(apVM);
    BindTESLevCharacterTypeToScript(apVM);
    BindTESLevItemTypeToScript(apVM);
    BindTESLevSpellTypeToScript(apVM);
    BindTESNPCTypeToScript(apVM);
    BindTESObjectACTITypeToScript(apVM);
    BindTESObjectARMOTypeToScript(apVM);
    BindTESObjectBOOKTypeToScript(apVM);
    BindTESObjectCELLTypeToScript(apVM);
    BindTESObjectCONTTypeToScript(apVM);
    BindTESObjectDOORTypeToScript(apVM);
    BindTESObjectLIGHTypeToScript(apVM);
    BindTESObjectMISCTypeToScript(apVM);
    BindTESObjectREFRTypeToScript(apVM);
    BindTESObjectSTATTypeToScript(apVM);
    BindTESObjectWEAPTypeToScript(apVM);
    BindTESPackageTypeToScript(apVM);
    BindTESQuestTypeToScript(apVM);
    BindTESRaceTypeToScript(apVM);
    BindTESShoutTypeToScript(apVM);
    BindBGSSoundDescriptorFormTypeToScript(apVM);
    BindTESSoulGemTypeToScript(apVM);
    BindTESTopicTypeToScript(apVM);
    BindTESTopicInfoTypeToScript(apVM);
    BindTESWordOfPowerTypeToScript(apVM);
    BindActorTypeToScript(apVM);
    BindBGSBaseAliasTypeToScript(apVM);
    BindBGSRefAliasTypeToScript(apVM);
    BindBGSRefCollectionAliasTypeToScript(apVM);
    BindBGSLocAliasTypeToScript(apVM);
    BindListFormTypeToScript(apVM);
    BindActiveEffectTypeToScript(apVM);
    BindTESWeatherTypeToScript(apVM);
    BindBGSPerkTypeToScript(apVM);
    BindTESWorldSpaceTypeToScript(apVM);
    BindBGSMovableStaticTypeToScript(apVM);
    BindBSInputEnableLayerTypeToScript(apVM);
    BindActorValueTypeToScript(apVM);
    BindObjectModTypeToScript(apVM);
    BindBGSCameraShotTypeToScript(apVM);

    BindScriptObjectToScript(apVM);
    BindGameToScript(apVM);
    BindUtilityToScript(apVM);
    BindDebugToScript(apVM);
    BindMathToScript(apVM);
    BindTESFormToScript(apVM);
    BindTESObjectMISCToScript(apVM);
    BindBGSInstanceNamingRulesToScript(apVM);
    BindBGSKeywordToScript(apVM);
    BindBGSLocationToScript(apVM);
    BindBGSMessageToScript(apVM);
    BindBGSMusicTypeToScript(apVM);
    BindBGSReferenceEffectToScript(apVM);
    BindBGSSceneToScript(apVM);
    BindBGSShaderParticleGeometryDataToScript(apVM);
    BindBGSSoundCategoryToScript(apVM);
    BindBGSSoundCategorySnapshotToScript(apVM);
    BindBGSTerminalToScript(apVM);
    BindEffectSettingToScript(apVM);
    BindTESEffectShaderToScript(apVM);
    BindTESFactionToScript(apVM);
    BindTESFurnitureToScript(apVM);
    BindTESGlobalToScript(apVM);
    BindTESImageSpaceModifierToScript(apVM);
    BindTESLevCharacterToScript(apVM);
    BindTESLevItemToScript(apVM);
    BindTESLevSpellToScript(apVM);
    BindTESNPCToScript(apVM);
    BindTESObjectACTIToScript(apVM);
    BindTESObjectCELLToScript(apVM);
    BindTESObjectREFRToScript(apVM);
    BindTESObjectWEAPToScript(apVM);
    BindTESPackageToScript(apVM);
    BindTESQuestToScript(apVM);
    BindBGSSoundDescriptorFormToScript(apVM);
    BindTESTopicToScript(apVM);
    BindTESTopicInfoToScript(apVM);
    BindActorToScript(apVM);
    BindBGSBaseAliasToScript(apVM);
    BindBGSRefAliasToScript(apVM);
    BindBGSRefCollectionAliasToScript(apVM);
    BindBGSLocAliasToScript(apVM);
    BindListFormToScript(apVM);
    BindSpellItemToScript(apVM);
    BindScrollItemToScript(apVM);
    BindActiveEffectToScript(apVM);
    BindTESWeatherToScript(apVM);
    BindBGSPerkToScript(apVM);
    BindIngredientItemToScript(apVM);
    BindAlchemyItemToScript(apVM);
    BindEnchantmentItemToScript(apVM);
    BindBGSEncounterZoneToScript(apVM);
    BindBSInputEnableLayerToScript(apVM);
    BindActorValueToScript(apVM);
}

void CleanupAllBindings(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &apVM) {
    CleanupTESObjectREFRBindings(apVM);
    CleanupActorBindings(apVM);
    CleanupTESQuestBindings(apVM);
    CleanupBGSSoundDescriptorFormBindings(apVM);
    CleanupDebugBindings(apVM);
}

void ClearAllBindingData() {
    ClearTESObjectREFRBindingData();
}

bool SaveAllBindingData(BSStorage &arkStorage) {
    return SaveTESObjectREFRBindingData(arkStorage);
}

bool LoadAllBindingData(const BSStorage &akStorage) {
    return LoadTESObjectREFRBindingData(akStorage);
}

}  // namespace GameScript
