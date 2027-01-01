#include <float.h>
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarmo.h"

SettingT<GameSettingCollection> sPropModNameArmoEnchantment("sPropModNameArmoEnchantment", "Enchantment");
SettingT<GameSettingCollection> fPropModScaleArmofWeight("fPropModScaleArmofWeight", 1.0f);
SettingT<GameSettingCollection> sPropModNameArmofWeight("sPropModNameArmofWeight", "fWeight");
SettingT<GameSettingCollection> fPropModScaleArmouiValue("fPropModScaleArmouiValue", 1.0f);
SettingT<GameSettingCollection> sPropModNameArmouiValue("sPropModNameArmouiValue", "uiValue");
SettingT<GameSettingCollection> fPropModScaleArmouiHealth("fPropModScaleArmouiHealth", 1.0f);
SettingT<GameSettingCollection> sPropModNameArmouiHealth("sPropModNameArmouiHealth", "uiHealth");
SettingT<GameSettingCollection> fPropModScaleArmousRating("fPropModScaleArmousRating", 1.0f);
SettingT<GameSettingCollection> sPropModNameArmousRating("sPropModNameArmousRating", "usRating");
SettingT<GameSettingCollection> fPropModScaleArmousIndex("fPropModScaleArmousIndex", 1.0f);
SettingT<GameSettingCollection> sPropModNameArmousIndex("sPropModNameArmousIndex", "usIndex");
SettingT<GameSettingCollection> fPropModScaleArmofColorRemappingIndex("fPropModScaleArmofColorRemappingIndex", 1.0f);
SettingT<GameSettingCollection> sPropModNameArmofColorRemappingIndex("sPropModNameArmofColorRemappingIndex", "fColorRemappingIndex");

TESObjectARMO::InstanceData::InstanceData() : pEnchantments(0), pMaterialSwapA(0), pBlockBashData(0), pKeywords(0), pDamageTypesA(0), pActorValuesA(0), fWeight(0.0f), fColorRemappingIndex(FLT_MAX), uiValue(0), uiHealth(0), eStaggerRating(STAGGER_NONE), usRating(0), usIndex(0) {}
