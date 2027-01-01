#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscrapset.h"
#include "bscore/bsttuple.h"
#include "bsmain/xinisetting.h"
#include "shared/formcomponents/bgsblockbashdata.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"
#include "shared/tesforms/objects/bgsaimmodel.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/objects/tesobjectweap.local.h"

namespace WeaponProperties { namespace {

void ModKeywords(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                 unsigned char acRank) {
    BGSKeywordForm::ModKeywords(arData, arMod, apObj, acRank);
}

bool GetDamageTypes(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pDamageTypesA = arData.pDamageTypesA;
    arDest.eOP = BGSMod::Filter::OP_PAIRS;
    arDest.uValue.c = reinterpret_cast<const char *>(pDamageTypesA);
    return true;
}

bool GetActorValues(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pActorValuesA = arData.pActorValuesA;
    arDest.eOP = BGSMod::Filter::OP_PAIRS;
    arDest.uValue.c = reinterpret_cast<const char *>(pActorValuesA);
    return true;
}

void ModEnchantments(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                     unsigned char acRank) {
    EnchantmentItem::ModEnchantments(arData, arMod, apObj, acRank);
}

void ModMaterialSwaps(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                      unsigned char acRank) {
    BGSMaterialSwap::ModMaterialSwaps(arData, arMod, apObj, acRank);
}

}}  // namespace WeaponProperties

SettingT<INISettingCollection> bLaserSights("bLaserSights:Combat", false);
SettingT<INISettingCollection> bAimSights("bAimSights:Combat", false);
SettingT<INISettingCollection> bForceNPCsUseAmmo("bForceNPCsUseAmmo:Combat", false);
SettingT<INISettingCollection> f1PArrowTiltUpAngle("f1PArrowTiltUpAngle:Combat", 2.0f);
SettingT<INISettingCollection> f3PArrowTiltUpAngle("f3PArrowTiltUpAngle:Combat", 2.5f);

namespace WeaponProperties { namespace {

void ModBlockBashImpactData(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                            unsigned char acRank) {
    BGSBlockBashData::ModBlockBashImpactData(arData, arMod, apObj, acRank);
}

void ModBlockBashMaterial(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                          unsigned char acRank) {
    BGSBlockBashData::ModBlockBashMaterial(arData, arMod, apObj, acRank);
}

}}  // namespace WeaponProperties

namespace WeaponUtils { namespace {

CollectCalculationIdentifiers::CollectCalculationIdentifiers(BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA,
                                                             const BSScrapArray<const IKeywordFormBase *> &arRaceKeywordBaseA) :
                                                             rImportantIdentifiersA(arImportantIdentifiersA),
                                                             rRaceKeywordBaseA(arRaceKeywordBaseA) {}

}}  // namespace WeaponUtils

