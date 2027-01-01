#include <float.h>
#include <math.h>
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bsrandom.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsutilities.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfadenode.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsblockbashdata.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formulas/aiformulas.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tempeffects/bstempeffectdebris.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/bgsaimmodel.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/bgszoomdata.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/teslevitem.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/objects/tesobjectweap.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace WeaponProperties { namespace { BGSZoomData *GetOrCreateZoomData(TESObjectWEAP::InstanceData &arData); } }
namespace WeaponProperties { namespace { TESObjectWEAP::RangedData *GetOrCreateRangedData(TESObjectWEAP::InstanceData &arData); } }
namespace WeaponProperties { namespace { BGSAimModel *GetOrCreateAimModel(TESObjectWEAP::InstanceData &arData); } }
#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Objects\\TESObjectWEAP.cpp"
namespace BGSTypedFormValuePair { void ModValues(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> *&arpPairs, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> *apOrigPairs, unsigned char acRank); }
namespace WeaponUtils { extern BSTEventSource<WeaponFiredEvent> WeaponFiredEventSource; }
extern BSFixedString WEAPON_PROJECTILE_NODE;
extern const SettingT<GameSettingCollection> *CombatSneakAttackMultipliersA[12];
extern const char *pMeleeAttackSpeedLabels[5];
BaseFormComponent *GetComponentsWEAP(TESForm *, unsigned int);
namespace BSGraphics {
namespace Utility {
void CombineIntoCombinedTriShapes(NiNode *apNode, bool abDetachGeometries, unsigned int *apuiOriginalCount, unsigned int *apuiCombinedCount);
}}
extern BSFixedString WEAPON_PROJECTILE_NODE_BACKUP;
extern SettingT<GameSettingCollection> fGunShellCameraDistance;
extern SettingT<GameSettingCollection> fGunShellDirectionRandomize;
extern SettingT<GameSettingCollection> fGunShellEjectSpeed;
extern SettingT<GameSettingCollection> fGunShellRotateSpeed;
extern SettingT<GameSettingCollection> fGunShellLifetime;
extern SettingT<GameSettingCollection> fStaggerDaggerAR;
extern SettingT<GameSettingCollection> fStagger1WeapAR;
extern SettingT<GameSettingCollection> fStagger2WeapAR;
extern SettingT<GameSettingCollection> fStaggerBowAR;
extern BGSDefaultObject WeaponRequiresMods;
namespace InteractionUtils {
bool CollectQualifyingSubgraphsForRace(const TESRace &arRace, BGSAnimationSubGraphDataSingleton::Role aeRole, bool abFirst,
                                       const IKeywordFormBase *apActor, const BSScrapArray<const IKeywordFormBase *> &arTargetA,
                                       BSScrapArray<SubgraphIdentifier> &arSubGraphA);
}
namespace BSSubBehaviorUtils {
bool CreateID(const char *apProjectFilename, SubgraphIdentifier &arIdentifier);
}
namespace SubGraphDataUtils {
bool GetAllKeywordsMatch(const BSScrapArray<const IKeywordFormBase *> &arKeywordBaseFormA,
                         const BSTSmallArray<const BGSKeyword *, 1> &arKeywordToMatchA);
}
namespace WeaponUtils {
float CalculateWeaponAnimationTime(TESNPC &arNPC, TESObjectREFR *apActor, const TESObjectWEAP &arWeapon, BGSKeywordForm *apWeaponKeywords,
                                   DEFAULT_OBJECT aeAction, const char *apQueryReasonForWarning, const BSFixedString &arEventName);
}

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

