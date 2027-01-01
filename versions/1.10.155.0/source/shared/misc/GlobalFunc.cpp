#include <string.h>
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsgrassshaderproperty.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/globalfunc.local.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesworldspace.h"

void GetCollisionObjectByIndex(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
void GetCollisionObjectIndex(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
extern SettingT<INISettingCollection> bLoadMarkers;
extern SettingT<INISettingCollection> bShowMarkersGame;
bool BoundInFrustum(const NiBound &, NiCamera *);
bool RecurseAndGetObjectIndexInSceneGraph(NiAVObject *, NiAVObject *, int &, bool, bool);
NiAVObject *RecurseAndGetObjectByIndexInSceneGraph(NiAVObject *, int &, bool, bool);
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *, NiAVObject *, int &, bool, bool, bool);
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *, BSShaderProperty *, int &, bool, bool, bool);
NiAVObject *RecurseAndGetGeometryByIndexInSceneGraph(NiAVObject *, int &, bool, bool, bool);
extern const char *const RACE_HEAD_NODE_NAME_SKINNED;

void RunOnPreDisplayOnAllControllers(NiObjectNET *apObj) {
    if (!apObj)
        return;
    for (NiTimeController *pcontroller = apObj->GetControllers(); pcontroller; pcontroller = pcontroller->GetNext())
        pcontroller->OnPreDisplay();
    NiNode *pnode = apObj->IsNode();
    if (pnode) {
        for (unsigned int n = 0; n < pnode->GetArrayCount(); ++n)
            RunOnPreDisplayOnAllControllers(pnode->GetAt(n));
    }
}

namespace {

bool EditorMarkerRemover::RemoveMarkersFromPalette() {
    bool bResult = false;
    if (spPalette)
        bResult = true;
    return bResult;
}

void EditorMarkerRemover::DetachFromParent(NiAVObject *apObject) {
    if (bLoadMarkers.Bool())
        apObject->SetAppCulled(!bShowMarkersGame.Bool());
    else if (apObject->GetParent())
        apObject->GetParent()->DetachChild(apObject);
}

}  // namespace

bool NodeInFrustum(NiAVObject *apObject, NiCamera *apCamera) {
    if (apObject)
        return BoundInFrustum(apObject->GetWorldBound(), apCamera);
    return false;
}

int GetCollisionObjectIndexInSceneGraph(NiAVObject *apRoot, bhkNPCollisionObject *apCollision, bool abIgnoreWeaponBone,
    bool abIgnoreFadeNodes, bool abIgnoreArrows) {
    bhkWorldNS::ObjectRecData recData;
    recData.uDataA[1].p = apCollision;
    recData.uDataA[0].i = 0;
    recData.eAction = bhkWorldNS::OA_TOTAL;
    recData.bRecurse = true;
    recData.uDataA[2].i = 0xFFFFFFFF;
    unsigned int flags = 0;
    if (abIgnoreWeaponBone)
        flags = 1;
    recData.uDataA[3].i = flags;
    if (abIgnoreFadeNodes)
        recData.uDataA[3].i |= 2;
    if (abIgnoreArrows)
        recData.uDataA[3].i |= 4;
    bhkWorld::DoObjectRec(apRoot, recData, GetCollisionObjectIndex);
    if (recData.uDataA[2].i != 0xFFFFFFFF)
        return recData.uDataA[2].i;
    return -1;
}

bhkNPCollisionObject *GetCollisionObjectByIndexInSceneGraph(NiAVObject *apRoot, int aiIndex, bool abIgnoreWeaponBone,
    bool abIgnoreFadeNodes, bool abIgnoreArrows) {
    bhkWorldNS::ObjectRecData recData;
    recData.uDataA[0].i = 0;
    recData.uDataA[1].p = 0;
    recData.uDataA[2].i = aiIndex;
    recData.eAction = bhkWorldNS::OA_TOTAL;
    recData.bRecurse = true;
    unsigned int flags = 0;
    if (abIgnoreWeaponBone)
        flags = 1;
    recData.uDataA[3].i = flags;
    if (abIgnoreFadeNodes)
        recData.uDataA[3].i |= 2;
    if (abIgnoreArrows)
        recData.uDataA[3].i |= 4;
    bhkWorld::DoObjectRec(apRoot, recData, GetCollisionObjectByIndex);
    return static_cast<bhkNPCollisionObject *>(recData.uDataA[1].p);
}