namespace WeaponProperties {

SettingT<GameSettingCollection> fPropModScaleWeapfSpeed("fPropModScaleWeapfSpeed", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfSpeed("sPropModNameWeapfSpeed", "fSpeed");
SettingT<GameSettingCollection> fPropModScaleWeapfReloadSpeed("fPropModScaleWeapfReloadSpeed", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfReloadSpeed("sPropModNameWeapfReloadSpeed", "fReloadSpeed");
SettingT<GameSettingCollection> fPropModScaleWeapfReach("fPropModScaleWeapfReach", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfReach("sPropModNameWeapfReach", "fReach");
SettingT<GameSettingCollection> fPropModScaleWeapfMinRange("fPropModScaleWeapfMinRange", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfMinRange("sPropModNameWeapfMinRange", "fMinRange");
SettingT<GameSettingCollection> fPropModScaleWeapfMaxRange("fPropModScaleWeapfMaxRange", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfMaxRange("sPropModNameWeapfMaxRange", "fMaxRange");
SettingT<GameSettingCollection> fPropModScaleWeapfAttackDelaySec("fPropModScaleWeapfAttackDelaySec", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAttackDelaySec("sPropModNameWeapfAttackDelaySec", "fAttackDelaySec");
SettingT<GameSettingCollection> fPropModScaleWeapfDamageToWeaponMult("fPropModScaleWeapfDamageToWeaponMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfDamageToWeaponMult("sPropModNameWeapfDamageToWeaponMult", "fDamageToWeaponMult");

bool GetfDamageToWeaponMult(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fDamageToWeaponMult = arData.fDamageToWeaponMult;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fDamageToWeaponMult;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleWeapfOutOfRangeDamageMult("fPropModScaleWeapfOutOfRangeDamageMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfOutOfRangeDamageMult("sPropModNameWeapfOutOfRangeDamageMult", "fOutOfRangeDamageMult");
SettingT<GameSettingCollection> fPropModScaleWeapfSecondaryDamage("fPropModScaleWeapfSecondaryDamage", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfSecondaryDamage("sPropModNameWeapfSecondaryDamage", "fSecondaryDamage");
SettingT<GameSettingCollection> fPropModScaleWeapfCriticalChargeBonus("fPropModScaleWeapfCriticalChargeBonus", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfCriticalChargeBonus("sPropModNameWeapfCriticalChargeBonus", "fCriticalChargeBonus");
SettingT<GameSettingCollection> fPropModScaleWeapeHitBehavior("fPropModScaleWeapeHitBehavior", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapeHitBehavior("sPropModNameWeapeHitBehavior", "eHitBehavior");

bool GeteHitBehavior(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    WEAPONHITBEHAVIOR eHitBehavior = arData.eHitBehavior;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = eHitBehavior;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleWeapusRank("fPropModScaleWeapusRank", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapusRank("sPropModNameWeapusRank", "usRank");

bool GetusRank(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned short usRank = arData.usRank;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = usRank;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleWeapusAmmoCapacity("fPropModScaleWeapusAmmoCapacity", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapusAmmoCapacity("sPropModNameWeapusAmmoCapacity", "usAmmoCapacity");

bool GetusAmmoCapacity(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned short usAmmoCapacity = arData.usAmmoCapacity;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = usAmmoCapacity;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleWeapfCriticalDamageMult("fPropModScaleWeapfCriticalDamageMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfCriticalDamageMult("sPropModNameWeapfCriticalDamageMult", "fCriticalDamageMult");
SettingT<GameSettingCollection> fPropModScaleWeapeType("fPropModScaleWeapeType", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapeType("sPropModNameWeapeType", "eType");

bool GeteType(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    char cType = arData.eType;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = cType;
    return true;
}

void ModPlayerOnly(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                   unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 1) != 0, false, aucValue))
        arInstanceData.uiFlags |= 1;
    else
        arInstanceData.uiFlags &= ~0x1;
}

bool GetNPCUseAmmo(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 1) & 1;
    return true;
}

void ModNPCUseAmmo(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                   unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 2) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 2;
    else
        arInstanceData.uiFlags &= ~0x2;
}

bool GetJam(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 2) & 1;
    return true;
}

void ModJam(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
            unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 4) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 4;
    else
        arInstanceData.uiFlags &= ~0x4;
}

bool GetCharge(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 3) & 1;
    return true;
}

void ModCharge(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
               unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 8) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 8;
    else
        arInstanceData.uiFlags &= ~0x8;
}

bool GetChargeAttack(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 9) & 1;
    return true;
}

void ModChargeAttack(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                     unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x200) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x200;
    else
        arInstanceData.uiFlags &= ~0x200;
}

bool GetCrime(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 4) & 1;
    return true;
}

void ModCrime(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
              unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x10) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x10;
    else
        arInstanceData.uiFlags &= ~0x10;
}

bool GetFixedRange(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 5) & 1;
    return true;
}

void ModFixedRange(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                   unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x20) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x20;
    else
        arInstanceData.uiFlags &= ~0x20;
}

bool GetPreventUse(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 6) & 1;
    return true;
}

void ModPreventUse(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                   unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x40) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x40;
    else
        arInstanceData.uiFlags &= ~0x40;
}

bool GetOverrideDamage(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 7) & 1;
    return true;
}

void ModOverrideDamage(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod,
                       const TESBoundObject *apBoundObject, unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x80) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x80;
    else
        arInstanceData.uiFlags &= ~0x80;
}

bool GetEffectOnDeath(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 8) & 1;
    return true;
}

