#include <float.h>
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bscore/memorymanager.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsblockbashdata.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarma.h"
#include "shared/tesforms/objects/tesobjectarmo.h"

namespace BGSTypedFormValuePair { void ModValues(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> *&arpPairs, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> *apOrigPairs, unsigned char acRank); }
namespace BGSTypedFormValuePair { void Clear(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&); }
BaseFormComponent *GetComponentsARMO(TESForm *, unsigned int);

namespace {

void ModKeywords(TESObjectARMO::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                 unsigned char acRank) {
    BGSKeywordForm::ModKeywords(arData, arMod, apObj, acRank);
}

void ModDamageTypes(TESObjectARMO::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    BGSTypedFormValuePair::ModValues(arData.pDamageTypesA, arMod, apObj,
        static_cast<const TESObjectARMO::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->pDamageTypesA,
        acRank);
}

bool GetDamageTypes(const TESObjectARMO::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pDamageTypesA = arData.pDamageTypesA;
    arDest.eOP = BGSMod::Filter::OP_PAIRS;
    arDest.uValue.c = reinterpret_cast<const char *>(pDamageTypesA);
    return true;
}

void ModActorValues(TESObjectARMO::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    BGSTypedFormValuePair::ModValues(arData.pActorValuesA, arMod, apObj,
        static_cast<const TESObjectARMO::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->pActorValuesA,
        acRank);
}

RegisterComponentAccessFunction ARMOregister(29, GetComponentsARMO);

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

bool GetfWeight(const TESObjectARMO::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fWeight = arData.fWeight;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fWeight;
    return true;
}

void ModfWeight(TESObjectARMO::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    if (apObj) {
        if (const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())
            basedata = static_cast<const TESObjectARMO::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fWeight;
        else
            basedata = 0.0f;
    } else {
        basedata = 0.0f;
    }
    float xmm = arData.fWeight;
    arData.fWeight = arMod.StepValue(xmm, basedata, acRank);
}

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

void ModusRating(TESObjectARMO::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    unsigned short other;
    if (apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())
        other = static_cast<const TESObjectARMO::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->usRating;
    else
        other = 0;
    arData.usRating = arMod.StepValue(arData.usRating, other, acRank);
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

bool GetfColorRemappingIndex(const TESObjectARMO::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fColorRemappingIndex = arData.fColorRemappingIndex;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fColorRemappingIndex;
    return true;
}

void ModfColorRemappingIndex(TESObjectARMO::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    arData.fColorRemappingIndex = arMod.StepValue(arData.fColorRemappingIndex, apObj
        && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData() ? static_cast<const TESObjectARMO::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fColorRemappingIndex : 0.0f, acRank);
}

void TESObjectARMO::Copy(TESForm *apCopy) {
    if (apCopy && apCopy->GetFormTypeAsChar() == 29) {
        CopyAllComponents(apCopy);
        CopyHelper(static_cast<TESObjectARMO *>(apCopy));
        pTemplate = static_cast<TESObjectARMO *>(apCopy)->pTemplate;
    }
}

bool TESObjectARMO::UseArmor(TESRace *apRace) {
    bool bret = false;
    for (unsigned int i = 0; i < ModelArray.QSize() && !bret; ++i) {
        TESObjectARMA *item = (&ModelArray.GetFirst())[i].QArmorAddon();
        if (item && item->UseModel(apRace))
            bret = true;
        else
            bret = false;
    }
    return bret;
}

bool TESObjectARMO::GetShield(BIPED_OBJECT aeShieldObject) const {
    return FillsBipedSlot(aeShieldObject);
}

BGSKeyword *TESObjectARMO::GetDefaultKeyword() const {
    return static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_TYPEKEY_ARMO));
}

float TESObjectARMO::GetDesirability(TBO_InstanceData *apInstanceData, const TESForm *apUser) const {
    if (apUser && apUser->GetFormTypeAsChar() == 65)
        return apUser->GetDesirability(apInstanceData, this);
    return static_cast<float>(data.usRating);
}

TESObjectARMO::InstanceData::InstanceData() : pEnchantments(0), pMaterialSwapA(0), pBlockBashData(0), pKeywords(0), pDamageTypesA(0),
                                          pActorValuesA(0), fWeight(0.0f), fColorRemappingIndex(FLT_MAX), uiValue(0), uiHealth(0),
                                          eStaggerRating(STAGGER_NONE), usRating(0), usIndex(0) {}

void TESObjectARMO::InstanceData::Clear() {
    DeleteBlockBashData();
    DeleteEnchantmentArray();
    DeleteMaterialSwapArray();
    DeleteKeywordData();
    BGSTypedFormValuePair::Clear(pDamageTypesA);
    BGSTypedFormValuePair::Clear(pActorValuesA);
}

BGSKeywordForm *TESObjectARMO::InstanceData::GetKeywordData() const {
    return pKeywords;
}

void TESObjectARMO::InstanceData::CreateKeywordData() {
    DeleteKeywordData();
    pKeywords = new BGSKeywordForm;
}

void TESObjectARMO::InstanceData::DeleteKeywordData() {
    delete pKeywords;
    pKeywords = 0;
}

BGSBlockBashData *TESObjectARMO::InstanceData::GetBlockBashData() const {
    return pBlockBashData;
}

void TESObjectARMO::InstanceData::CreateBlockBashData() {
    DeleteBlockBashData();
    pBlockBashData = new BGSBlockBashData;
}

void TESObjectARMO::InstanceData::DeleteBlockBashData() {
    delete pBlockBashData;
    pBlockBashData = 0;
}

BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *TESObjectARMO::InstanceData::GetEnchantmentArray() const {
    return pEnchantments;
}

BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> *TESObjectARMO::InstanceData::GetMaterialSwapArray() const {
    return pMaterialSwapA;
}

float TESObjectARMO::InstanceData::GetWeight() const {
    return fWeight;
}

int TESObjectARMO::InstanceData::GetValue() const {
    return uiValue;
}

unsigned int TESObjectARMO::InstanceData::GetHealth() const {
    return uiHealth;
}

float TESObjectARMO::InstanceData::GetColorRemappingIndex() const {
    return fColorRemappingIndex;
}

TBO_InstanceData *TESObjectARMO::CreateInstanceData(const TBO_InstanceData *apCopyFrom) const {
    InstanceData *pretdata = new TESObjectARMO::InstanceData;
    if (apCopyFrom)
        *pretdata = *static_cast<const InstanceData *>(apCopyFrom);
    else
        *pretdata = data;
    return pretdata;
}