void ModActorValues(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    BGSTypedFormValuePair::ModValues(arData.pActorValuesA, arMod, apObj,
        static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->pActorValuesA,
        acRank);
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
BGSDefaultObject WeaponEquipSlot("Weapon Equip Slot", 124, "Default Equip Slot for weapons");
BGSDefaultObject WeaponRequiresMods("Weapon Requires Mods Keyword", 4, "Indicates the weapon requires mods to be functional");

namespace {

BSFixedString WEAPON_PROJECTILE_NODE("ProjectileNode");
BSFixedString WEAPON_PROJECTILE_NODE_BACKUP("##ProjectileNode");
RegisterComponentAccessFunction WEAPregister(43, GetComponentsWEAP);

}  // namespace

namespace WeaponProperties { namespace {

BGSZoomData *GetOrCreateZoomData(TESObjectWEAP::InstanceData &arData) {
    if (!arData.pZoomData) {
        arData.pZoomData = new BGSZoomData;
    } else if (!arData.pZoomData->GetTemporary())
        arData.pZoomData = new BGSZoomData(*arData.pZoomData);
    arData.pZoomData->SetTemporary();
    arData.pZoomData->SetFormID(0, true);
    return arData.pZoomData;
}

void ModZDCameraOffsetX(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    BGSZoomData::Data data;
    if (apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pZoomData)
        data = static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pZoomData->ZoomData;
    float fbaseval = data.CameraOffset.x;
    BGSZoomData *pzd = GetOrCreateZoomData(arData);
    pzd->ZoomData.CameraOffset.x = arMod.StepValue(pzd->ZoomData.CameraOffset.x, fbaseval, acRank);
}

bool GetZDCameraOffsetX(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    if (arData.pZoomData) {
        float fX = arData.pZoomData->ZoomData.CameraOffset.x;
        arDest.eOP = BGSMod::Filter::OP_FLOAT;
        arDest.uValue.f = fX;
    } else {
        BGSZoomData::Data kData;
        arDest.eOP = BGSMod::Filter::OP_FLOAT;
        arDest.uValue.f = kData.CameraOffset.x;
    }
    return true;
}

void ModZDCameraOffsetY(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    BGSZoomData::Data data;
    if (apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pZoomData)
        data = static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pZoomData->ZoomData;
    float fbaseval = data.CameraOffset.y;
    BGSZoomData *pzd = GetOrCreateZoomData(arData);
    pzd->ZoomData.CameraOffset.y = arMod.StepValue(pzd->ZoomData.CameraOffset.y, fbaseval, acRank);
}

bool GetZDCameraOffsetY(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    if (arData.pZoomData) {
        float fY = arData.pZoomData->ZoomData.CameraOffset.y;
        arDest.eOP = BGSMod::Filter::OP_FLOAT;
        arDest.uValue.f = fY;
    } else {
        BGSZoomData::Data kData;
        arDest.eOP = BGSMod::Filter::OP_FLOAT;
        arDest.uValue.f = kData.CameraOffset.y;
    }
    return true;
}

void ModZDCameraOffsetZ(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    BGSZoomData::Data data;
    if (apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pZoomData)
        data = static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pZoomData->ZoomData;
    float fbaseval = data.CameraOffset.z;
    BGSZoomData *pzd = GetOrCreateZoomData(arData);
    pzd->ZoomData.CameraOffset.z = arMod.StepValue(pzd->ZoomData.CameraOffset.z, fbaseval, acRank);
}

}}  // namespace WeaponProperties

namespace WeaponUtils {

BSTEventSource<WeaponFiredEvent> WeaponFiredEventSource;

}  // namespace WeaponUtils

namespace WeaponProperties { namespace {

bool GetZDCameraOffsetZ(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    if (arData.pZoomData) {
        float fZ = arData.pZoomData->ZoomData.CameraOffset.z;
        arDest.eOP = BGSMod::Filter::OP_FLOAT;
        arDest.uValue.f = fZ;
    } else {
        BGSZoomData::Data kData;
        arDest.eOP = BGSMod::Filter::OP_FLOAT;
        arDest.uValue.f = kData.CameraOffset.z;
    }
    return true;
}

}}  // namespace WeaponProperties

namespace WeaponUtils {

bool HasObject(TESNPC &arNPC, unsigned int aiFormID) {
    if ((arNPC.GetFormRace()->QUnarmedWeapon() && arNPC.GetFormRace()->QUnarmedWeapon()->GetFormID() == aiFormID) ||
        arNPC.ForEachContainerObject([&](ContainerObject *apObject) -> BSContainer::ForEachResult {
            return apObject->pObj->GetFormID() == aiFormID ||
                           (apObject->pObj->GetFormType() == LVLI_ID && static_cast<TESLevItem *>(apObject->pObj)->HasObject(aiFormID))
                       ? BSContainer::Stop
                       : BSContainer::Continue;
        }) == BSContainer::Stop)
        return true;

    bool bresult = false;
    arNPC.GetObjectTemplate()->ForEachItem([&](BGSMod::Template::Item *apItem) -> BSContainer::ForEachResult {
        apItem->ForAllPropertyMods([&](const BGSMod::Property::Mod &arMod) -> BSContainer::ForEachResult {
            TESForm *pform = arMod.QType() == BGSMod::Property::T_FORM ? arMod.GetForm(0) : nullptr;
            bresult = pform && (pform->GetFormID() == aiFormID ||
                                (pform->GetFormType() == LVLI_ID && static_cast<TESLevItem *>(pform)->HasObject(aiFormID)));
            return bresult ? BSContainer::Stop : BSContainer::Continue;
        });
        return bresult ? BSContainer::Stop : BSContainer::Continue;
    });
    return bresult;
}

}  // namespace WeaponUtils

namespace WeaponProperties { namespace {

void ModBlockBashImpactData(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                            unsigned char acRank) {
    BGSBlockBashData::ModBlockBashImpactData(arData, arMod, apObj, acRank);
}

void ModBlockBashMaterial(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                          unsigned char acRank) {
    BGSBlockBashData::ModBlockBashMaterial(arData, arMod, apObj, acRank);
}

TESObjectWEAP::RangedData *GetOrCreateRangedData(TESObjectWEAP::InstanceData &arData) {
    TESObjectWEAP::RangedData *pret = arData.pRangedData;
    if (!pret) {
        pret = static_cast<TESObjectWEAP::RangedData *>(MemoryManager::Instance().Allocate(48));
        if (pret) {
            pret->pOverrideProjectile = 0;
            pret->fFireSeconds = 0.0f;
            pret->fFiringRumbleLeftMotorStrength = 0.5f;
            pret->fFiringRumbleRightMotorStrength = 1.0f;
            pret->fFiringRumbleDuration = 0.33f;
            pret->fReloadSeconds = 0.0f;
            pret->fBoltChargeSeconds = 0.0f;
            pret->fSightedTransitionSeconds = 0.25f;
            pret->fRumblePeriod = 0;
            pret->eRumblePattern = RUMBLE_CONSTANT;
            pret->cNumProjectiles = 1;
        } else {
            pret = 0;
        }
        arData.pRangedData = pret;
    }
    return pret;
}

}}  // namespace WeaponProperties

namespace WeaponUtils { namespace {

bool GetAnyKeywordInjured(const BSTSmallArray<const BGSKeyword *, 1> &arKeywordToMatchA) {
    bool bfoundInjured = false;
    arKeywordToMatchA.ForEach([&](const BGSKeyword *apKeywordToTest) -> BSContainer::ForEachResult {
        bfoundInjured = apKeywordToTest && apKeywordToTest->IsType(BGSKeyword::AnimInjured);
        return bfoundInjured ? BSContainer::Stop : BSContainer::Continue;
    });
    return bfoundInjured;
}

CollectCalculationIdentifiers::CollectCalculationIdentifiers(BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA,
                                                             const BSScrapArray<const IKeywordFormBase *> &arRaceKeywordBaseA)
    : rImportantIdentifiersA(arImportantIdentifiersA), rRaceKeywordBaseA(arRaceKeywordBaseA) {}

BSContainer::ForEachResult CollectCalculationIdentifiers::ForEachOperator(const SubGraphData &arSubGraphData) {
    if (((arSubGraphData.eRole == BGSAnimationSubGraphDataSingleton::SGR_MT ||
          arSubGraphData.eRole == BGSAnimationSubGraphDataSingleton::SGR_WEAPON) &&
         SubGraphDataUtils::GetAllKeywordsMatch(rRaceKeywordBaseA, arSubGraphData.ActorKeywordA)) ||
        (arSubGraphData.eRole == BGSAnimationSubGraphDataSingleton::SGR_WEAPON && !GetAnyKeywordInjured(arSubGraphData.ActorKeywordA)))
        rImportantIdentifiersA.AddElementUnique(arSubGraphData.Identifier);
    return BSContainer::Continue;
}

}}  // namespace WeaponUtils

namespace WeaponUtils {

bool FindImportantWeaponSubgraphs(BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA) {
    bool bfoundData = false;
    BSScrapArray<const IKeywordFormBase *> raceKeywordBaseArray(1);
    CollectCalculationIdentifiers collector(arImportantIdentifiersA, raceKeywordBaseArray);
    TESDataHandler::QInstance().ForEachFormOfType(RACE_ID, [&](TESForm *apRaceForm) -> BSContainer::ForEachResult {
        TESRace *prace = GetFormAsTypeChecked<TESRace>(apRaceForm);
        if (prace) {
            raceKeywordBaseArray.Add(prace);
            BGSAnimationSubGraphDataSingleton::QInstance().ForEachDataOfRace(prace->GetFormID(), collector);
            raceKeywordBaseArray.Clear(true);
        }
        return BSContainer::Continue;
    });

    BSScrapArray<SubgraphIdentifier> identifierA(8);
    TESDataHandler::QInstance().ForEachFormOfType(WEAP_ID, [&](TESForm *apWeaponForm) -> BSContainer::ForEachResult {
        TESObjectWEAP *pweapon = GetFormAsTypeChecked<TESObjectWEAP>(apWeaponForm);
        if (pweapon && !pweapon->HasKeyword(WeaponRequiresMods.QFormT<BGSKeyword>(), nullptr) &&
            !pweapon->GetPreventUseInNormalCombat()) {
            TESNPC *pnpc = nullptr;
            const IKeywordFormBase *pkeywordBaseToTest = nullptr;
            if (pweapon->GetIsPlayable(static_cast<const TESObjectWEAP::InstanceData *>(nullptr))) {
                pnpc = static_cast<TESNPC *>(TESForm::GetFormByNumericID(7));
                pkeywordBaseToTest = static_cast<Actor *>(TESForm::GetFormByNumericID(20));
            } else {
                TESDataHandler::QInstance().ForEachFormOfType(NPC__ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
                    TESNPC *pnpcForm = static_cast<TESNPC *>(apForm);
                    pnpc = HasObject(*pnpcForm, apWeaponForm->GetFormID()) ? pnpcForm : nullptr;
                    return pnpc ? BSContainer::Stop : BSContainer::Continue;
                });
                pkeywordBaseToTest = pnpc;
            }

            BSScrapArray<const IKeywordFormBase *> targetA(1);
            targetA.Add(pweapon);
            SubgraphIdentifier identifier;
            if (pnpc && pnpc->GetFormRace() && pkeywordBaseToTest) {
                if (InteractionUtils::CollectQualifyingSubgraphsForRace(*pnpc->GetFormRace(), BGSAnimationSubGraphDataSingleton::SGR_WEAPON,
                                                                        false, pkeywordBaseToTest, targetA, identifierA)) {
                    identifierA.ForEach([&](const SubgraphIdentifier &arIdentifier) -> BSContainer::ForEachResult {
                        bfoundData = arImportantIdentifiersA.AddElementUnique(arIdentifier) || bfoundData;
                        return BSContainer::Continue;
                    });
                } else if (BSSubBehaviorUtils::CreateID(pnpc->GetFormRace()->QBehaviorGraph(pnpc->GetSex()), identifier)) {
                    bfoundData = arImportantIdentifiersA.AddElementUnique(identifier) || bfoundData;
                }
            }
            identifierA.Clear();
        }
        return BSContainer::Continue;
    });
    return bfoundData;
}

}  // namespace WeaponUtils