void ModEffectOnDeath(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                      unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x100) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x100;
    else
        arInstanceData.uiFlags &= ~0x100;
}

bool GetAlternateRumble(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 10) & 1;
    return true;
}

void ModAlternateRumble(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod,
                        const TESBoundObject *apBoundObject, unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x400) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x400;
    else
        arInstanceData.uiFlags &= ~0x400;
}

bool GetHoldInputToPower(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 11) & 1;
    return true;
}

void ModHoldInputToPower(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod,
                         const TESBoundObject *apBoundObject, unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x800) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x800;
    else
        arInstanceData.uiFlags &= ~0x800;
}

void ModRepeatableSingleFire(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod,
                             const TESBoundObject *apBoundObject, unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x10000) != 0, false, aucValue))
        arInstanceData.uiFlags |= 0x10000;
    else
        arInstanceData.uiFlags &= ~0x10000;
}

bool GetNonHostile(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 12) & 1;
    return true;
}

void ModNonHostile(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                   unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x1000) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x1000;
    else
        arInstanceData.uiFlags &= ~0x1000;
}

bool GetBound(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 13) & 1;
    return true;
}

void ModBound(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
              unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x2000) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x2000;
    else
        arInstanceData.uiFlags &= ~0x2000;
}

bool GetIgnoreResist(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 14) & 1;
    return true;
}

void ModIgnoreResist(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                     unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x4000) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x4000;
    else
        arInstanceData.uiFlags &= ~0x4000;
}

bool GetAutomatic(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 15) & 1;
    return true;
}

void ModAutomatic(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                  unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x8000) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x8000;
    else
        arInstanceData.uiFlags &= ~0x8000;
}

bool GetCantDrop(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 17) & 1;
    return true;
}

void ModCantDrop(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                 unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x20000) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x20000;
    else
        arInstanceData.uiFlags &= ~0x20000;
}

bool GetHidePackpack(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 18) & 1;
    return true;
}

void ModHidePackpack(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                     unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x40000) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x40000;
    else
        arInstanceData.uiFlags &= ~0x40000;
}

bool GetNonPlayable(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 20) & 1;
    return true;
}

void ModNonPlayable(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                    unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x100000) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x100000;
    else
        arInstanceData.uiFlags &= ~0x100000;
}

