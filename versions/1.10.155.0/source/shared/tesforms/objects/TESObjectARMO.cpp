#include <float.h>
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/bgsblockbashdata.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarmo.h"

namespace {

void ModKeywords(TESObjectARMO::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                 unsigned char acRank) {
    BGSKeywordForm::ModKeywords(arData, arMod, apObj, acRank);
}

bool GetDamageTypes(const TESObjectARMO::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pDamageTypesA = arData.pDamageTypesA;
    arDest.eOP = BGSMod::Filter::OP_PAIRS;
    arDest.uValue.c = reinterpret_cast<const char *>(pDamageTypesA);
    return true;
}

bool GetActorValues(const TESObjectARMO::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pActorValuesA = arData.pActorValuesA;
    arDest.eOP = BGSMod::Filter::OP_PAIRS;
    arDest.uValue.c = reinterpret_cast<const char *>(pActorValuesA);
    return true;
}

void ModEnchantments(TESObjectARMO::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                     unsigned char acRank) {
    EnchantmentItem::ModEnchantments(arData, arMod, apObj, acRank);
}

void ModMaterialSwaps(TESObjectARMO::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                      unsigned char acRank) {
    BGSMaterialSwap::ModMaterialSwaps(arData, arMod, apObj, acRank);
}

void ModBlockBashImpactData(TESObjectARMO::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                            unsigned char acRank) {
    BGSBlockBashData::ModBlockBashImpactData(arData, arMod, apObj, acRank);
}

void ModBlockBashMaterial(TESObjectARMO::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                          unsigned char acRank) {
    BGSBlockBashData::ModBlockBashMaterial(arData, arMod, apObj, acRank);
}

}  // namespace

SettingT<GameSettingCollection> sPropModNameArmoEnchantment("sPropModNameArmoEnchantment", "Enchantment");
SettingT<GameSettingCollection> fPropModScaleArmofWeight("fPropModScaleArmofWeight", 1.0f);
SettingT<GameSettingCollection> sPropModNameArmofWeight("sPropModNameArmofWeight", "fWeight");
SettingT<GameSettingCollection> fPropModScaleArmouiValue("fPropModScaleArmouiValue", 1.0f);
SettingT<GameSettingCollection> sPropModNameArmouiValue("sPropModNameArmouiValue", "uiValue");

bool GetuiValue(const TESObjectARMO::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiValue = arData.uiValue;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = uiValue;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleArmouiHealth("fPropModScaleArmouiHealth", 1.0f);
SettingT<GameSettingCollection> sPropModNameArmouiHealth("sPropModNameArmouiHealth", "uiHealth");

bool GetuiHealth(const TESObjectARMO::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiHealth = arData.uiHealth;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = uiHealth;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleArmousRating("fPropModScaleArmousRating", 1.0f);
SettingT<GameSettingCollection> sPropModNameArmousRating("sPropModNameArmousRating", "usRating");

bool GetusRating(const TESObjectARMO::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned short usRating = arData.usRating;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = usRating;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleArmousIndex("fPropModScaleArmousIndex", 1.0f);
SettingT<GameSettingCollection> sPropModNameArmousIndex("sPropModNameArmousIndex", "usIndex");

bool GetusIndex(const TESObjectARMO::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned short usIndex = arData.usIndex;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = usIndex;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleArmofColorRemappingIndex("fPropModScaleArmofColorRemappingIndex", 1.0f);
SettingT<GameSettingCollection> sPropModNameArmofColorRemappingIndex("sPropModNameArmofColorRemappingIndex", "fColorRemappingIndex");

TESObjectARMO::InstanceData::InstanceData() : pEnchantments(0), pMaterialSwapA(0), pBlockBashData(0), pKeywords(0), pDamageTypesA(0),
                                          pActorValuesA(0), fWeight(0.0f), fColorRemappingIndex(FLT_MAX), uiValue(0), uiHealth(0),
                                          eStaggerRating(STAGGER_NONE), usRating(0), usIndex(0) {}