namespace WeaponProperties {

SettingT<GameSettingCollection> fPropModScaleWeapfSpeed("fPropModScaleWeapfSpeed", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfSpeed("sPropModNameWeapfSpeed", "fSpeed");

bool GetfSpeed(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fSpeed = arData.fSpeed;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fSpeed;
    return true;
}

void ModfSpeed(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fSpeed;
    else
        basedata = 0.0f;
    arData.fSpeed = arMod.StepValue(arData.fSpeed, basedata, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfReloadSpeed("fPropModScaleWeapfReloadSpeed", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfReloadSpeed("sPropModNameWeapfReloadSpeed", "fReloadSpeed");

bool GetfReloadSpeed(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fReloadSpeed = arData.fReloadSpeed;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fReloadSpeed;
    return true;
}

void ModfReloadSpeed(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fReloadSpeed;
    else
        basedata = 0.0f;
    arData.fReloadSpeed = arMod.StepValue(arData.fReloadSpeed, basedata, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfReach("fPropModScaleWeapfReach", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfReach("sPropModNameWeapfReach", "fReach");

bool GetfReach(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fReach = arData.fReach;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fReach;
    return true;
}

void ModfReach(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fReach;
    else
        basedata = 0.0f;
    arData.fReach = arMod.StepValue(arData.fReach, basedata, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfMinRange("fPropModScaleWeapfMinRange", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfMinRange("sPropModNameWeapfMinRange", "fMinRange");

bool GetfMinRange(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fMinRange = arData.fMinRange;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fMinRange;
    return true;
}

void ModfMinRange(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fMinRange;
    else
        basedata = 0.0f;
    arData.fMinRange = arMod.StepValue(arData.fMinRange, basedata, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfMaxRange("fPropModScaleWeapfMaxRange", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfMaxRange("sPropModNameWeapfMaxRange", "fMaxRange");

bool GetfMaxRange(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fMaxRange = arData.fMaxRange;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fMaxRange;
    return true;
}

void ModfMaxRange(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fMaxRange;
    else
        basedata = 0.0f;
    arData.fMaxRange = arMod.StepValue(arData.fMaxRange, basedata, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAttackDelaySec("fPropModScaleWeapfAttackDelaySec", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAttackDelaySec("sPropModNameWeapfAttackDelaySec", "fAttackDelaySec");

bool GetfAttackDelaySec(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fAttackDelaySec = arData.fAttackDelaySec;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fAttackDelaySec;
    return true;
}

void ModfAttackDelaySec(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fAttackDelaySec;
    else
        basedata = 0.0f;
    arData.fAttackDelaySec = arMod.StepValue(arData.fAttackDelaySec, basedata, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfDamageToWeaponMult("fPropModScaleWeapfDamageToWeaponMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfDamageToWeaponMult("sPropModNameWeapfDamageToWeaponMult", "fDamageToWeaponMult");

bool GetfDamageToWeaponMult(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fDamageToWeaponMult = arData.fDamageToWeaponMult;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fDamageToWeaponMult;
    return true;
}

void ModfDamageToWeaponMult(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata = apObj ? const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData() ? static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fDamageToWeaponMult : 0.0f : 0.0f;
    float xmm = arData.fDamageToWeaponMult;
    float fValue = arMod.StepValue(xmm, basedata, acRank);
    arData.fDamageToWeaponMult = fValue;
}

SettingT<GameSettingCollection> fPropModScaleWeapfOutOfRangeDamageMult("fPropModScaleWeapfOutOfRangeDamageMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfOutOfRangeDamageMult("sPropModNameWeapfOutOfRangeDamageMult", "fOutOfRangeDamageMult");

bool GetfOutOfRangeDamageMult(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fOutOfRangeDamageMult = arData.fOutOfRangeDamageMult;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fOutOfRangeDamageMult;
    return true;
}

void ModfOutOfRangeDamageMult(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fOutOfRangeDamageMult;
    else
        basedata = 0.0f;
    arData.fOutOfRangeDamageMult = arMod.StepValue(arData.fOutOfRangeDamageMult, basedata, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfSecondaryDamage("fPropModScaleWeapfSecondaryDamage", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfSecondaryDamage("sPropModNameWeapfSecondaryDamage", "fSecondaryDamage");

bool GetfSecondaryDamage(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fSecondaryDamage = arData.fSecondaryDamage;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fSecondaryDamage;
    return true;
}

void ModfSecondaryDamage(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fSecondaryDamage;
    else
        basedata = 0.0f;
    arData.fSecondaryDamage = arMod.StepValue(arData.fSecondaryDamage, basedata, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfCriticalChargeBonus("fPropModScaleWeapfCriticalChargeBonus", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfCriticalChargeBonus("sPropModNameWeapfCriticalChargeBonus", "fCriticalChargeBonus");

bool GetfCriticalChargeBonus(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fCriticalChargeBonus = arData.fCriticalChargeBonus;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fCriticalChargeBonus;
    return true;
}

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

void ModusRank(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank) {
    unsigned short baseObjectValue;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        baseObjectValue = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->usRank;
    else
        baseObjectValue = 0;
    arData.usRank = arMod.StepValue(arData.usRank, baseObjectValue, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapusAmmoCapacity("fPropModScaleWeapusAmmoCapacity", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapusAmmoCapacity("sPropModNameWeapusAmmoCapacity", "usAmmoCapacity");

bool GetusAmmoCapacity(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned short usAmmoCapacity = arData.usAmmoCapacity;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = usAmmoCapacity;
    return true;
}

void ModusAmmoCapacity(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    unsigned short sourceFlags;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        sourceFlags = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->usAmmoCapacity;
    else
        sourceFlags = 0;
    arData.usAmmoCapacity = arMod.StepValue(arData.usAmmoCapacity, sourceFlags, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfCriticalDamageMult("fPropModScaleWeapfCriticalDamageMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfCriticalDamageMult("sPropModNameWeapfCriticalDamageMult", "fCriticalDamageMult");

bool GetfCriticalDamageMult(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fCriticalDamageMult = arData.fCriticalDamageMult;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fCriticalDamageMult;
    return true;
}

void ModfCriticalDamageMult(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fCriticalDamageMult;
    else
        basedata = 0.0f;
    arData.fCriticalDamageMult = arMod.StepValue(arData.fCriticalDamageMult, basedata, acRank);
}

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

void ModusAttackDamage(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    unsigned int sourceValue;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        sourceValue = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->usAttackDamage;
    else
        sourceValue = 0;
    arData.usAttackDamage = arMod.StepValue(arData.usAttackDamage, sourceValue, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapuiValue("fPropModScaleWeapuiValue", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapuiValue("sPropModNameWeapuiValue", "uiValue");

bool GetuiValue(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    unsigned int uiValue = arData.uiValue;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = uiValue;
    return true;
}

void ModuiValue(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    int ival;
    if (apObj) {
        if (const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())
            ival = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->uiValue;
        else
            ival = 0;
    } else {
        ival = 0;
    }
    arData.uiValue = arMod.StepValue(arData.uiValue, ival, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfWeight("fPropModScaleWeapfWeight", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfWeight("sPropModNameWeapfWeight", "fWeight");

bool GetfWeight(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fWeight = arData.fWeight;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fWeight;
    return true;
}

void ModfWeight(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fWeight;
    else
        basedata = 0.0f;
    arData.fWeight = arMod.StepValue(arData.fWeight, basedata, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelMinConeDegrees("fPropModScaleWeapfAimModelMinConeDegrees", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelMinConeDegrees("sPropModNameWeapfAimModelMinConeDegrees",
    "fAimModelMinConeDegrees");

bool GetAMfAimModelMinConeDegrees(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelMinConeDegrees;
    return true;
}

void ModAMfAimModelMinConeDegrees(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    bool bResult = apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
    if (bResult)
        static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel->GetData(amorigdata);
    BGSAimModel *pam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    pam->GetData(amdata);
    amdata.fAimModelMinConeDegrees = arMod.StepValue(amdata.fAimModelMinConeDegrees, amorigdata.fAimModelMinConeDegrees, acRank);
    pam->SetData(amdata);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelMaxConeDegrees("fPropModScaleWeapfAimModelMaxConeDegrees", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelMaxConeDegrees("sPropModNameWeapfAimModelMaxConeDegrees",
    "fAimModelMaxConeDegrees");

bool GetAMfAimModelMaxConeDegrees(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelMaxConeDegrees;
    return true;
}

void ModAMfAimModelMaxConeDegrees(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    bool bResult = apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
    if (bResult)
        static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel->GetData(amorigdata);
    BGSAimModel *pam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    pam->GetData(amdata);
    amdata.fAimModelMaxConeDegrees = arMod.StepValue(amdata.fAimModelMaxConeDegrees, amorigdata.fAimModelMaxConeDegrees, acRank);
    pam->SetData(amdata);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelConeIncreasePerShot("fPropModScaleWeapfAimModelConeIncreasePerShot", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelConeIncreasePerShot("sPropModNameWeapfAimModelConeIncreasePerShot",
    "fAimModelConeIncreasePerShot");

bool GetAMfAimModelConeIncreasePerShot(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelConeIncreasePerShot;
    return true;
}

void ModAMfAimModelConeIncreasePerShot(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod,
    const TESBoundObject *apObj, unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    bool bResult = apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
    if (bResult)
        static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel->GetData(amorigdata);
    BGSAimModel *pam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    pam->GetData(amdata);
    amdata.fAimModelConeIncreasePerShot = arMod.StepValue(amdata.fAimModelConeIncreasePerShot, amorigdata.fAimModelConeIncreasePerShot,
        acRank);
    pam->SetData(amdata);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelConeDecreasePerSec("fPropModScaleWeapfAimModelConeDecreasePerSec", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelConeDecreasePerSec("sPropModNameWeapfAimModelConeDecreasePerSec",
    "fAimModelConeDecreasePerSec");

bool GetAMfAimModelConeDecreasePerSec(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelConeDecreasePerSec;
    return true;
}

void ModAMfAimModelConeDecreasePerSec(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod,
    const TESBoundObject *apObj, unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    bool bResult = apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
    if (bResult)
        static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel->GetData(amorigdata);
    BGSAimModel *pam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    pam->GetData(amdata);
    amdata.fAimModelConeDecreasePerSec = arMod.StepValue(amdata.fAimModelConeDecreasePerSec, amorigdata.fAimModelConeDecreasePerSec,
        acRank);
    pam->SetData(amdata);
}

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

bool GetAMfAimModelConeSneakMultiplier(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelConeSneakMultiplier;
    return true;
}

void ModAMfAimModelConeSneakMultiplier(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod,
    const TESBoundObject *apObj, unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    bool bResult = apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
    if (bResult)
        static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel->GetData(amorigdata);
    BGSAimModel *pam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    pam->GetData(amdata);
    amdata.fAimModelConeSneakMultiplier = arMod.StepValue(amdata.fAimModelConeSneakMultiplier, amorigdata.fAimModelConeSneakMultiplier,
        acRank);
    pam->SetData(amdata);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilDiminishSpringForce("fPropModScaleWeapfAimModelRecoilDiminishSpringForce",
    1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilDiminishSpringForce("sPropModNameWeapfAimModelRecoilDiminishSpringForce",
    "fAimModelRecoilDiminishSpringForce");

bool GetAMfAimModelRecoilDiminishSpringForce(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelRecoilDiminishSpringForce;
    return true;
}

void ModAMfAimModelRecoilDiminishSpringForce(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod,
    const TESBoundObject *apObj, unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    bool bResult = apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
    if (bResult)
        static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel->GetData(amorigdata);
    BGSAimModel *pam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    pam->GetData(amdata);
    amdata.fAimModelRecoilDiminishSpringForce = arMod.StepValue(amdata.fAimModelRecoilDiminishSpringForce,
        amorigdata.fAimModelRecoilDiminishSpringForce, acRank);
    pam->SetData(amdata);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilDiminishSightsMult("fPropModScaleWeapfAimModelRecoilDiminishSightsMult",
    1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilDiminishSightsMult("sPropModNameWeapfAimModelRecoilDiminishSightsMult",
    "fAimModelRecoilDiminishSightsMult");

bool GetAMfAimModelRecoilDiminishSightsMult(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelRecoilDiminishSightsMult;
    return true;
}

void ModAMfAimModelRecoilDiminishSightsMult(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod,
    const TESBoundObject *apObj, unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    bool bResult = apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
    if (bResult)
        static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel->GetData(amorigdata);
    BGSAimModel *pam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    pam->GetData(amdata);
    amdata.fAimModelRecoilDiminishSightsMult = arMod.StepValue(amdata.fAimModelRecoilDiminishSightsMult,
        amorigdata.fAimModelRecoilDiminishSightsMult, acRank);
    pam->SetData(amdata);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilMaxDegPerShot("fPropModScaleWeapfAimModelRecoilMaxDegPerShot", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilMaxDegPerShot("sPropModNameWeapfAimModelRecoilMaxDegPerShot",
    "fAimModelRecoilMaxDegPerShot");

bool GetAMfAimModelRecoilMaxDegPerShot(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelRecoilMaxDegPerShot;
    return true;
}

void ModAMfAimModelRecoilMaxDegPerShot(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod,
    const TESBoundObject *apObj, unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    bool bResult = apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
    if (bResult)
        static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel->GetData(amorigdata);
    BGSAimModel *pam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    pam->GetData(amdata);
    amdata.fAimModelRecoilMaxDegPerShot = arMod.StepValue(amdata.fAimModelRecoilMaxDegPerShot, amorigdata.fAimModelRecoilMaxDegPerShot,
        acRank);
    pam->SetData(amdata);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilMinDegPerShot("fPropModScaleWeapfAimModelRecoilMinDegPerShot", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilMinDegPerShot("sPropModNameWeapfAimModelRecoilMinDegPerShot",
    "fAimModelRecoilMinDegPerShot");

bool GetAMfAimModelRecoilMinDegPerShot(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelRecoilMinDegPerShot;
    return true;
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilHipMult("fPropModScaleWeapfAimModelRecoilHipMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilHipMult("sPropModNameWeapfAimModelRecoilHipMult", "fAimModelRecoilHipMult");

bool GetAMfAimModelRecoilHipMult(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelRecoilHipMult;
    return true;
}

void ModAMfAimModelRecoilHipMult(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    bool bResult = apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
    if (bResult)
        static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel->GetData(amorigdata);
    BGSAimModel *pam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    pam->GetData(amdata);
    amdata.fAimModelRecoilHipMult = arMod.StepValue(amdata.fAimModelRecoilHipMult, amorigdata.fAimModelRecoilHipMult, acRank);
    pam->SetData(amdata);
}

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

bool GetAMfAimModelRecoilArcDeg(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelRecoilArcDeg;
    return true;
}

void ModAMfAimModelRecoilArcDeg(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    bool bResult = apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
    if (bResult)
        static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel->GetData(amorigdata);
    BGSAimModel *pam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    pam->GetData(amdata);
    amdata.fAimModelRecoilArcDeg = arMod.StepValue(amdata.fAimModelRecoilArcDeg, amorigdata.fAimModelRecoilArcDeg, acRank);
    pam->SetData(amdata);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelRecoilArcRotateDeg("fPropModScaleWeapfAimModelRecoilArcRotateDeg", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelRecoilArcRotateDeg("sPropModNameWeapfAimModelRecoilArcRotateDeg",
    "fAimModelRecoilArcRotateDeg");

bool GetAMfAimModelRecoilArcRotateDeg(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelRecoilArcRotateDeg;
    return true;
}

void ModAMfAimModelRecoilArcRotateDeg(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod,
    const TESBoundObject *apObj, unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    bool bResult = apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
    if (bResult)
        static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel->GetData(amorigdata);
    BGSAimModel *pam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    pam->GetData(amdata);
    amdata.fAimModelRecoilArcRotateDeg = arMod.StepValue(amdata.fAimModelRecoilArcRotateDeg, amorigdata.fAimModelRecoilArcRotateDeg,
        acRank);
    pam->SetData(amdata);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelConeIronSightsMultiplier("fPropModScaleWeapfAimModelConeIronSightsMultiplier",
    1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfAimModelConeIronSightsMultiplier("sPropModNameWeapfAimModelConeIronSightsMultiplier",
    "fAimModelConeIronSightsMultiplier");

bool GetAMfAimModelConeIronSightsMultiplier(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelConeIronSightsMultiplier;
    return true;
}

void ModAMfAimModelConeIronSightsMultiplier(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod,
    const TESBoundObject *apObj, unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    bool bResult = apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
    if (bResult)
        static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel->GetData(amorigdata);
    BGSAimModel *pam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    pam->GetData(amdata);
    amdata.fAimModelConeIronSightsMultiplier = arMod.StepValue(amdata.fAimModelConeIronSightsMultiplier,
        amorigdata.fAimModelConeIronSightsMultiplier, acRank);
    pam->SetData(amdata);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAimModelBaseStability("fPropModScaleWeapfAimModelBaseStability", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAimModelBaseStability("sPropModNameWeapfAimModelBaseStability", "fAimModelBaseStability");

bool GetAMfAimModelBaseStability(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    BGSAimModel::Data kData;
    if (arData.pAimModel)
        kData = arData.pAimModel->QData();
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = kData.fAimModelBaseStability;
    return true;
}

void ModAMfAimModelBaseStability(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    BGSAimModel::Data amorigdata;
    if (apObj) {
        BGSAimModel *pam = static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pAimModel;
        if (pam)
            pam->GetData(amorigdata);
    }
    BGSAimModel *porigam = GetOrCreateAimModel(arData);
    BGSAimModel::Data amdata;
    porigam->GetData(amdata);
    float fValue = amorigdata.fAimModelBaseStability;
    float fOtherValue = amdata.fAimModelBaseStability;
    float fNewValue = arMod.StepValue(fOtherValue, fValue, acRank);
    amdata.fAimModelBaseStability = fNewValue;
    porigam->SetData(amdata);
}

SettingT<GameSettingCollection> fPropModScaleWeapfFOVMult("fPropModScaleWeapfFOVMult", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfFOVMult("sPropModNameWeapfFOVMult", "fFOVMult");

bool GetZDfFOVMult(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    if (arData.pZoomData) {
        float fFOVMult = arData.pZoomData->ZoomData.fFOVMult;
        arDest.eOP = BGSMod::Filter::OP_FLOAT;
        arDest.uValue.f = fFOVMult;
    } else {
        BGSZoomData::Data kData;
        arDest.eOP = BGSMod::Filter::OP_FLOAT;
        arDest.uValue.f = kData.fFOVMult;
    }
    return true;
}

void ModZDfFOVMult(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    BGSZoomData::Data zoomorigdata;
    if (apObj && static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pZoomData)
        zoomorigdata = static_cast<const TESObjectWEAP *>(apObj)->QWeaponData().pZoomData->ZoomData;
    BGSZoomData *pzd = GetOrCreateZoomData(arData);
    pzd->ZoomData.fFOVMult = arMod.StepValue(pzd->ZoomData.fFOVMult, zoomorigdata.fFOVMult, acRank);
}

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

bool GetRDfFireSeconds(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    arDest.Set(arData.pRangedData ? arData.pRangedData->fFireSeconds : 0.0f);
    return true;
}

void ModRDfFireSeconds(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float baseValue = 0.0f;
    if (apObj) {
        TESObjectWEAP::RangedData *prd = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->pRangedData;
        if (prd) {
            TESObjectWEAP::RangedData rangeorigdata = *prd;
            baseValue = rangeorigdata.fFireSeconds;
        }
    }
    TESObjectWEAP::RangedData *porigranged = GetOrCreateRangedData(arData);
    porigranged->fFireSeconds = arMod.StepValue(porigranged->fFireSeconds, baseValue, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfSightedTransitionSeconds("fPropModScaleWeapfSightedTransitionSeconds", 1.0f);

SettingT<GameSettingCollection> sPropModNameWeapfSightedTransitionSeconds("sPropModNameWeapfSightedTransitionSeconds",
    "fSightedTransitionSeconds");

bool GetRDfSightedTransitionSeconds(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    arDest.Set(arData.pRangedData ? arData.pRangedData->fSightedTransitionSeconds : 0.0f);
    return true;
}

void ModRDfSightedTransitionSeconds(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod,
    const TESBoundObject *apObj, unsigned char acRank) {
    float baseValue = 0.25f;
    if (apObj) {
        TESObjectWEAP::RangedData *prd = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->pRangedData;
        if (prd) {
            TESObjectWEAP::RangedData rangeorigdata = *prd;
            baseValue = rangeorigdata.fSightedTransitionSeconds;
        }
    }
    TESObjectWEAP::RangedData *porigranged = GetOrCreateRangedData(arData);
    porigranged->fSightedTransitionSeconds = arMod.StepValue(porigranged->fSightedTransitionSeconds, baseValue, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapcNumProjectiles("fPropModScaleWeapcNumProjectiles", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapcNumProjectiles("sPropModNameWeapcNumProjectiles", "cNumProjectiles");

bool GetRDcNumProjectiles(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    arDest.Set(arData.pRangedData ? arData.pRangedData->cNumProjectiles : 0);
    return true;
}

void ModRDcNumProjectiles(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    unsigned char baseValue = 1;
    if (apObj) {
        TESObjectWEAP::RangedData *prd = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->pRangedData;
        if (prd) {
            TESObjectWEAP::RangedData rangeorigdata = *prd;
            baseValue = rangeorigdata.cNumProjectiles;
        }
    }
    TESObjectWEAP::RangedData *porigranged = GetOrCreateRangedData(arData);
    porigranged->cNumProjectiles = arMod.StepValue(porigranged->cNumProjectiles, baseValue, acRank);
}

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

bool GetfSoundLevelMult(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fSoundLevelMult = arData.fSoundLevelMult;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fSoundLevelMult;
    return true;
}

void ModfSoundLevelMult(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fSoundLevelMult;
    else
        basedata = 0.0f;
    arData.fSoundLevelMult = arMod.StepValue(arData.fSoundLevelMult, basedata, acRank);
}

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

void ModfAttackSeconds(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata = apObj ? const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData() ? static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fAttackSeconds : 0.0f : 0.0f;
    arData.fAttackSeconds = arMod.StepValue(arData.fAttackSeconds, basedata, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfAttackActionPointCost("fPropModScaleWeapfAttackActionPointCost", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfAttackActionPointCost("sPropModNameWeapfAttackActionPointCost", "fAttackActionPointCost");

bool GetfAttackActionPointCost(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fAttackActionPointCost = arData.fAttackActionPointCost;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fAttackActionPointCost;
    return true;
}

void ModfAttackActionPointCost(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fAttackActionPointCost;
    else
        basedata = 0.0f;
    arData.fAttackActionPointCost = arMod.StepValue(arData.fAttackActionPointCost, basedata, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfFullPowerSeconds("fPropModScaleWeapfFullPowerSeconds", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfFullPowerSeconds("sPropModNameWeapfFullPowerSeconds", "fFullPowerSeconds");

bool GetfFullPowerSeconds(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fFullPowerSeconds = arData.fFullPowerSeconds;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fFullPowerSeconds;
    return true;
}

void ModfFullPowerSeconds(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fFullPowerSeconds;
    else
        basedata = 0.0f;
    arData.fFullPowerSeconds = arMod.StepValue(arData.fFullPowerSeconds, basedata, acRank);
}

SettingT<GameSettingCollection> fPropModScaleWeapfMinPowerPerShot("fPropModScaleWeapfMinPowerPerShot", 1.0f);
SettingT<GameSettingCollection> sPropModNameWeapfMinPowerPerShot("sPropModNameWeapfMinPowerPerShot", "fMinPowerPerShot");

bool GetfMinPowerPerShot(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fMinPowerPerShot = arData.fMinPowerPerShot;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fMinPowerPerShot;
    return true;
}

void ModfMinPowerPerShot(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fMinPowerPerShot;
    else
        basedata = 0.0f;
    arData.fMinPowerPerShot = arMod.StepValue(arData.fMinPowerPerShot, basedata, acRank);
}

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

bool GetfColorRemappingIndex(const TESObjectWEAP::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fColorRemappingIndex = arData.fColorRemappingIndex;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fColorRemappingIndex;
    return true;
}

void ModfColorRemappingIndex(TESObjectWEAP::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    bool bResult = apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData();
    if (bResult)
        basedata = static_cast<const TESObjectWEAP::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fColorRemappingIndex;
    else
        basedata = 0.0f;
    arData.fColorRemappingIndex = arMod.StepValue(arData.fColorRemappingIndex, basedata, acRank);
}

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

void TESObjectWEAP::RegisterWeaponFiredEvent(BSTEventSink<WeaponFiredEvent> *apSink) {
    WeaponUtils::WeaponFiredEventSource.RegisterSink(apSink);
}

void TESObjectWEAP::UnregisterWeaponFiredEvent(BSTEventSink<WeaponFiredEvent> *apSink) {
    WeaponUtils::WeaponFiredEventSource.UnregisterSink(apSink);
}

void TESObjectWEAP::SendWeaponFiredEvent(WeaponFiredEvent &arEvt) {
    WeaponUtils::WeaponFiredEventSource.Notify(arEvt);
}

TBO_InstanceData *TESObjectWEAP::CreateInstanceData(const TBO_InstanceData *apCopyFrom) const {
    InstanceData *pretdata;
    pretdata = new TESObjectWEAP::InstanceData;
    if (apCopyFrom)
        *pretdata = *static_cast<const InstanceData *>(apCopyFrom);
    else
        *pretdata = WeaponData;
    return pretdata;
}

TESObjectWEAP::InstanceData::InstanceData() {
    pAttackSound = 0;
    pAttackSound2D = 0;
    pAttackLoop = 0;
    pAttackFailSound = 0;
    pIdleSound = 0;
    pEquipSound = 0;
    pUnEquipSound = 0;
    pFastEquipSound = 0;
    pBlockBashData = 0;
    pImpactDataSet = 0;
    pNPCAddAmmoList = 0;
    pAmmo = 0;
    pEquipSlot = 0;
    pEffect = 0;
    pKeywords = 0;
    pAimModel = 0;
    pZoomData = 0;
    pRangedData = 0;
    pEnchantments = 0;
    pMaterialSwapA = 0;
    pDamageTypesA = 0;
    pActorValuesA = 0;
    fAttackSeconds = 0.3f;
    fReloadSpeed = 0.0f;
    fSpeed = 0.0f;
    fReach = 0.0f;
    fMinRange = 500.0f;
    fMaxRange = 2000.0f;
    fAttackDelaySec = 0.0f;
    fDamageToWeaponMult = 1.0f;
    fOutOfRangeDamageMult = 0.5f;
    fSecondaryDamage = 0.0f;
    fCriticalChargeBonus = 0.0f;
    fWeight = 0.0f;
    fSoundLevelMult = 1.0f;
    fAttackActionPointCost = 20.0f;
    fFullPowerSeconds = 0.0f;
    fMinPowerPerShot = 0.0f;
    fColorRemappingIndex = FLT_MAX;
    fCriticalDamageMult = 2.0f;
    eStaggerValue = STAGGER_MEDIUM;
    uiValue = 0;
    uiFlags = 256;
    eSoundLevel = SOUND_LEVEL_NORMAL;
    eHitBehavior = WHB_NORMAL;
    pSkill = 0;
    pResistance = 0;
    usAmmoCapacity = 0;
    usAttackDamage = 0;
    usRank = 0;
    cAccuracyBonus = 0;
    eType = '\0';
}

TESObjectWEAP::InstanceData::~InstanceData() {
    Clear();
}

bool TESObjectWEAP::InstanceData::operator==(const TESObjectWEAP::InstanceData &arCompare) const {
    return pAttackSound == arCompare.pAttackSound && pAttackSound2D == arCompare.pAttackSound2D && pAttackLoop == arCompare.pAttackLoop
        && pAttackFailSound == arCompare.pAttackFailSound && pIdleSound == arCompare.pIdleSound && pEquipSound == arCompare.pEquipSound
        && pUnEquipSound == arCompare.pUnEquipSound && pFastEquipSound == arCompare.pFastEquipSound
        && pBlockBashData == arCompare.pBlockBashData && pImpactDataSet == arCompare.pImpactDataSet
        && pNPCAddAmmoList == arCompare.pNPCAddAmmoList && pAmmo == arCompare.pAmmo && pEquipSlot == arCompare.pEquipSlot
        && pEffect == arCompare.pEffect && pKeywords == arCompare.pKeywords && pAimModel == arCompare.pAimModel
        && pZoomData == arCompare.pZoomData && fAttackSeconds == arCompare.fAttackSeconds && fReloadSpeed == arCompare.fReloadSpeed
        && fSpeed == arCompare.fSpeed && fReach == arCompare.fReach && fMinRange == arCompare.fMinRange
        && fMaxRange == arCompare.fMaxRange && fAttackDelaySec == arCompare.fAttackDelaySec
        && fDamageToWeaponMult == arCompare.fDamageToWeaponMult && fOutOfRangeDamageMult == arCompare.fOutOfRangeDamageMult
        && fSecondaryDamage == arCompare.fSecondaryDamage && fCriticalChargeBonus == arCompare.fCriticalChargeBonus
        && fWeight == arCompare.fWeight && fSoundLevelMult == arCompare.fSoundLevelMult
        && static_cast<signed char>(cAccuracyBonus) == static_cast<signed char>(arCompare.cAccuracyBonus)
        && fAttackActionPointCost == arCompare.fAttackActionPointCost && fFullPowerSeconds == arCompare.fFullPowerSeconds
        && fMinPowerPerShot == arCompare.fMinPowerPerShot && uiValue == arCompare.uiValue && uiFlags == arCompare.uiFlags
        && eSoundLevel == arCompare.eSoundLevel && eHitBehavior == arCompare.eHitBehavior && pSkill == arCompare.pSkill
        && pResistance == arCompare.pResistance && usAmmoCapacity == arCompare.usAmmoCapacity
        && fCriticalDamageMult == arCompare.fCriticalDamageMult && usAttackDamage == arCompare.usAttackDamage
        && usRank == arCompare.usRank && static_cast<unsigned char>(eType) == static_cast<unsigned char>(arCompare.eType)
        && eStaggerValue == arCompare.eStaggerValue && fColorRemappingIndex == arCompare.fColorRemappingIndex && ((!pRangedData
        && !arCompare.pRangedData) || (pRangedData && arCompare.pRangedData && *pRangedData == *arCompare.pRangedData));
}

void TESObjectWEAP::InstanceData::PostAttach3D(NiAVObject *ap3D, TESObjectREFR *apRef) const {
    TBO_InstanceData::PostAttach3D(ap3D, apRef);
    NiNode *pcurNode = ap3D ? ap3D->IsNode() : nullptr;
    if (pcurNode && AutomaticWeaponCombinationS && pcurNode->IsNode()) {
        NiPointer<NiNode> spnodeToCombine;
        auto findNodeToCombine = [&](NiNode *apNode) -> BSVisit::BSVisitControl {
            if (apNode) {
                bool hasFadeNodeChild = false;
                apNode->ForEachChild([&](NiAVObject *apObj) -> BSContainer::ForEachResult {
                    NiNode *pnode = apObj->IsFadeNode();
                    if (pnode) {
                        hasFadeNodeChild = true;
                        return BSContainer::Stop;
                    }
                    return BSContainer::Continue;
                });
                if (hasFadeNodeChild)
                    return BSVisit::Continue;
            }
            spnodeToCombine = apNode;
            return BSVisit::Stop;
        };
        BSVisit::TraverseScenegraphNodes(pcurNode, findNodeToCombine);
        BSGraphics::Utility::CombineIntoCombinedTriShapes(spnodeToCombine, true, nullptr, nullptr);
        spnodeToCombine->SetWorldBoundChange(false);
    }
}

void TESObjectWEAP::CopyHelper(TESObjectWEAP *apCopy) {
    pEmbeddedWeaponMod = apCopy->pEmbeddedWeaponMod;
    if (GetTemporary() || (apCopy->Get1stPersonModel() && apCopy->Get1stPersonModel()->GetModelLength())) {
        if (!Get1stPersonModel())
            p1stPersonModel = new BGSModelMaterialSwap;
    } else {
        bool bResult = !GetTemporary() && Get1stPersonModel() && !(apCopy->Get1stPersonModel()
            && apCopy->Get1stPersonModel()->GetModelLength());
        if (bResult) {
            delete Get1stPersonModel();
            p1stPersonModel = 0;
        }
    }
    if (Get1stPersonModel() && (apCopy->Get1stPersonModel() && apCopy->Get1stPersonModel()->GetModelLength()))
        Get1stPersonModel()->CopyComponent(apCopy->Get1stPersonModel());
    if (!GetInitialized()) {
        WeaponData.pAimModel = 0;
        WeaponData.pZoomData = 0;
    }
    WeaponData = apCopy->WeaponData;
    SetMeleeAttackSpeed(apCopy->GetMeleeAttackSpeed());
}

BGSTextureSet *TESObjectWEAP::GetDecalTextureSet(unsigned int aehkMatType, const TESObjectWEAP::InstanceData *apData) const {
    BGSImpactDataSet *pImpactDataSet = apData ? apData->pImpactDataSet : WeaponData.pImpactDataSet;
    if (pImpactDataSet) {
        BGSImpactData *pImpactData = pImpactDataSet->GetImpactData(aehkMatType);
        if (pImpactData)
            return pImpactData->GetDecalTextureSet();
        return 0;
    }
    return 0;
}

BGSImpactData *TESObjectWEAP::GetImpactData(unsigned int aehkMatType, const TESObjectWEAP::InstanceData *apData) const {
    BGSImpactDataSet *pImpactDataSet = apData ? apData->pImpactDataSet : WeaponData.pImpactDataSet;
    if (pImpactDataSet)
        return pImpactDataSet->GetImpactData(aehkMatType);
    return 0;
}

void TESObjectWEAP::SetFireSeconds(float afVal) {
    if (!WeaponData.pRangedData) {
        AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 2060);
        WeaponData.pRangedData = new TESObjectWEAP::RangedData;
    }
    if (WeaponData.pRangedData)
        WeaponData.pRangedData->fFireSeconds = afVal;
}

void TESObjectWEAP::SetIronSightFOV(float afVal) {
    bool bResult = afVal != BGSZoomData::fDefaultFOVMult && !WeaponData.pZoomData;
    if (bResult) {
        AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 2085);
        WeaponData.pZoomData = new BGSZoomData;
        WeaponData.pZoomData->SetTemporary();
    }
    if (WeaponData.pZoomData)
        WeaponData.pZoomData->ZoomData.fFOVMult = afVal;
}

namespace {

template <class SetValueFunc, class T>
void SetRangedData(const SetValueFunc &arSetValueFunc, TESObjectWEAP::InstanceData &arData, T aDefaultValue, T aSetValue) {
    if (aSetValue != aDefaultValue && !arData.pRangedData) {
        AutoMemContext tempMemContext(MC_GAME_FORMS, true, "..\\Shared\\TESForms\\Objects\\TESObjectWEAP.cpp", 2120);
        arData.pRangedData = new TESObjectWEAP::RangedData;
    }
    if (arData.pRangedData)
        arSetValueFunc(*arData.pRangedData, aSetValue);
}

}  // namespace

void TESObjectWEAP::SetFiringRumbleLeftMotorStrength(float afStrength) {
    SetRangedData([](RangedData &arData, float afVal) { arData.fFiringRumbleLeftMotorStrength = afVal; }, WeaponData, 0.5f, afStrength);
}

void TESObjectWEAP::SetFiringRumbleRightMotorStrength(float afStrength) {
    SetRangedData([](RangedData &arData, float afVal) { arData.fFiringRumbleRightMotorStrength = afVal; }, WeaponData, 1.0f, afStrength);
}

void TESObjectWEAP::SetFiringRumbleDuration(float afDuration) {
    SetRangedData([](RangedData &arData, float afVal) { arData.fFiringRumbleDuration = afVal; }, WeaponData, 0.33f, afDuration);
}

void TESObjectWEAP::SetRumblePattern(WEAPON_RUMBLE_PATTERN aeRP) {
    SetRangedData([](RangedData &arData, WEAPON_RUMBLE_PATTERN aePattern) { arData.eRumblePattern = aePattern; }, WeaponData,
                  RUMBLE_CONSTANT, aeRP);
}

void TESObjectWEAP::SetFiringRumblePeriod(unsigned int afRumblePeriod) {
    SetRangedData([](RangedData &arData, unsigned int auiVal) { arData.fRumblePeriod = auiVal; }, WeaponData, 0u, afRumblePeriod);
}

void TESObjectWEAP::SetNumProjectiles(unsigned char aucProjectiles) {
    SetRangedData([](RangedData &arData, unsigned char aucVal) { arData.cNumProjectiles = aucVal; }, WeaponData,
                  static_cast<unsigned char>(1), aucProjectiles);
}

void TESObjectWEAP::SetOverrideProjectile(BGSProjectile *apProj) {
    SetRangedData([](RangedData &arData, BGSProjectile *apSetProj) { arData.pOverrideProjectile = apSetProj; }, WeaponData,
                  static_cast<BGSProjectile *>(nullptr), apProj);
}

void TESObjectWEAP::SetReloadSeconds(float afSeconds) {
    SetRangedData([](RangedData &arData, float afVal) { arData.fReloadSeconds = afVal; }, WeaponData, 0.0f, afSeconds);
}

void TESObjectWEAP::SetBoltChargeSeconds(float afSeconds) {
    SetRangedData([](RangedData &arData, float afVal) { arData.fBoltChargeSeconds = afVal; }, WeaponData, 0.0f, afSeconds);
}

void TESObjectWEAP::SetSightedTransitionSeconds(float afSeconds) {
    SetRangedData([](RangedData &arData, float afVal) { arData.fSightedTransitionSeconds = afVal; }, WeaponData, 0.25f, afSeconds);
}

void TESObjectWEAP::Set1stPersonModel(BGSModelMaterialSwap *apModel) {
    if (apModel && apModel->QModelAsFixedString().QLength() != 0) {
        if (!p1stPersonModel)
            p1stPersonModel = new BGSModelMaterialSwap;
        p1stPersonModel->CopyComponent(apModel);
    } else if (p1stPersonModel) {
        delete p1stPersonModel;
        p1stPersonModel = 0;
    }
}

SettingT<GameSettingCollection> fStaggerDaggerAR("fStaggerDaggerAR", 5.0f);
SettingT<GameSettingCollection> fStagger1WeapAR("fStagger1WeapAR", 10.0f);
SettingT<GameSettingCollection> fStagger2WeapAR("fStagger2WeapAR", 15.0f);
SettingT<GameSettingCollection> fStaggerBowAR("fStaggerBowAR", 5.0f);

float TESObjectWEAP::GetStaggerArmorRating() const {
    float fresult = 0.0f;
    switch (QWeaponType()) {
    case WEAPON_ONE_HAND_DAGGER:
        fresult = fStaggerDaggerAR.Float();
        break;
    case WEAPON_ONE_HAND_SWORD:
    case WEAPON_ONE_HAND_AXE:
    case WEAPON_ONE_HAND_MACE:
        fresult = fStagger1WeapAR.Float();
        break;
    case WEAPON_TWO_HAND_SWORD:
    case WEAPON_TWO_HAND_AXE:
        fresult = fStagger2WeapAR.Float();
        break;
    case WEAPON_BOW:
        fresult = fStaggerBowAR.Float();
        break;
    }
    return fresult;
}

TESObjectWEAP *TESObjectWEAP::FindEmbeddedWeaponForModAndEquipSlot(BGSMod::Attachment::Mod *apMod, BGSEquipSlot *apSlot,
                                                                   BSScrapArray<TESObjectWEAP *> *apAllMatchingA) {
    TESObjectWEAP *pretweap = nullptr;
    TESObjectWEAP *pbackup = nullptr;
    TESDataHandler::QInstance().ForEachFormOfType(WEAP_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
        TESObjectWEAP *pweap = static_cast<TESObjectWEAP *>(apForm);
        if (pweap->QEmbeddedWeaponMod() == apMod) {
            BGSEquipSlot *pweaponslot = pweap->GetEquipSlot(nullptr);
            if (!apSlot || (pweaponslot && pweaponslot->UsesSlot(apSlot, true))) {
                pretweap = pweap;
                if (apAllMatchingA)
                    apAllMatchingA->Add(pweap);
            } else if (!pbackup) {
                pbackup = pweap;
            }
        }
        return pretweap && !apAllMatchingA ? BSContainer::Stop : BSContainer::Continue;
    });
    return pretweap ? pretweap : pbackup;
}

void TESObjectWEAP::EjectShellCasing(TESObjectREFR &arSource, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSEquipIndex aEquipIndex) {
    if (arWeapon) {
        Actor *pactor = arSource.IsActor();
        TESAmmo *pcurrentAmmo = pactor ? pactor->GetCurrentAmmo(aEquipIndex) : arWeapon->QAmmo(arWeapon.QInstanceData());
        if (pcurrentAmmo && pcurrentAmmo->QShellCasing().GetModelLength() && !Main::GetSceneIsComplex()) {
            static const BSFixedString strCasingConnect("P-Casing");
            AIProcess *pactorAIProcess = pactor ? pactor->GetCurrentAIProcess() : nullptr;
            NiNode *pweaponBone =
                pactorAIProcess ? pactorAIProcess->GetWeaponBone(*pactor, pactor->GetCurrentBiped(), aEquipIndex) : nullptr;
            NiPoint3 shellTranslate(NiPoint3::INFINITY_POINT3);
            NiMatrix3 shellRotate(NiMatrix3::IDENTITY);
            bool bfoundCasingConnect = false;
            if (pweaponBone) {
                BSVisit::TraverseScenegraphNodes(pweaponBone, [&](NiNode *apNode) -> BSVisit::BSVisitControl {
                    if (apNode) {
                        BSConnectPoint::ForEachParent(
                            apNode, [&](const BSTSmartPointer<BSConnectPoint::Parent> &aspParent) -> BSContainer::ForEachResult {
                                if (aspParent->QName() == strCasingConnect) {
                                    NiNode *pconnectPointParent = aspParent->FindParent(apNode, nullptr, nullptr);
                                    if (pconnectPointParent) {
                                        bfoundCasingConnect = true;
                                        shellTranslate = NiPoint3(pconnectPointParent->GetWorldRotate() * aspParent->QPos()) + pconnectPointParent->GetWorldTranslate();
                                        aspParent->QRot().ToRotation(shellRotate);
                                        shellRotate = pconnectPointParent->GetWorldRotate() * shellRotate;
                                    }
                                }
                                return bfoundCasingConnect ? BSContainer::Stop : BSContainer::Continue;
                            });
                    }
                    return bfoundCasingConnect ? BSVisit::Stop : BSVisit::Continue;
                });

                if (bfoundCasingConnect) {
                    const bool bplayerShell = pactor && pactor->QIsPlayer();
                    if (bplayerShell)
                        shellTranslate += NiTransform::QPlayerAdjust();

                    if ((arSource.GetLocationOnReference() - Main::WorldRootCamera()->GetWorldTranslate()).SqrLength() <=
                        fGunShellCameraDistance.Float() * fGunShellCameraDistance.Float()) {
                        NiPoint3 shellLinearVelocity;
                        shellRotate.GetCol(2, shellLinearVelocity);
                        const float flower = -fGunShellDirectionRandomize.Float();
                        const float fupper = fGunShellDirectionRandomize.Float();
                        shellLinearVelocity += NiPoint3(RandomFloat(flower, fupper), RandomFloat(flower, fupper), RandomFloat(flower, fupper));
                        shellLinearVelocity *= fGunShellEjectSpeed.Float();

                        NiPoint3 sourceVelocity;
                        arSource.GetLinearVelocity(sourceVelocity);
                        shellLinearVelocity += sourceVelocity;

                        NiPoint3 shellAngularVelocity;
                        NiPoint3 angle(fGunShellRotateSpeed.Float(), 0.0f, 0.0f);
                        shellAngularVelocity = shellRotate * angle;

                        NiPointer<BSTempEffectDebris> spshell(
                            new BSTempEffectDebris(arSource.GetParentCell(), fGunShellLifetime.Float(), pcurrentAmmo->QShellCasing().GetModel(),
                                                   &arSource, shellTranslate, shellRotate, shellLinearVelocity, shellAngularVelocity, 1.0f,
                                                   false, true, bplayerShell && !pPlayer->Is3rdPersonVisible()));
                    }
                }
            }
        }
    }
}

int TESObjectWEAP::GetSoundLevelValue(const TESObjectWEAP::InstanceData *apData) const {
    if (apData)
        return AiFormulas::GetSoundLevelValue(apData->eSoundLevel, apData->fSoundLevelMult);
    return AiFormulas::GetSoundLevelValue(WeaponData.eSoundLevel, WeaponData.fSoundLevelMult);
}



float TESObjectWEAP::GetSneakAttackMultiplier() const {
    if (static_cast<unsigned char>(WeaponData.eType) <= 11)
        return CombatSneakAttackMultipliersA[WeaponData.eType]->Float();
    return 1.0f;
}

BGSKeyword *TESObjectWEAP::GetDefaultKeyword() const {
    return static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_TYPEKEY_WEAP));
}

BGSKeywordForm *TESObjectWEAP::InstanceData::GetKeywordData() const {
    return pKeywords;
}

void TESObjectWEAP::InstanceData::DeleteKeywordData() {
    delete pKeywords;
    pKeywords = 0;
}

BGSBlockBashData *TESObjectWEAP::InstanceData::GetBlockBashData() const {
    return pBlockBashData;
}

void TESObjectWEAP::InstanceData::DeleteBlockBashData() {
    delete pBlockBashData;
    pBlockBashData = 0;
}

BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *TESObjectWEAP::InstanceData::GetEnchantmentArray() const {
    return pEnchantments;
}

BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> *TESObjectWEAP::InstanceData::GetMaterialSwapArray() const {
    return pMaterialSwapA;
}

float TESObjectWEAP::InstanceData::GetWeight() const {
    return fWeight;
}

int TESObjectWEAP::InstanceData::GetValue() const {
    return uiValue;
}

float TESObjectWEAP::InstanceData::GetColorRemappingIndex() const {
    return fColorRemappingIndex;
}

TESObjectWEAP::RangedData::RangedData()
    : pOverrideProjectile(nullptr), fFireSeconds(0.0f), fFiringRumbleLeftMotorStrength(0.5f), fFiringRumbleRightMotorStrength(1.0f),
      fFiringRumbleDuration(0.33f), fReloadSeconds(0.0f), fBoltChargeSeconds(0.0f), fSightedTransitionSeconds(0.25f), fRumblePeriod(0),
      eRumblePattern(RUMBLE_CONSTANT), cNumProjectiles(1) {}

float TESObjectWEAP::CalcSightsAdjustedFOV(float afDefaultFOV, const TESObjectWEAP::InstanceData *apData) const {
    float fadjustedFOV = BGSZoomData::fDefaultFOVMult;
    float fval = fadjustedFOV;
    BGSZoomData *reference = 0;
    if (apData)
        reference = apData->pZoomData;
    if (!reference)
        reference = WeaponData.pZoomData;
    if (reference)
        fval = reference->ZoomData.fFOVMult;
    if (fval > 0.0f && afDefaultFOV != fadjustedFOV)
        return BSATan(tanf(DEG_TO_RAD * afDefaultFOV * 0.5f) / fval) * 2.0f * RAD_TO_DEG;
    return afDefaultFOV;
}

float TESObjectWEAP::QDefaultFOVMult() {
    return BGSZoomData::fDefaultFOVMult;
}

WeaponFiredEvent::~WeaponFiredEvent() {}

void TESObjectWEAP::CollectSoundKeywords(BSScrapArray<const BGSKeyword *> &arOutArray, const InstanceData *apData) const {
    const BGSKeywordForm *pkeyworddata = GetInstanceKeywordData(apData);
    if (pkeyworddata) {
        pkeyworddata->ForEachKeyword([&](BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
            if (apKeyword && BGSKeyword::GetIndexForTypedKeyword(apKeyword, BGSKeyword::Sound) != 0xFFFF)
                arOutArray.Add(apKeyword);
            return BSContainer::Continue;
        });
    }
}

const char *TESObjectWEAP::GetMeleeAttackSpeedLabel(MELEE_ATTACK_SPEED aSpeed) {
    return pMeleeAttackSpeedLabels[aSpeed];
}