SettingT<GameSettingCollection> fPropModScaleWeapusAttackDamage("fPropModScaleWeapusAttackDamage", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapusAttackDamage("sPropModNameWeapusAttackDamage", "usAttackDamage");

bool GetusAttackDamage(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned short usAttackDamage = arData.usAttackDamage;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = usAttackDamage;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleWeapuiValue("fPropModScaleWeapuiValue", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapuiValue("sPropModNameWeapuiValue", "uiValue");

bool GetuiValue(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiValue = arData.uiValue;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = uiValue;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleWeapfWeight("fPropModScaleWeapfWeight", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfWeight("sPropModNameWeapfWeight", "fWeight");
SettingT<GameSettingCollection> fPropModScaleWeapfAimModelMinConeDegrees("fPropModScaleWeapfAimModelMinConeDegrees", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelMinConeDegrees("sPropModNameWeapfAimModelMinConeDegrees",
    "fAimModelMinConeDegrees");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelMaxConeDegrees("fPropModScaleWeapfAimModelMaxConeDegrees", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelMaxConeDegrees("sPropModNameWeapfAimModelMaxConeDegrees",
    "fAimModelMaxConeDegrees");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelConeIncreasePerShot("fPropModScaleWeapfAimModelConeIncreasePerShot", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelConeIncreasePerShot("sPropModNameWeapfAimModelConeIncreasePerShot",
    "fAimModelConeIncreasePerShot");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelConeDecreasePerSec("fPropModScaleWeapfAimModelConeDecreasePerSec", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelConeDecreasePerSec("sPropModNameWeapfAimModelConeDecreasePerSec",
    "fAimModelConeDecreasePerSec");

SettingT<GameSettingCollection> fPropModScaleWeapuAimModelConeDecreaseDelayMs("fPropModScaleWeapuAimModelConeDecreaseDelayMs", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapuAimModelConeDecreaseDelayMs("sPropModNameWeapuAimModelConeDecreaseDelayMs",
    "uAimModelConeDecreaseDelayMs");

bool GetAMuAimModelConeDecreaseDelayMs(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = kData.uAimModelConeDecreaseDelayMs;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelConeSneakMultiplier("fPropModScaleWeapfAimModelConeSneakMultiplier", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelConeSneakMultiplier("sPropModNameWeapfAimModelConeSneakMultiplier",
    "fAimModelConeSneakMultiplier");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilDiminishSpringForce("fPropModScaleWeapfAimModelRecoilDiminishSpringForce",
    1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilDiminishSpringForce("sPropModNameWeapfAimModelRecoilDiminishSpringForce",
    "fAimModelRecoilDiminishSpringForce");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilDiminishSightsMult("fPropModScaleWeapfAimModelRecoilDiminishSightsMult",
    1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilDiminishSightsMult("sPropModNameWeapfAimModelRecoilDiminishSightsMult",
    "fAimModelRecoilDiminishSightsMult");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilMaxDegPerShot("fPropModScaleWeapfAimModelRecoilMaxDegPerShot", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilMaxDegPerShot("sPropModNameWeapfAimModelRecoilMaxDegPerShot",
    "fAimModelRecoilMaxDegPerShot");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilMinDegPerShot("fPropModScaleWeapfAimModelRecoilMinDegPerShot", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilMinDegPerShot("sPropModNameWeapfAimModelRecoilMinDegPerShot",
    "fAimModelRecoilMinDegPerShot");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilHipMult("fPropModScaleWeapfAimModelRecoilHipMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilHipMult("sPropModNameWeapfAimModelRecoilHipMult", "fAimModelRecoilHipMult");
SettingT<GameSettingCollection> fPropModScaleWeapuAimModelRecoilShotsForRunaway("fPropModScaleWeapuAimModelRecoilShotsForRunaway", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapuAimModelRecoilShotsForRunaway("sPropModNameWeapuAimModelRecoilShotsForRunaway",
    "uAimModelRecoilShotsForRunaway");

bool GetAMuAimModelRecoilShotsForRunaway(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = kData.uAimModelRecoilShotsForRunaway;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilArcDeg("fPropModScaleWeapfAimModelRecoilArcDeg", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilArcDeg("sPropModNameWeapfAimModelRecoilArcDeg", "fAimModelRecoilArcDeg");
SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilArcRotateDeg("fPropModScaleWeapfAimModelRecoilArcRotateDeg", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilArcRotateDeg("sPropModNameWeapfAimModelRecoilArcRotateDeg",
    "fAimModelRecoilArcRotateDeg");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelConeIronSightsMultiplier("fPropModScaleWeapfAimModelConeIronSightsMultiplier",
    1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelConeIronSightsMultiplier("sPropModNameWeapfAimModelConeIronSightsMultiplier",
    "fAimModelConeIronSightsMultiplier");

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelBaseStability("fPropModScaleWeapfAimModelBaseStability", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAimModelBaseStability("sPropModNameWeapfAimModelBaseStability", "fAimModelBaseStability");
SettingT<GameSettingCollection> fPropModScaleWeapfFOVMult("fPropModScaleWeapfFOVMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfFOVMult("sPropModNameWeapfFOVMult", "fFOVMult");

bool GetHasScope(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 21) & 1;
    return true;
}

void ModHasScope(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                 unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x200000) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x200000;
    else
        arInstanceData.uiFlags &= ~0x200000;
}

SettingT<GameSettingCollection> fPropModScaleWeapfFireSeconds("fPropModScaleWeapfFireSeconds", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfFireSeconds("sPropModNameWeapfFireSeconds", "fFireSeconds");
SettingT<GameSettingCollection> fPropModScaleWeapfSightedTransitionSeconds("fPropModScaleWeapfSightedTransitionSeconds", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfSightedTransitionSeconds("sPropModNameWeapfSightedTransitionSeconds",
    "fSightedTransitionSeconds");

SettingT<GameSettingCollection> fPropModScaleWeapcNumProjectiles("fPropModScaleWeapcNumProjectiles", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapcNumProjectiles("sPropModNameWeapcNumProjectiles", "cNumProjectiles");
SettingT<GameSettingCollection> fPropModScaleWeappAttackSound("fPropModScaleWeappAttackSound", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappAttackSound("sPropModNameWeappAttackSound", "pAttackSound");
SettingT<GameSettingCollection> fPropModScaleWeappAttackSound2D("fPropModScaleWeappAttackSound2D", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappAttackSound2D("sPropModNameWeappAttackSound2D", "pAttackSound2D");
SettingT<GameSettingCollection> fPropModScaleWeappAttackLoop("fPropModScaleWeappAttackLoop", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappAttackLoop("sPropModNameWeappAttackLoop", "pAttackLoop");
SettingT<GameSettingCollection> fPropModScaleWeappAttackFailSound("fPropModScaleWeappAttackFailSound", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappAttackFailSound("sPropModNameWeappAttackFailSound", "pAttackFailSound");
SettingT<GameSettingCollection> fPropModScaleWeappIdleSound("fPropModScaleWeappIdleSound", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappIdleSound("sPropModNameWeappIdleSound", "pIdleSound");
SettingT<GameSettingCollection> fPropModScaleWeappEquipSound("fPropModScaleWeappEquipSound", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappEquipSound("sPropModNameWeappEquipSound", "pEquipSound");
SettingT<GameSettingCollection> fPropModScaleWeappUnEquipSound("fPropModScaleWeappUnEquipSound", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappUnEquipSound("sPropModNameWeappUnEquipSound", "pUnEquipSound");
SettingT<GameSettingCollection> fPropModScaleWeappFastEquipSound("fPropModScaleWeappFastEquipSound", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappFastEquipSound("sPropModNameWeappFastEquipSound", "pFastEquipSound");
SettingT<GameSettingCollection> fPropModScaleWeappImpactDataSet("fPropModScaleWeappImpactDataSet", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappImpactDataSet("sPropModNameWeappImpactDataSet", "pImpactDataSet");
SettingT<GameSettingCollection> fPropModScaleWeappAmmo("fPropModScaleWeappAmmo", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappAmmo("sPropModNameWeappAmmo", "pAmmo");
SettingT<GameSettingCollection> fPropModScaleWeappNPCAddAmmoList("fPropModScaleWeappNPCAddAmmoList", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappNPCAddAmmoList("sPropModNameWeappNPCAddAmmoList", "pNPCAddAmmoList");
SettingT<GameSettingCollection> fPropModScaleWeappEquipSlot("fPropModScaleWeappEquipSlot", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappEquipSlot("sPropModNameWeappEquipSlot", "pEquipSlot");
SettingT<GameSettingCollection> fPropModScaleWeappEffect("fPropModScaleWeappEffect", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeappEffect("sPropModNameWeappEffect", "pEffect");
SettingT<GameSettingCollection> fPropModScaleWeapeSoundLevel("fPropModScaleWeapeSoundLevel", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapeSoundLevel("sPropModNameWeapeSoundLevel", "eSoundLevel");

bool GeteSoundLevel(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    SOUND_LEVEL eSoundLevel = arData.eSoundLevel;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = eSoundLevel;
    return true;
}

SettingT<GameSettingCollection> sPropModNameWeapEnchantment("sPropModNameWeapEnchantment", "Enchantment");
SettingT<GameSettingCollection> fPropModScaleWeapfSoundLevelMult("fPropModScaleWeapfSoundLevelMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfSoundLevelMult("sPropModNameWeapfSoundLevelMult", "fSoundLevelMult");
SettingT<GameSettingCollection> fPropModScaleWeapcAccuracyBonus("fPropModScaleWeapcAccuracyBonus", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapcAccuracyBonus("sPropModNameWeapcAccuracyBonus", "cAccuracyBonus");

bool GetcAccuracyBonus(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned char ucAccuracyBonus = arData.cAccuracyBonus;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = ucAccuracyBonus;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleWeapfAttackSeconds("fPropModScaleWeapfAttackSeconds", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAttackSeconds("sPropModNameWeapfAttackSeconds", "fAttackSeconds");

bool GetfAttackSeconds(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fAttackSeconds = arData.fAttackSeconds;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fAttackSeconds;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleWeapfAttackActionPointCost("fPropModScaleWeapfAttackActionPointCost", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAttackActionPointCost("sPropModNameWeapfAttackActionPointCost", "fAttackActionPointCost");
SettingT<GameSettingCollection> fPropModScaleWeapfFullPowerSeconds("fPropModScaleWeapfFullPowerSeconds", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfFullPowerSeconds("sPropModNameWeapfFullPowerSeconds", "fFullPowerSeconds");
SettingT<GameSettingCollection> fPropModScaleWeapfMinPowerPerShot("fPropModScaleWeapfMinPowerPerShot", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfMinPowerPerShot("sPropModNameWeapfMinPowerPerShot", "fMinPowerPerShot");

bool GetBoltAction(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiFlags = arData.uiFlags;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = (uiFlags >> 22) & 1;
    return true;
}

void ModBoltAction(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                   unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x400000) ? true : false, false, aucValue))
        arInstanceData.uiFlags |= 0x400000;
    else
        arInstanceData.uiFlags &= ~0x400000;
}

void ModDisableShells(TESObjectWEAP::InstanceData &arInstanceData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apBoundObject,
                      unsigned char aucValue) {
    if (arMod.StepValue((arInstanceData.uiFlags & 0x1000000) != 0, false, aucValue))
        arInstanceData.uiFlags |= 0x1000000;
    else
        arInstanceData.uiFlags &= ~0x1000000;
}

SettingT<GameSettingCollection> fPropModScaleWeapeStaggerValue("fPropModScaleWeapeStaggerValue", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapeStaggerValue("sPropModNameWeapeStaggerValue", "eStaggerValue");

bool GeteStaggerValue(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    STAGGER_MAGNITUDE eStaggerValue = arData.eStaggerValue;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = eStaggerValue;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleWeapfColorRemappingIndex("fPropModScaleWeapfColorRemappingIndex", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfColorRemappingIndex("sPropModNameWeapfColorRemappingIndex", "fColorRemappingIndex");

}  // namespace WeaponProperties

SettingT<GameSettingCollection> fCombatSneakHandMult("fCombatSneakHandMult", 1.0f);
SettingT<GameSettingCollection> fCombatSneak1HSwordMult("fCombatSneak1HSwordMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneak1HDaggerMult("fCombatSneak1HDaggerMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneak1HAxeMult("fCombatSneak1HAxeMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneak1HMaceMult("fCombatSneak1HMaceMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneak2HSwordMult("fCombatSneak2HSwordMult", 1.0f);
SettingT<GameSettingCollection> fCombatSneak2HAxeMult("fCombatSneak2HAxeMult", 1.0f);
SettingT<GameSettingCollection> fCombatSneakBowMult("fCombatSneakBowMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneakStaffMult("fCombatSneakStaffMult", 1.0f);
SettingT<GameSettingCollection> fCombatSneakGunMult("fCombatSneakGunMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneakGrenadeMult("fCombatSneakGrenadeMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneakMineMult("fCombatSneakMineMult", 2.0f);
SettingT<GameSettingCollection> fStaggerDaggerAR("fStaggerDaggerAR", 5.0f);
SettingT<GameSettingCollection> fStagger1WeapAR("fStagger1WeapAR", 10.0f);
SettingT<GameSettingCollection> fStagger2WeapAR("fStagger2WeapAR", 15.0f);
SettingT<GameSettingCollection> fStaggerBowAR("fStaggerBowAR", 5.0f);