int GetObjectCountInSceneGraph(NiAVObject *apRoot, bool abIgnoreDecals, bool abIgnoreSkinnedDecals) {
    int icount = 0;
    if (apRoot) {
        if ((!abIgnoreDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Decal", 5)))
            && (!abIgnoreSkinnedDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Skinned Decal", 5))))
            icount = 1;
        NiNode *pnode = apRoot->IsNode();
        if (pnode) {
            for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i)
                icount += GetObjectCountInSceneGraph(pnode->GetAt(i), abIgnoreDecals, abIgnoreSkinnedDecals);
        }
    }
    return icount;
}

bool RecurseAndGetObjectIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, int &ariIndex, bool abIgnoreDecals,
    bool abIgnoreSkinnedDecals) {
    if (apRoot == apObject)
        return true;
    if (apRoot) {
        if ((!abIgnoreDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Decal", 5)))
            && (!abIgnoreSkinnedDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Skinned Decal", 13))))
            ++ariIndex;
        NiNode *pnode = apRoot->IsNode();
        if (pnode) {
            for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i) {
                bool bresult = RecurseAndGetObjectIndexInSceneGraph(pnode->GetAt(i), apObject, ariIndex, abIgnoreDecals,
                    abIgnoreSkinnedDecals);
                if (bresult)
                    return bresult;
            }
        }
    }
    return false;
}

int GetObjectIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, bool abIgnoreDecals, bool abIgnoreSkinnedDecals) {
    int iValue = 0;
    return RecurseAndGetObjectIndexInSceneGraph(apRoot, apObject, iValue, abIgnoreDecals, abIgnoreSkinnedDecals) ? iValue : -1;
}

NiAVObject *RecurseAndGetObjectByIndexInSceneGraph(NiAVObject *apRoot, int &ariIndex, bool abIgnoreDecals, bool abIgnoreSkinnedDecals) {
    if (!apRoot)
        return 0;
    if ((!abIgnoreDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Decal", 5)))
        && (!abIgnoreSkinnedDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Skinned Decal", 13)))) {
        if (!ariIndex)
            return apRoot;
        --ariIndex;
    }
    NiNode *pnode = apRoot->IsNode();
    if (pnode) {
        for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i) {
            NiAVObject *presult = RecurseAndGetObjectByIndexInSceneGraph(pnode->GetAt(i), ariIndex, abIgnoreDecals, abIgnoreSkinnedDecals);
            if (presult)
                return presult;
        }
    }
    return 0;
}

NiAVObject *GetObjectByIndexInSceneGraph(NiAVObject *apRoot, int aiIndex, bool abIgnoreDecals, bool abIgnoreSkinnedDecals) {
    if (aiIndex == -1)
        return 0;
    int iValue = aiIndex;
    return RecurseAndGetObjectByIndexInSceneGraph(apRoot, iValue, abIgnoreDecals, abIgnoreSkinnedDecals);
}

int GetGeometryCountInSceneGraph(NiAVObject *apRoot, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals) {
    int icount = 0;
    if (apRoot) {
        if (apRoot->IsTriShape()) {
            if ((!abIgnoreDecals || (apRoot->GetName() && strncmp(apRoot->GetName(), "Decal", 5))) && (!abIgnoreSkinnedDecals
                || (apRoot->GetName() && strncmp(apRoot->GetName(), "Skinned Decal", 13))) && (!abRestrictToBlocks
                || !strncmp(apRoot->GetName(), "Block (", 7)))
                icount = 1;
        } else {
            NiNode *pnode = apRoot->IsNode();
            if (pnode) {
                for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i)
                    icount += GetGeometryCountInSceneGraph(pnode->GetAt(i), abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals);
            }
        }
    }
    return icount;
}

bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, int &ariIndex, bool abIgnoreDecals,
    bool abRestrictToBlocks, bool abIgnoreSkinnedDecals) {
    if (apRoot == apObject)
        return true;
    if (!apRoot)
        return false;
    if (apRoot->IsTriShape()) {
        if (!abIgnoreDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Decal", 5))) {
            if (!abIgnoreSkinnedDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Skinned Decal", 13))) {
                if (!abRestrictToBlocks || !strncmp(apRoot->GetName().QString(), "Block (", 7))
                    ++ariIndex;
            }
        }
    }
    NiNode *pnode = apRoot->IsNode();
    if (!pnode)
        return false;
    for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i) {
        bool bresult = RecurseAndGetGeometryIndexInSceneGraph(pnode->GetAt(i), apObject, ariIndex, abIgnoreDecals, abRestrictToBlocks,
            abIgnoreSkinnedDecals);
        if (bresult)
            return bresult;
    }
    return false;
}

int GetGeometryIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, bool abIgnoreDecals, bool abRestrictToBlocks,
                                 bool abIgnoreSkinnedDecals) {
    int iValue = 0;
    return RecurseAndGetGeometryIndexInSceneGraph(apRoot, apObject, iValue, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals) ?
        iValue : -1;
}

bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *apRoot, BSShaderProperty *apShaderProperty, int &ariIndex, bool abIgnoreDecals,
    bool abRestrictToBlocks, bool abIgnoreSkinnedDecals) {
    if (apRoot) {
        BSTriShape *pgeom = apRoot->IsTriShape();
        if (pgeom) {
            BSShaderProperty *pProp = static_cast<BSShaderProperty *>((pgeom->QProperty(1)
                && pgeom->QProperty(1)->IsExactKindOf(&BSLightingShaderProperty::ms_RTTI)) || (pgeom->QProperty(1)
                && pgeom->QProperty(1)->IsExactKindOf(&BSGrassShaderProperty::ms_RTTI)) ? pgeom->QProperty(1) : 0);
            if (pProp == apShaderProperty)
                return true;
            if ((!abIgnoreDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Decal", 5)))
                && (!abIgnoreSkinnedDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Skinned Decal",
                13))) && (!abRestrictToBlocks || !strncmp(apRoot->GetName().QString(), "Block (", 7)))
                ++ariIndex;
        }
        NiNode *pnode = apRoot->IsNode();
        if (pnode) {
            for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i) {
                bool bresult = RecurseAndGetGeometryIndexInSceneGraph(pnode->GetAt(i), apShaderProperty, ariIndex, abIgnoreDecals,
                    abRestrictToBlocks, abIgnoreSkinnedDecals);
                if (bresult)
                    return bresult;
            }
        }
        return false;
    }
    return false;
}

int GetGeometryIndexInSceneGraph(NiAVObject *apRoot, BSShaderProperty *apObject, bool abIgnoreDecals, bool abRestrictToBlocks,
                                 bool abIgnoreSkinnedDecals) {
    int iValue = 0;
    return RecurseAndGetGeometryIndexInSceneGraph(apRoot, apObject, iValue, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals) ?
        iValue : -1;
}

NiAVObject *GetGeometryByIndexInSceneGraph(NiAVObject *apRoot, int aiIndex, bool abIgnoreDecals, bool abRestrictToBlocks,
                                           bool abIgnoreSkinnedDecals) {
    if (aiIndex == -1)
        return 0;
    int iValue = aiIndex;
    return RecurseAndGetGeometryByIndexInSceneGraph(apRoot, iValue, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals);
}

NiTimeController *FindFirstNiTimeControllerRecurse(NiAVObject *apObject) {
    NiTimeController *ptimeController = apObject->GetController(&NiTimeController::ms_RTTI);
    if (ptimeController)
        return ptimeController;
    NiNode *pnode = apObject->IsNode();
    if (pnode) {
        for (unsigned int i = 0; i < pnode->GetArrayCount() && !ptimeController; ++i) {
            NiAVObject *pchild = pnode->GetAt(i);
            if (pchild)
                ptimeController = FindFirstNiTimeControllerRecurse(pchild);
        }
    }
    return ptimeController;
}

void RemoveAlphaProperties(NiAVObject *apObject) {
    if (apObject)
        apObject->AttachProperty(0);
}

namespace {

BSVisit::BSVisitControl ResetParticleSystems(BSGeometry *apGeom) {
    if (!apGeom)
        return BSVisit::Continue;
    const NiRTTI *pkTmp = apGeom->GetRTTI();
    if (!pkTmp)
        return BSVisit::Continue;
    do {
        if (pkTmp == &NiParticleSystem::ms_RTTI) {
            static_cast<NiParticleSystem *>(apGeom)->ResetParticleSystem();
            return BSVisit::Continue;
        }
        pkTmp = pkTmp->GetBaseRTTI();
    } while (pkTmp);
    return BSVisit::Continue;
}

}  // namespace

void SetPhase(NiObjectNET *apObj, float afPhase) {
    if (apObj) {
        for (NiTimeController *pcont = apObj->GetControllers(); pcont; pcont = pcont->GetNext())
            pcont->SetPhase(afPhase);
        NiNode *pnode = apObj->IsNode();
        if (pnode) {
            for (unsigned int n = 0; n < pnode->GetArrayCount(); ++n)
                SetPhase(pnode->GetAt(n), afPhase);
        }
    }
}

bool GetLocationCellOrWorld(TESForm *apLocation, TESObjectCELL *&arpCell, TESWorldSpace *&arpWorld) {
    arpCell = 0;
    arpWorld = 0;
    if (apLocation) {
        if (apLocation->GetFormTypeAsChar() == 74) {
            arpWorld = static_cast<TESWorldSpace *>(apLocation);
            return true;
        }
        if (apLocation->GetFormTypeAsChar() == 63) {
            arpCell = static_cast<TESObjectCELL *>(apLocation);
            return true;
        }
        return false;
    }
    return false;
}

TESObjectCELL *GetLocationCell(TESForm *apLocationForm, const NiPoint3 &arLocation) {
    if (!apLocationForm)
        return 0;
    if (apLocationForm->GetFormTypeAsChar() == 63)
        return static_cast<TESObjectCELL *>(apLocationForm);
    return static_cast<TESWorldSpace *>(apLocationForm)->GetCellFromWorldCoord(arLocation);
}

namespace FixedStrings {

const BSFixedString strBip01Spine("NPC Spine [Spn0]");
const BSFixedString strBip01Spine2("NPC Spine2 [Spn2]");
const BSFixedString strSpecialIdle_AreaEffect("SpecialIdle_AreaEffect");
const BSFixedString strAttachSound("AttachSound");
const BSFixedString strSoundMarker("Sound Marker");
const BSFixedString strSkinnedDecalNode("Skinned Decal Node");
const BSFixedString strDecalNode("Decal Node");
const BSFixedString strModelSwapNode("ModelSwapNode");
const BSFixedString strRefAttachNode("REF_ATTACH_NODE");
const BSFixedString strOpenString("Open");
const BSFixedString strCloseString("Close");
const BSFixedString strDVPG("DVPG");
const BSFixedString strPrn("Prn");
const BSFixedString strWeapon("Weapon");
const BSFixedString strWeaponLeft("WeaponLeft");
const BSFixedString strSwordBone("WeaponSword");
const BSFixedString strDaggerBone("WeaponDagger");
const BSFixedString strAxeBone("WeaponAxe");
const BSFixedString strMaceBone("WeaponMace");
const BSFixedString strShieldBone("Shield");
const BSFixedString strWeapBackBone("WeaponBack");
const BSFixedString strBowBone("WeaponBow");
const BSFixedString strQuiverBone("Quiver");
const BSFixedString strEditorMarker("EditorMarker");
const BSFixedString strArrow("Arrow");
const BSFixedString strArrowQuiver("ArrowQuiver");
const BSFixedString strMarkerSource("MarkerSource");
const BSFixedString strMarkerTarget("MarkerTarget");
const BSFixedString strAttachLight("p-AttachLight");
const BSFixedString strAttachLightOverride("p-AttachLightOverride");
const BSFixedString strUnequip("Unequip");
const BSFixedString strLaserSightsName("LaserSight");
const BSFixedString strAimSightsName("AimSight");
const BSFixedString strDecal("Decal");
const BSFixedString strPermanentDecal("Permanent Decal");
const BSFixedString strArrow0("Arrow:0");
const BSFixedString strRaceHeadSkinned(RACE_HEAD_NODE_NAME_SKINNED);
const BSFixedString strPinnedLimb("PinnedLimb");
const BSFixedString strBackpack("Backpack");
const BSFixedString strProjectileNode("ProjectileNode");
const BSFixedString strBlastRadiusNode("BlastRadiusNode");
const BSFixedString strTorchFire("TorchFire");
const BSFixedString strLightOn("##LightOn");
const BSFixedString strNifRound("##NifRound");
const BSFixedString strScb("Scb");
const BSFixedString strUpperBody("UpperBody");
const BSFixedString strLightOff("##LightOff");
const BSFixedString strHeadMagicNode("Head");
const BSFixedString strLeftMagicNode("NPC L MagicNode [LMag]");
const BSFixedString strRightMagicNode("NPC R MagicNode [RMag]");
const BSFixedString strMagicLeft("MagicLeft");
const BSFixedString strMagicRight("MagicRight");
const BSFixedString strMagicOther("MagicOther");
const BSFixedString strCameraControlNode("Camera Control");
const BSFixedString strHorseSaddleNode("SaddleBone");
const BSFixedString strPerchFireNode("PerchFireNode");
const BSFixedString strLimbNodeName("Severed Limbs");
const BSFixedString strAmmoSingle("AmmoSingle");
const BSFixedString strAmmoMultiple("AmmoMultiple");
const BSFixedString strBodyMorphOffset("fBodyMorphOffset");
const BSFixedString strGraphDeleting("GraphDeleting");
const BSFixedString strIsShouting("IsShouting");
const BSFixedString strIsPlayer("IsPlayer");
const BSFixedString strIsNPC("IsNPC");
const BSFixedString striIsPlayer("iIsPlayer");
const BSFixedString strAnimVariableScaleName("fScale");
const BSFixedString strFemaleOffset("FemaleOffset");
const BSFixedString strIsFirstPerson("IsFirstPerson");
const BSFixedString strHumanoidFootIKEnable("bHumanoidFootIKEnable");
const BSFixedString strSyncLocomotionState("iSyncIdleLocomotion");
const BSFixedString strSyncTurnState("iSyncTurnState");
const BSFixedString strIsVoiceReady("bVoiceReady");
const BSFixedString strIsFemale("bIsFemale");
const BSFixedString strIsLeftCastReady("bMLh_Ready");
const BSFixedString strIsRightCastReady("bMRh_Ready");
const BSFixedString strHitFrame("HitFrame");
const BSFixedString strWantSprint("iSyncSprintState");
const BSFixedString strWeaponAdjust("weapAdj");
const BSFixedString strWeaponSpeed("weaponSpeedMult");
const BSFixedString strLeftWeaponSpeed("leftWeaponSpeedMult");
const BSFixedString strBowZoom("BowZoom");
const BSFixedString strIsBowZoomed("bBowZoomed");
const BSFixedString strLeftGraphName("bLeftHand");
const BSFixedString strRightGraphName("bRightHand");
const BSFixedString strInjured("Injured");
const BSFixedString strLand("Land");
const BSFixedString strCrashLand("bCrashLand");
const BSFixedString strLandTypeIndex("LandTypeIndex");
const BSFixedString strActorResponse("ActorResponse");
const BSFixedString strPlayerResponse("PlayerCharacterResponse");
const BSFixedString strMaxHeadTrackAngle("LookAtHeadingMaxAngle");
const BSFixedString strEnglish("en");
const BSFixedString strLeftSpellRelease("MLh_SpellFire_Event");
const BSFixedString strRightSpellRelease("MRh_SpellFire_Event");
const BSFixedString strVoiceRelease("Voice_SpellFire_Event");
const BSFixedString strArrowRelease("arrowRelease");
const BSFixedString strEndAnim("EndAnim");
const BSFixedString strStopEffect("StopEffect");
const BSFixedString strTweenPosition("TweenPosition");
const BSFixedString strTweenRotation("TweenRotation");
const BSFixedString strWardStrengthC("fCastStrength");
const BSFixedString strMovementDirection("MovementDirection");
const BSFixedString strStaggerMagnitude("staggerMagnitude");
const BSFixedString strStaggerDirection("staggerDirection");
const BSFixedString strImod("Imod");
const BSFixedString strRimod("Rimod");
const BSFixedString strPreHitFrame("preHitFrame");
const BSFixedString strWeaponSwing("weaponSwing");
const BSFixedString strWeaponLeftSwing("weaponLeftSwing");
const BSFixedString strAttackWinStart("AttackWinStart");
const BSFixedString strAttackWinEnd("AttackWinEnd");
const BSFixedString strVelocityZ("VelocityZ");
const BSFixedString strSpeed("Speed");
const BSFixedString strTurnDelta("TurnDelta");
const BSFixedString strTurnDeltaSmoothed("TurnDeltaSmoothed");
const BSFixedString strLookAtOnGain("LookAtOnGain");
const BSFixedString strLookAtOnLeadIn("LookAtOnLeadIn");
const BSFixedString strDirection("Direction");
const BSFixedString strSpeedSampled("SpeedSampled");
const BSFixedString strSpeedSmoothed("SpeedSmoothed");
const BSFixedString strHorseSpeedSampled("HorseSpeedSampled");
const BSFixedString strLookAtOutOfRange("LookAtOutOfRange");
const BSFixedString strSyncForwardState("iSyncForwardState");
const BSFixedString strSyncSightedState("iSyncSightedState");
const BSFixedString strSyncStrafeState("iSyncStrafeState");
const BSFixedString strAnimationDriven("bAnimationDriven");
const BSFixedString strAllowRotation("bAllowRotation");
const BSFixedString strGetUpType("iGetUpType");
const BSFixedString strObjectActivated("ObjectActivated");
const BSFixedString strFlameProjectileLength("fFlameProjectileLength");
const BSFixedString strPairedKillTarget("PairedKillTarget");
const BSFixedString strIsAimActive("bAimActive");
const BSFixedString strAimHeadingMaxLeft("AimHeadingMaxCCW");
const BSFixedString strAimHeadingMaxRight("AimHeadingMaxCW");
const BSFixedString strAimLookingMaxUp("AimPitchMaxUp");
const BSFixedString strAimLookingMaxDown("AimPitchMaxDown");
const BSFixedString strAimHeadingCurrent("AimHeadingCurrent");
const BSFixedString strAimLookingCurrent("AimPitchCurrent");
const BSFixedString strHavokDynamicEvent("TurnDynamic");
const BSFixedString strConstraintOffset("ConstraintOffset");
const BSFixedString strLeft("Left");
const BSFixedString strPickup("PickUp");
const BSFixedString strTweenStartEvent("PathTweenerStart");
const BSFixedString strTweenEndEvent("PathTweenerEnd");
const BSFixedString strTweenRotateStartEvent("PathTweenerRotateStart");
const BSFixedString strTweenRotateEndEvent("PathTweenerRotateEnd");
const BSFixedString strHitReactionXChainTwist("XTwist");
const BSFixedString strHitReactionYChainTwist("YTwist");
const BSFixedString strHitReactionZChainTwist("ZTwist");
const BSFixedString strInitialStumbleDirection("fStumbleDir");
const BSFixedString strHitReactionBodyPart("cHitReactionBodyPart");
const BSFixedString strHitReactionDir("cHitReactionDir");
const BSFixedString strSyncFootLeftEvent("SyncLeft");
const BSFixedString strSyncFootRightEvent("SyncRight");
const BSFixedString strSecondSyncFootLeftEvent("SyncLeft2");
const BSFixedString strSecondSyncFootRightEvent("SyncRight2");
const BSFixedString strIdleStopEvent("IdleStop");
const BSFixedString strWeaponCharge("iWeaponCharge");
const BSFixedString strWeaponPower("fWeaponPower");
const BSFixedString strAimWobble("AimWobble");
const BSFixedString strAimWobbleSpeedMult("AimWobbleSpeedMult");
const BSFixedString strAimCrippleWobble("fCrippledWobbleWeight");
const BSFixedString ActorMobilityNotFullyCrippled("bActorMobilityNotFullyCrippled");
const BSFixedString strAttackStopEvent("attackStop");
const BSFixedString strDirectionDegrees("DirectionDegrees");
const BSFixedString strPartialCover("bPartialCover");
const BSFixedString strArmorModBodyPartPropName("ebBodyPart");
const BSFixedString strWeaponDrawnSyncState("iSyncWeaponDrawState");
const BSFixedString strReloadSpeedMult("ReloadSpeedMult");
const BSFixedString strIsGraphDriven("bGraphDriven");
const BSFixedString strStumpGeomName("Stump");
const BSFixedString strDismemberedLimbName("DismemberedLimb");
const BSFixedString strWeaponFire("WeaponFire");
const BSFixedString strSyncGunDown("iSyncGunDown");
const BSFixedString strTunneling("bTunneling");
const BSFixedString strReloadEnd("ReloadEnd");
const BSFixedString strReloadComplete("ReloadComplete");
const BSFixedString strCullBoneEvent("CullBone");
const BSFixedString strIsInSneak("iIsInSneak");
const BSFixedString strIsInMT("bIsInMT");
const BSFixedString strLookAtNode("LookAtNode");
const BSFixedString strDialogueCameraMidLookAtNode("DialogueCameraMidLookAtNode");
const BSFixedString strDialogueCameraMidGroundNode("DialogueCameraMidGroundNode");
const BSFixedString strDialogueCameraEventRefNode("DialogueCameraEventRefNode");
const BSFixedString strSightedSpeedMult("SightedSpeedMult");
const BSFixedString strIdleStopTime("fIdleStopTime");
const BSFixedString strAnimObjLoad("AnimObjLoad");
const BSFixedString strAnimObjDraw("AnimObjDraw");
const BSFixedString strSyncJumpState("iSyncJumpState");
const BSFixedString strSyncSwimState("iSyncSwimState");
const BSFixedString strPowered("Powered");
const BSFixedString strUnpowered("Unpowered");
const BSFixedString strOriginPointString("P-WS-Origin");
const BSFixedString strRotationPointString("P-WS-Rotation");
const BSFixedString strSinkMaxPointString("P-WS-SinkMax");
const BSFixedString strForwardCastPointString("P-WS-AutoPlace");
const BSFixedString strWorkshopSnapPointString("P-WS-Snap");
const BSFixedString strWorkshopPowerInputString("P-WS-Input");
const BSFixedString strWorkshopPowerOutputString("P-WS-Output");
const BSFixedString strMantleHeight("fVaultHeight");
const BSFixedString strMantleDistance("fVaultDistance");
const BSFixedString strSnapToDirectAtTarget("SnapToDirectAtTarget");
const BSFixedString strDogNose("Dogmeat_Nose");

}  // namespace FixedStrings
