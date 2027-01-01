#include <float.h>
#include <intrin.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsanimation/animationstancedata.h"
#include "bsanimation/bsanimationgraphvariablecache.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bscore/bsttuple.h"
#include "bscore/memorymanager.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhkragdollpenetrationutil.h"
#include "bshavok/bsclothextradata.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsutilities.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aiprocess_middlehigh.local.h"
#include "game/ai/aiprocesspriv.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/aimmodel.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/combat/muzzleflash.h"
#include "game/ai/combat/vats.h"
#include "game/ai/playercharacter.h"
#include "game/gameenums.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/misc/calendar.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/ai/package.h"
#include "shared/animation/animationsystemfileloadutils.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/formcomponents/bgspreloadable.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bsclonepool.h"
#include "shared/misc/enums.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsautoweaponsounddef.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fAIRangeStartIdlingCooldown;
extern SettingT<INISettingCollection> fMovementBlockedTimer;
namespace TESAudio { bool GetReverbDescriptor(const BGSSoundKeywordMapping &arMapping, const BGSSoundDescriptorForm *&arpDescriptor, bool &arSoundIsTail); }
extern BSTimer appTimer;
extern SettingT<INISettingCollection> fBetaDeferredKillTimer;
extern SettingT<GameSettingCollection> fKillMoveMaxDuration;
extern SettingT<GameSettingCollection> fStaggerMaxDuration;
extern SettingT<INISettingCollection> fMountDismountTimeoutG;
namespace MiddleHighUtil { void ClearPerks(MiddleHighProcessData &); }
namespace MiddleHighUtil { void AddActorWeaponsToTargetKeywords(const Actor &, BSScrapArray<const IKeywordFormBase *> &); }
namespace { bool SetWeaponBonesCulledHelper(const Actor &, bool); }
extern int WeaponCullBooleanNumBits;
extern int WeaponCullCounterNumBits;

SettingT<INISettingCollection> fAimUpDegrees("fAimUpDegrees:Combat", 90.0f);
SettingT<INISettingCollection> fAimDownDegrees("fAimDownDegrees:Combat", 90.0f);
SettingT<INISettingCollection> fAimChaseLookingMult("fAimChaseLookingMult:Combat", 3.0f);
SettingT<INISettingCollection> fMovementBlockedTimer("fMovementBlockedTimer:Pathfinding", 0.02f);
SettingT<INISettingCollection> fMountDismountTimeoutG("fMountDismountTimeout:Animation", 8.0f);

SettingT<INISettingCollection> fFurnitureWalkingEntryMinAcceptableDistance("fFurnitureWalkingEntryMinAcceptableDistanceSq:Animation",
    60.0f);

SettingT<INISettingCollection> fApproximateDistanceToWalkSpeedFromStanding("fApproximateDistanceToWalkSpeedFromStanding:Animation", 25.0f);
SettingT<INISettingCollection> fFurnitureAnimationStartTimeout("fFurnitureAnimationStartTimeout:Animation", 10.0f);
SettingT<INISettingCollection> fFurnitureAnimationTimeout("fFurnitureAnimationTimeout:Animation", 24.0f);
SettingT<INIPrefSettingCollection> bAllowShadowcasterNPCLights("bAllowShadowcasterNPCLights:Display", false);
int WeaponCullBooleanNumBits = 8 - WeaponCullCounterNumBits;
int WeaponCullBooleanMask = (1 << WeaponCullBooleanNumBits) - 1;

namespace {

BSSpinLock CommandedActorDataSpinLock;

}  // namespace

CommandedActorData::CommandedActorData(const CommandedActorData &arCopy) {
    hCommandedActor = 0;
    hCommandedActor = arCopy.hCommandedActor;
    pActiveEffect = arCopy.pActiveEffect;
}

bool CommandedActorData::operator==(const CommandedActorData &arCompare) const {
    return hCommandedActor == arCompare.hCommandedActor;
}

namespace {

SearchCommandedActorsFunctor::SearchCommandedActorsFunctor(CommandedActorData *apCommandedActorData) {
    pNewCommandedActorData = apCommandedActorData;
    pOldest = 0;
    bExists = false;
}

void SearchCommandedActorsFunctor::Reset() {
    pOldest = 0;
    bExists = false;
}

bool SearchCommandedActorsFunctor::QExists() const {
    return bExists;
}

CommandedActorData *SearchCommandedActorsFunctor::QOldest() const {
    return pOldest;
}

}  // namespace

namespace MiddleHighUtil {

void ClearDeferredHideLimbs(MiddleHighProcessData &arData) {
    DeferredHideLimb *pcurr = arData.pHeadDeferredHideLimb;
    if (pcurr) {
        do {
            void *cur = pcurr;
            pcurr = static_cast<DeferredHideLimb *>(cur)->pNext;
            if (static_cast<DeferredHideLimb *>(cur)->spReplacementLimb) {
                NiNode *ptr = static_cast<DeferredHideLimb *>(cur)->spReplacementLimb;
                ptr->DecRefCount();
            }
            if (static_cast<DeferredHideLimb *>(cur)->spDismemberedLimbRoot) {
                NiNode *pNode = static_cast<DeferredHideLimb *>(cur)->spDismemberedLimbRoot;
                pNode->DecRefCount();
            }
            delete cur;
        } while (pcurr);
        arData.pHeadDeferredHideLimb = pcurr;
        return;
    }
    arData.pHeadDeferredHideLimb = 0;
}

unsigned int SaveQueuedItems(QueuedItem *apHead, BGSSaveFormBuffer *apSaveGameBuffer) {
    unsigned int uicount = 0;
    if (apHead) {
        do {
            apSaveGameBuffer->SaveFormID(apHead->pObject, 0);
            apSaveGameBuffer->SaveData(&apHead->EquipParams.uiStackID, 4, 0);
            apSaveGameBuffer->SaveData(&apHead->bEquip, 1, 0);
            apHead->EquipParams.SaveGame(apSaveGameBuffer);
            apHead = apHead->pNext;
            ++uicount;
        } while (apHead);
    }
    return uicount;
}

}  // namespace MiddleHighUtil

QueuedItem::QueuedItem() : pNext(nullptr), pObject(nullptr), EquipParams(UINT_MAX, 1, nullptr, false, false, true, false, false), bEquip(false) {}

void QueuedItem::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveFormID(pObject, 0);
    apSaveGameBuffer->SaveData(&EquipParams.uiStackID, sizeof(EquipParams.uiStackID), 0);
    apSaveGameBuffer->SaveData(&bEquip, sizeof(bEquip), 0);
    EquipParams.SaveGame(apSaveGameBuffer);
}

void QueuedItem::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(pObject);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&EquipParams), 4);
    apLoadGameBuffer->LoadData(&bEquip, 1);
    EquipParams.LoadGame(apLoadGameBuffer);
}

void QueuedItem::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    QueueFiles(apLoadGameBuffer->GetActor());
}

EquippedWeaponData::EquippedWeaponData() : pAmmo(0), uiAmmoCount(0), pAimModel(0), pMuzzleFlash(0), pFireNode(0),
    eAttackState(ATTACK_STATE_NONE), pAttackSoundData(0), bReverbSoundIsTail(false) {
}

NiAVObject *EquippedWeaponData::GetFireSoundNode(const Actor &arFiringActor) {
    return pFireNode && !arFiringActor.QIsPlayer() ? pFireNode : arFiringActor.Get3D();
}

void EquippedWeaponData::RefreshAttackHandle(const BGSSoundDescriptorForm &arDesc, float afDist, NiAVObject *apSoundNode,
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) {
    BGSAutoWeaponSoundDef::GetAutoWeaponSoundHandle(hAttackSound, arDesc, afDist, 16, arWeapon);
    hAttackSound.SetAssumeSuccess(true);
    hAttackSound.SetObjectToFollow(apSoundNode);
}

void EquippedWeaponData::RefreshReverbHandle(float afDist, NiAVObject *apSoundNode, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) {
    bReverbSoundIsTail = false;
    const BGSSoundDescriptorForm *pdesiredReverbSD = 0;
    if (pAttackSoundData && TESAudio::GetReverbDescriptor(*pAttackSoundData, pdesiredReverbSD, bReverbSoundIsTail)) {
        BGSAutoWeaponSoundDef::GetAutoWeaponSoundHandle(hReverbSound, *pdesiredReverbSD, afDist, 16, arWeapon);
        hReverbSound.SetAssumeSuccess(true);
        hReverbSound.SetObjectToFollow(apSoundNode);
    }
}

void EquippedWeaponData::ReleaseSounds(bool abImmediate) {
    if (hIdleSound != BSSoundHandle::NullHandle) {
        if (hIdleSound.IsPlaying() && !abImmediate) {
            hIdleSound.FadeOutAndRelease(500);
            return;
        }
        hIdleSound.Release(true);
    }
}

void EquippedWeaponData::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer, const EquippedItem &) const {
    apSaveGameBuffer->SaveFormID(pAmmo, 0);
    apSaveGameBuffer->SaveData(&uiAmmoCount, 4, 0);
    apSaveGameBuffer->SaveData(reinterpret_cast<const hkVector4f *>(&eAttackState), 4, 0);
}

MagicItem *AIProcess::GetCurrentPackageSpell() {
    return pMiddleHigh ? pMiddleHigh->pCurrentPackageSpell : 0;
}

void AIProcess::SetCurrentPackageSpell(MagicItem *apSpell) {
    if (pMiddleHigh)
        pMiddleHigh->pCurrentPackageSpell = apSpell;
}

void AIProcess::ClearFaceAnimationData() {
    MiddleHighProcessData *rax_val = pMiddleHigh;
    if (rax_val) {
        MiddleHighProcessData *target = rax_val;
        target->pFaceAnimationData = 0;
    }
}

bool AIProcess::GetIdleDoneOnce() const {
    return pMiddleHigh ? pMiddleHigh->bDoneOnce : false;
}

void AIProcess::SetIdleDoneOnce(bool abflag) {
    if (pMiddleHigh)
        pMiddleHigh->bDoneOnce = abflag;
}

bool AIProcess::GetPickpocketed() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values && values->bPickPocketed)
        return true;
    return false;
}

void AIProcess::SetPickpocketed(bool abPick) {
    MiddleHighProcessData *target = pMiddleHigh;
    if (target)
        target->bPickPocketed = abPick;
}

void AIProcess::OpenEyes(Actor &arActor) {
    BSFaceGenAnimationData *panimData = GetFaceAnimationData(arActor);
    if (panimData) {
        if (panimData->GetDead())
            panimData->SetDead(false, false);
    }
}

void AIProcess::CloseEyes(Actor &arActor) {
    BSFaceGenAnimationData *panimData = GetFaceAnimationData(arActor);
    if (panimData) {
        if (!panimData->GetDead())
            panimData->SetDead(true, false);
    }
}

bool AIProcess::TransitionToExpression(Actor &arActor, const BSFixedString &arExpression) {
    BSFaceGenAnimationData *panimData = GetFaceAnimationData(arActor);
    if (panimData)
        return panimData->TransitionToExpression(arExpression);
    return true;
}

const BSFixedString &AIProcess::GetCurrentEmotionalExpression(Actor &arActor) {
    BSFaceGenAnimationData *panimData = GetFaceAnimationData(arActor);
    if (panimData)
        return panimData->GetEmotionalExpression();
    return BSFixedString::QEmptyString();
}

void AIProcess::ResetFaceData(Actor &arActor, float afOverTime) {
    BSFaceGenAnimationData *panimData = GetFaceAnimationData(arActor);
    if (panimData)
        panimData->ResetCurrentMorphs(afOverTime);
}

bool AIProcess::DidFaceChangeLastUpdate(Actor &arActor) {
    BSFaceGenAnimationData *panimData = GetFaceAnimationData(arActor);
    if (panimData)
        return panimData->GetChangedLastUpdate();
    return false;
}

SetAmmoItemInfoFunctor::SetAmmoItemInfoFunctor(TESBoundObject *apAmmoObj) : pAmmoObj(apAmmoObj) {}

void AIProcess::QueueBodyPartData(const Actor &arActor, IO_TASK_PRIORITY aePriority) {
    if (pMiddleHigh) {
        BGSBodyPartData *pbdata = arActor.GetBodyPartData();
        if (pbdata) {
            pMiddleHigh->spBodyPartPreload = new QueuedFile(aePriority, 0, true);
            BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> autoq(aePriority,
                pMiddleHigh->spBodyPartPreload);
            pbdata->QueueModels(autoq, aePriority, pMiddleHigh->spBodyPartPreload, 0);
            if (arActor.GetRace())
                arActor.GetRace()->QueueModels(autoq, aePriority, pMiddleHigh->spBodyPartPreload, 0);
        }
    } else {
        arActor.GetEditorDead();
    }
}

void AIProcess::ResolveEquipmentQueue(Actor *apActor) {
    if (!pMiddleHigh || !pMiddleHigh->pListItemstoEquipUnequip)
        return;
    QueuedItem **ppnext = &pMiddleHigh->pListItemstoEquipUnequip;
    for (QueuedItem *pitem = *ppnext; pitem; pitem = *ppnext) {
        if (pitem->spQueuedFiles && !pitem->spQueuedFiles->GetAllChildrenFinished()) {
            ppnext = &pitem->pNext;
            continue;
        }
        *ppnext = pitem->pNext;
        if (pitem->bEquip) {
            BGSObjectInstance instance(pitem->pObject, 0);
            ActorEquipManager::QInstance().EquipObject(apActor, instance, pitem->EquipParams.uiStackID, pitem->EquipParams.uiNumber,
                pitem->EquipParams.pEquipSlot, false, pitem->EquipParams.bForceEquip, pitem->EquipParams.bPlayEquipSounds,
                pitem->EquipParams.bApplyNow, pitem->EquipParams.bLocked);
        } else {
            BGSObjectInstance kObjectInstance(pitem->pObject, 0);
            ActorEquipManager::QInstance().UnequipObject(apActor, kObjectInstance, pitem->EquipParams.uiNumber,
                pitem->EquipParams.pEquipSlot, 0xFFFFFFFF, false, pitem->EquipParams.bForceEquip, pitem->EquipParams.bPlayEquipSounds,
                pitem->EquipParams.bApplyNow, pitem->EquipParams.pSlotBeingReplaced);
        }
        delete pitem;
    }
}

bool AIProcess::IsItemQueued() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values && values->pListItemstoEquipUnequip)
        return true;
    return false;
}

namespace {

NiNode *GetBoneUtil(MiddleHighProcessData *apMiddleHigh, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBiped,
                    const BSFixedString &arName) {
    if (apMiddleHigh && aspBiped)
        return static_cast<NiNode *>(BSUtilities::GetObjectByName(aspBiped->GetRoot(), arName, true, true));
    return 0;
}

}  // namespace

NiNode *AIProcess::GetTorchBone(const BSTSmartPointer<BipedAnim> &aspBiped) {
    if (pMiddleHigh && aspBiped.GetPtr())
        return static_cast<NiNode *>(BSUtilities::GetObjectByName(aspBiped->GetRoot(), FixedStrings::strShieldBone));
    return 0;
}

NiNode *AIProcess::GetShieldBone(const BSTSmartPointer<BipedAnim> &aspBiped) {
    if (pMiddleHigh && aspBiped.GetPtr())
        return static_cast<NiNode *>(BSUtilities::GetObjectByName(aspBiped->GetRoot(), FixedStrings::strShieldBone));
    return 0;
}

NiNode *AIProcess::GetQuiverBone(const BSTSmartPointer<BipedAnim> &aspBiped) {
    if (pMiddleHigh && aspBiped.GetPtr())
        return static_cast<NiNode *>(BSUtilities::GetObjectByName(aspBiped->GetRoot(), FixedStrings::strQuiverBone));
    return 0;
}

BSAnimationGraphVariableCache *AIProcess::GetVariableCache() const {
    return pMiddleHigh ? pMiddleHigh->pAnimationVariableCache : 0;
}

namespace {

bool CompareSubGraphIdleRootDataByID(const SubGraphIdleRootData &arRootData, const SubgraphIdentifier &arSubGraphID) {
    return arRootData.SubGraphID == arSubGraphID;
}

}  // namespace

bool AIProcess::GetStanceData(BSTSmartPointer<IAnimationStanceData> &arspStanceData) const {
    arspStanceData = pMiddleHigh ? pMiddleHigh->spStanceData : BSTSmartPointer<IAnimationStanceData>();
    return arspStanceData.GetPtr() != 0;
}

const BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >> *AIProcess::GetNodeLocationDataArray() const {
    return pMiddleHigh ? &pMiddleHigh->NodeLocationArray : 0;
}

float AIProcess::GetHeadHeightOffset() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values)
        return values->fHeadHeightOffset;
    return 0.0f;
}

bool AIProcess::GetQueuedModifyInitialAnimationPose() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values && values->bQueuedModifyInitialAnimationPose)
        return true;
    return false;
}

void AIProcess::ClearQueuedModifyInitialAnimationPose() const {
    if (pMiddleHigh)
        pMiddleHigh->bQueuedModifyInitialAnimationPose = false;
}

bool AIProcess::GetAvoidPlayer() const {
    MiddleHighProcessData *data = pMiddleHigh;
    if (data) {
        if (!data->bAvoidPlayer)
            return false;
    }
    return true;
}

void AIProcess::SetAvoidPlayer(bool abValue) const {
    if (pMiddleHigh)
        pMiddleHigh->bAvoidPlayer = abValue;
}

const TESPackage *AIProcess::GetRunOncePackage() const {
    MiddleHighProcessData *data_ptr = pMiddleHigh;
    if (data_ptr) {
        MiddleHighProcessData *data = data_ptr;
        return data->RunOncePackage.GetTESPackage();
    }
    return 0;
}

TESPackage *AIProcess::GetRunOncePackage() {
    MiddleHighProcessData *data_ptr = pMiddleHigh;
    if (data_ptr) {
        MiddleHighProcessData *data = data_ptr;
        return data->RunOncePackage.GetTESPackage();
    }
    return 0;
}

void AIProcess::ClearRunOncePackage(Actor &arActor) {
    MiddleHighProcessData *entry = pMiddleHigh;
    if (entry) {
        __int64 iValue = reinterpret_cast<__int64>(entry->RunOncePackage.GetTESPackage());
        entry->RunOncePackage.Clear(arActor);
        SetEvalTimer(0.0f);
        SetProcedureEvalTimer(0.0f);
        if (iValue)
            SetupNewPackage();
    }
}

void AIProcess::SetRunOnceProcedureIndex(int aiNewIndex) {
    if (pMiddleHigh)
        pMiddleHigh->RunOncePackage.SetCurrentProcedureIndex(aiNewIndex);
}

int AIProcess::GetRunOnceProcedureIndex() const {
    return pMiddleHigh ? pMiddleHigh->RunOncePackage.GetCurrentProcedureIndex() : 0;
}

void AIProcess::AddToRunOnceProcedureIndex(int aiOffset) {
    if (pMiddleHigh)
        pMiddleHigh->RunOncePackage.AddToCurrentProcedureIndex(aiOffset);
}

ActorPackageData *AIProcess::GetRunOncePackageInstanceData() {
    return pMiddleHigh ? pMiddleHigh->RunOncePackage.GetInstanceData() : 0;
}

ActorPackage *AIProcess::GetActorPackageThatIsRunning() {
    MiddleHighProcessData *ptr = pMiddleHigh;
    if (ptr) {
        MiddleHighProcessData *sub = ptr;
        if (sub->RunOncePackage.GetTESPackage())
            return &ptr->RunOncePackage;
    }
    return &CurrentPackage;
}

bool AIProcess::GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil> &arRagdollPen) const {
    BSTSmartPointer<bhkRagdollPenetrationUtil> spempty;
    arRagdollPen = *(pMiddleHigh ? &pMiddleHigh->spPenetrationDetectUtil : &spempty);
    return arRagdollPen.GetPtr() ? true : false;
}

void AIProcess::ProcessGetUpOneHour(Actor *apActor) {
    if (pMiddleHigh) {
        bool all = true;
        apActor->StopInteractingQuick(all, all, all);
    }
}

void AIProcess::AlignToFurnitureAndAddPostAnimSitSleep(Actor &arActor) {
    if (!pPlayer->IsSleepingorResting()) {
        MiddleHighProcessData *pMiddleHighProcessData = pMiddleHigh;
        if (pMiddleHighProcessData) {
            if (pMiddleHighProcessData->iCurrentFurnitureMarkerId == -1) {
                arActor.StopInteractingQuick(true, true, true);
                return;
            }
            if (!SitOrSleep(arActor)) {
                MiddleHighProcessData *pOtherMiddleHighProcessData = pMiddleHigh;
                if (pOtherMiddleHighProcessData)
                    pOtherMiddleHighProcessData->iAnimActionSuccess = 0;
            }
        }
    }
}

void AIProcess::SetAnimActionSuccess(short aivalue) {
    if (pMiddleHigh)
        pMiddleHigh->iAnimActionSuccess = aivalue;
}

bool AIProcess::ShouldDisableCharController(const TESObjectREFR *apFurnitureRef, unsigned int aiFurnitureNum) const {
    if (!pMiddleHigh || !apFurnitureRef)
        return false;
    bool bisPerch = const_cast<TESObjectREFR *>(apFurnitureRef)->IsPerch();
    TESBoundObject *rcx;
    if (const_cast<TESObjectREFR *>(apFurnitureRef)->IsFurniture())
        rcx = apFurnitureRef->GetObjectReference();
    else
        rcx = 0;
    if (!bisPerch) {
        if (!rcx)
            return false;
        if (!static_cast<TESFurniture *>(rcx)->GetMarker(aiFurnitureNum))
            return false;
    }
    return true;
}

void AIProcess::ResetPackageIdleTimer() {
    if (pMiddleHigh)
        pMiddleHigh->fPackageIdleTimer = 0.0f;
}

bool AIProcess::IsRunningRunOnce() const {
    return (pMiddleHigh ? pMiddleHigh->RunOncePackage.GetTESPackage() : 0) != 0;
}

TESIdleForm *AIProcess::GetLastIdlePlayed() {
    return pMiddleHigh ? pMiddleHigh->pLastIdlePlayed : 0;
}

void AIProcess::SetLastIdlePlayed(TESIdleForm *apIdle) {
    if (pMiddleHigh)
        pMiddleHigh->pLastIdlePlayed = apIdle;
}

void AIProcess::SetArchetypeChangeType(const ArchetypePendingChangeType &aeAnimArchetypeChangeTypeC) {
    MiddleHighProcessData *r8_val = pMiddleHigh;
    if (r8_val) {
        MiddleHighProcessData *target = r8_val;
        target->eArchetypeChangeType = aeAnimArchetypeChangeTypeC;
    }
}

ActiveEffectList *AIProcess::GetActiveEffectList() {
    return pMiddleHigh ? &pMiddleHigh->ActiveEffects : 0;
}

float AIProcess::GetDesiredSpeed() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values)
        return values->fDesiredSpeed;
    return 0.0f;
}

void AIProcess::SetDesiredSpeed(float afSpeedC) {
    if (pMiddleHigh)
        pMiddleHigh->fDesiredSpeed = afSpeedC;
}

float AIProcess::GetAnimationSpeed() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values)
        return values->fAnimationSpeed;
    return 0.0f;
}

void AIProcess::SetAnimationSpeed(float afSpeedC) {
    if (pMiddleHigh)
        pMiddleHigh->fAnimationSpeed = afSpeedC;
}

const NiPoint3 &AIProcess::GetMovementRotation() const {
    return *(pMiddleHigh ? &pMiddleHigh->Rotation : &NiPoint3::ZERO);
}

float AIProcess::GetDirection() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values)
        return values->Rotation.z;
    return 0.0f;
}

void AIProcess::SetDirection(float afDirectionC) {
    if (pMiddleHigh)
        pMiddleHigh->Rotation.z = afDirectionC;
}

float AIProcess::GetPitch() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values)
        return values->Rotation.x;
    return 0.0f;
}

void AIProcess::SetPitch(float afPitchC) {
    if (pMiddleHigh)
        pMiddleHigh->Rotation.x = afPitchC;
}

float AIProcess::GetRoll() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values)
        return values->Rotation.y;
    return 0.0f;
}

void AIProcess::SetRoll(float afRollC) {
    MiddleHighProcessData *nested = pMiddleHigh;
    if (nested)
        nested->Rotation.y = afRollC;
}

float AIProcess::GetHeadingRotationSpeed() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values)
        return values->RotationSpeed.z;
    return 0.0f;
}

void AIProcess::SetHeadingRotationSpeed(float afRotationSpeedC) {
    if (pMiddleHigh)
        pMiddleHigh->RotationSpeed.z = afRotationSpeedC;
}

float AIProcess::GetPitchRotationSpeed() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values)
        return values->RotationSpeed.x;
    return 0.0f;
}

void AIProcess::SetPitchRotationSpeed(float afRotationSpeedC) {
    if (pMiddleHigh)
        pMiddleHigh->RotationSpeed.x = afRotationSpeedC;
}

float AIProcess::GetRollRotationSpeed() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values)
        return values->RotationSpeed.y;
    return 0.0f;
}

void AIProcess::SetRollRotationSpeed(float afRotationSpeedC) {
    if (pMiddleHigh)
        pMiddleHigh->RotationSpeed.y = afRotationSpeedC;
}

bool AIProcess::GetEating() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values && values->bEating)
        return true;
    return false;
}

void AIProcess::SetEating(bool abEating) {
    if (pMiddleHigh)
        pMiddleHigh->bEating = abEating;
}

bool AIProcess::GetFleeing() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values && values->bFleeing)
        return true;
    return false;
}

void AIProcess::SetFleeing(bool abFleeing) {
    if (pMiddleHigh)
        pMiddleHigh->bFleeing = abFleeing;
}

void AIProcess::Set3DUpdateFlag(RESET_3D_FLAGS aeFlag) {
    if (pMiddleHigh)
        pMiddleHigh->usUpdate3DModel |= aeFlag;
}

void AIProcess::Clear3DUpdateFlag(RESET_3D_FLAGS aeFlag) {
    MiddleHighProcessData *pMiddleHighProcessData = pMiddleHigh;
    if (pMiddleHighProcessData)
        pMiddleHighProcessData->usUpdate3DModel &= ~static_cast<int>(static_cast<unsigned short>(aeFlag));
}

void AIProcess::ClearAll3DUpdateFlags() {
    if (pMiddleHigh)
        pMiddleHigh->usUpdate3DModel = 0;
}

bool AIProcess::Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const {
    if (pMiddleHigh && aeFlag & pMiddleHigh->usUpdate3DModel)
        return true;
    return false;
}

unsigned short AIProcess::GetAll3DUpdateFlags() const {
    MiddleHighProcessData *data_ptr = pMiddleHigh;
    if (data_ptr) {
        MiddleHighProcessData *data = data_ptr;
        return data->usUpdate3DModel;
    }
    return 0;
}

unsigned int AIProcess::GetFurnitureMarkerID() const {
    return pMiddleHigh ? pMiddleHigh->iCurrentFurnitureMarkerId : -1;
}

unsigned int AIProcess::GetOccupiedFurnitureMarkerID() const {
    return pMiddleHigh ? pMiddleHigh->iOccupiedFurnitureMarkerId : -1;
}

void AIProcess::SetFurnitureMarkerID(unsigned int aiId) {
    MiddleHighProcessData *target = pMiddleHigh;
    if (target)
        target->iCurrentFurnitureMarkerId = aiId;
}

BSPointerHandle<TESObjectREFR> AIProcess::GetCurrentFurniture() const {
    MiddleHighProcessData *obj = pMiddleHigh;
    return BSPointerHandle<TESObjectREFR>(obj ? obj->hCurrentFurniture : BSUntypedPointerHandle<21, 5>::hNull);
}

void AIProcess::SetStartedFurnitureAnimation() const {
    if (pMiddleHigh)
        pMiddleHigh->bFurnitureAnimationPlayed = true;
}

bool AIProcess::HasStartedFurnitureAnimation() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values && values->bFurnitureAnimationPlayed)
        return true;
    return false;
}

const NiPoint3 &AIProcess::GetFurnitureEntryPosition() const {
    return *(pMiddleHigh ? &pMiddleHigh->FurniturePathPoint : &NiPoint3::ZERO);
}

void AIProcess::SetFurnitureEntryPosition(const NiPoint3 &arPoint) {
    MiddleHighProcessData *pMiddleHighProcessData = pMiddleHigh;
    if (pMiddleHighProcessData)
        pMiddleHighProcessData->FurniturePathPoint = arPoint;
}

void AIProcess::SetFurnitureEntryAngle(float afAngle) {
    if (pMiddleHigh)
        pMiddleHigh->fFurnitureAngle = afAngle;
}

float AIProcess::GetFurnitureEntryAngle() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values)
        return values->fFurnitureAngle;
    return 0.0f;
}

void AIProcess::SetFurnitureEntryFootstepDeltaTarget(float afNewTimeTargetC) {
    if (pMiddleHigh)
        pMiddleHigh->fFurnitureEntryFootstepDeltaTarget = afNewTimeTargetC;
}

float AIProcess::GetFurnitureEntryFootstepDeltaTarget() const {
    MiddleHighProcessData *owner = pMiddleHigh;
    if (owner)
        return owner->fFurnitureEntryFootstepDeltaTarget;
    return -1.0f;
}

bool AIProcess::GetFurnitureSubgraphID(SubgraphIdentifier &arFurnitureSubgraphID) const {
    if (pMiddleHigh)
        arFurnitureSubgraphID = pMiddleHigh->CurrentFurnitureSubgraphID;
    return pMiddleHigh && arFurnitureSubgraphID != 0;
}

void AIProcess::SetFurnitureSubgraphID(const SubgraphIdentifier &arNewSubgraphID) {
    if (pMiddleHigh)
        pMiddleHigh->CurrentFurnitureSubgraphID = arNewSubgraphID;
}

unsigned int AIProcess::GetFurnitureIndex() const {
    if (pMiddleHigh)
        return pMiddleHigh->iCurrentFurnitureMarkerId;
    return 0;
}

void AIProcess::SetFurnitureIndex(unsigned int aiIndex) {
    if (pMiddleHigh)
        pMiddleHigh->iCurrentFurnitureMarkerId = aiIndex;
}

bool AIProcess::GetFurnitureEntryLeftFootFirst() const {
    return pMiddleHigh ? pMiddleHigh->bFurnitureEntryLeftFootFirst : false;
}

void AIProcess::SetFurnitureEntryLeftFootFirst(bool bLeftFootFirst) {
    if (pMiddleHigh)
        pMiddleHigh->bFurnitureEntryLeftFootFirst = bLeftFootFirst;
}

void AIProcess::SetCurrentFurnitureToOccupied() {
    if (pMiddleHigh) {
        pMiddleHigh->hOccupiedFurniture = pMiddleHigh->hCurrentFurniture;
        pMiddleHigh->iOccupiedFurnitureMarkerId = pMiddleHigh->iCurrentFurnitureMarkerId;
    }
}

void AIProcess::SetPlayerBed(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahBed) {
    if (pMiddleHigh)
        pMiddleHigh->hCurrentFurniture = ahBed;
}

void AIProcess::CalculateAndStoreWalkingFurnitureEntryInfo(float afLeftFootAnimTime, float afRightFootTime) {
    if (afRightFootTime < afLeftFootAnimTime) {
        pMiddleHigh->bFurnitureEntryLeftFootFirst = false;
        pMiddleHigh->fFurnitureEntryFootstepDeltaTarget = afRightFootTime;
    } else {
        pMiddleHigh->bFurnitureEntryLeftFootFirst = true;
        pMiddleHigh->fFurnitureEntryFootstepDeltaTarget = afLeftFootAnimTime;
    }
}

bool AIProcess::GetHostileGuard() const {
    return pMiddleHigh && pMiddleHigh->bHostileGuard;
}

void AIProcess::SetHostileGuard(bool abHostileGuard) {
    if (pMiddleHigh)
        pMiddleHigh->bHostileGuard = abHostileGuard;
}

bool AIProcess::GetKillQueued() const {
    return pMiddleHigh && pMiddleHigh->bKillQueued;
}

void AIProcess::SetKillQueued(bool abValue) {
    if (pMiddleHigh)
        pMiddleHigh->bKillQueued = abValue;
}

bool AIProcess::GetRagdollInstant() const {
    return pMiddleHigh && pMiddleHigh->bRagdollInstant;
}

void AIProcess::SetRagdollInstant(bool abValue) {
    if (pMiddleHigh)
        pMiddleHigh->bRagdollInstant = abValue;
}

const NiPoint3 &AIProcess::GetActorMountEntryPosition() const {
    if (pMiddleHigh)
        return pMiddleHigh->ActorMountPosition;
    return NiPoint3::ZERO;
}

namespace {

BSSpinLock MountNodeCreateLock;

}  // namespace

void AIProcess::SetHorseMountEntryPosition(const NiPoint3 &arPoint) {
    MiddleHighProcessData *pMiddleHigh2 = pMiddleHigh;
    if (pMiddleHigh2)
        pMiddleHigh2->ActorMountPosition = arPoint;
}

bool AIProcess::HasBeenAttacked() const {
    return pMiddleHigh && pMiddleHigh->bBeenAttacked;
}

void AIProcess::SetBeenAttacked(bool abFlag) {
    if (pMiddleHigh)
        pMiddleHigh->bBeenAttacked = abFlag;
}

float AIProcess::QTorchEvalTimer() const {
    if (pMiddleHigh)
        return pMiddleHigh->fTorchEvalTimer;
    return 0.0f;
}

void AIProcess::ModTorchEvalTimer() {
    if (pMiddleHigh)
        pMiddleHigh->fTorchEvalTimer -= appTimer.QDeltaSeconds();
}

void AIProcess::SetTorchEvalTimer(float afTime) {
    if (pMiddleHigh)
        pMiddleHigh->fTorchEvalTimer = afTime;
}

void AIProcess::SetSleepingTimer(float afTime) {
    if (pMiddleHigh)
        pMiddleHigh->fSleepingTimer = afTime;
}

BSLightingShaderProperty *AIProcess::GetLightingShaderProperty() {
    MiddleHighProcessData *sd = pMiddleHigh;
    return *(sd ? &NiPointer<BSLightingShaderProperty>(sd->pLightingProperty) : &NiPointer<BSLightingShaderProperty>());
}

void AIProcess::SetLightingShaderProperty(BSLightingShaderProperty *apProp) {
    if (pMiddleHigh)
        pMiddleHigh->pLightingProperty = apProp;
}

void AIProcess::SetShouldCalculateLight() {
    if (pMiddleHigh)
        pMiddleHigh->bCalcLight = true;
}

BSPointerHandle<Actor> AIProcess::GetCommandingActor() const {
    return BSPointerHandle<Actor>(pMiddleHigh ? pMiddleHigh->hCommandingActor : BSUntypedPointerHandle<21, 5>::hNull);
}

void AIProcess::DispelCommandedActor(CommandedActorData &arCommandedActorData) {
    if (arCommandedActorData.pActiveEffect)
        arCommandedActorData.pActiveEffect->Dispel(false);
    RemoveCommandedActor(arCommandedActorData);
}

namespace {

InvalidateActiveEffectFunctor::InvalidateActiveEffectFunctor(ActiveEffect *apTargetEffect) : pTargetEffect(apTargetEffect) {}

BSContainer::ForEachResult InvalidateActiveEffectFunctor::operator()(CommandedActorData &arCommandedActorData) {
    if (arCommandedActorData.pActiveEffect == pTargetEffect)
        arCommandedActorData.pActiveEffect = 0;
    return BSContainer::Continue;
}

}  // namespace

void AIProcess::SetLastBoundWeapon(TESObjectWEAP *apBoundWeapon) {
    if (pMiddleHigh)
        pMiddleHigh->pLastBoundWeapon = apBoundWeapon;
}

TESObjectWEAP *AIProcess::GetLastBoundWeapon() {
    if (pMiddleHigh)
        return pMiddleHigh->pLastBoundWeapon;
    return 0;
}

void AIProcess::SetFurniture(Actor &arActor, BSPointerHandle<TESObjectREFR> ahRef) {
    if (pMiddleHigh) {
        if (ahRef != BSUntypedPointerHandle<21, 5>::hNull) {
            if (arActor.GetSitSleepState() != SIT_SLEEP_COUNT) {
                pMiddleHigh->hCurrentFurniture = ahRef;
                return;
            }
        }
        ClearFurniture(arActor, SIT_SLEEP_COUNT);
    }
}

void AIProcess::SetBeginIdlesPlayed(bool abFlag) {
    if (pMiddleHigh)
        pMiddleHigh->bPlayedBeginIdles = abFlag;
}

bool AIProcess::GetBeginIdlesPlayed() const {
    return pMiddleHigh && pMiddleHigh->bPlayedBeginIdles;
}

void AIProcess::SetEndIdlesPlayed(bool abFlag) {
    if (pMiddleHigh)
        pMiddleHigh->bPlayedEndIdles = abFlag;
}

bool AIProcess::GetEndIdlesPlayed() const {
    return pMiddleHigh && pMiddleHigh->bPlayedEndIdles;
}

float AIProcess::GetAlphaMult() const {
    if (pMiddleHigh)
        return pMiddleHigh->fAlphaMult;
    return 1.0f;
}

void AIProcess::SetAlphaMult(float afAlpha) {
    if (pMiddleHigh)
        pMiddleHigh->fAlphaMult = afAlpha;
}

float AIProcess::GetScriptRefractionPower() const {
    if (pMiddleHigh)
        return pMiddleHigh->fScriptRefractPower;
    return 0.0f;
}

void AIProcess::SetScriptRefractionPower(float afRefractPower) {
    if (pMiddleHigh)
        pMiddleHigh->fScriptRefractPower = afRefractPower;
}

void AIProcess::SetRefreshFlareFlags() {
    if (pMiddleHigh)
        pMiddleHigh->bRefreshFlareFlags = true;
}

void AIProcess::SetForceNextUpdate(bool abForce) {
    if (pMiddleHigh)
        pMiddleHigh->bForceNextUpdate = abForce;
}

bool AIProcess::GetForceNextUpdate() const {
    return pMiddleHigh && pMiddleHigh->bForceNextUpdate;
}

void AIProcess::SetIsSummonedCreature(bool abValue) {
    if (pMiddleHigh)
        pMiddleHigh->bSummonedCreature = abValue;
}

bool AIProcess::GetIsSummonedCreature() const {
    return pMiddleHigh && pMiddleHigh->bSummonedCreature;
}

namespace {

DamageRootNodeSetter::DamageRootNodeSetter(MiddleHighProcessData &arData, NiNode *apNode) : rMiddleHighData(arData), pRootNode(apNode) {}

}  // namespace

void AIProcess::StoreDismemberedLimbNode(BGSBodyPartDefs::LIMB_ENUM aeLimb, NiNode *apNode) {
    if (pMiddleHigh) {
        pMiddleHigh->pDamageRootNode[aeLimb] = apNode;
        if (aeLimb == BGSBodyPartDefs::LIMB_HEAD_1)
            pMiddleHigh->pHeadNode = 0;
        else if (aeLimb == BGSBodyPartDefs::LIMB_BEGIN)
            pMiddleHigh->pTorsoNode = 0;
    }
}

NiNode *AIProcess::GetDamageNode(BGSBodyPartDefs::LIMB_ENUM aeIndex) const {
    if (pMiddleHigh)
        return pMiddleHigh->pDamageRootNode[aeIndex];
    return 0;
}

NiAVObject *AIProcess::GetHeadNode() {
    if (pMiddleHigh)
        return pMiddleHigh->pHeadNode;
    return 0;
}

NiAVObject *AIProcess::GetTorsoNode() {
    if (pMiddleHigh)
        return pMiddleHigh->pTorsoNode;
    return 0;
}

NiAVObject *AIProcess::GetFaceTargetSourceNode() const {
    if (pMiddleHigh)
        return pMiddleHigh->pFaceTargetSourceNode;
    return 0;
}

short AIProcess::GetAnimActionSuccess() const {
    return pMiddleHigh ? pMiddleHigh->iAnimActionSuccess : 0;
}

void AIProcess::DeferHideDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiNode *apDismemberedLimbRoot,
    NiNode *apReplacementLimb, bool abExplosion) {
    if (pMiddleHigh) {
        DeferredHideLimb *plimb = new DeferredHideLimb;
        plimb->fDismemberTimer = 0.0f;
        plimb->eLimbIndex = aeLimbIndex;
        plimb->bExplosion = abExplosion;
        plimb->spDismemberedLimbRoot = apDismemberedLimbRoot;
        plimb->spReplacementLimb = apReplacementLimb;
        plimb->pNext = pMiddleHigh->pHeadDeferredHideLimb;
        pMiddleHigh->pHeadDeferredHideLimb = plimb;
    }
}

HitData *AIProcess::GetLastHitData() {
    if (pMiddleHigh)
        return pMiddleHigh->pLastHitData;
    return 0;
}

void AIProcess::SetLastHitData(const HitData &arData) {
    if (!pMiddleHigh)
        return;
    if (!pMiddleHigh->pLastHitData)
        pMiddleHigh->pLastHitData = new HitData(arData);
    else
        *pMiddleHigh->pLastHitData = arData;
}

void AIProcess::ClearLastHitData() {
    if (pMiddleHigh) {
        if (!pMiddleHigh->pLastHitData)
            pMiddleHigh->pLastHitData = new HitData;
        else
            pMiddleHigh->pLastHitData->ClearData();
    }
}

BSFaceGenNiNode *AIProcess::GetFaceSkinnedNode() {
    if (pMiddleHigh)
        return pMiddleHigh->pFaceNodeSkinned;
    return 0;
}

const TESIdleForm *AIProcess::GetFurnitureIdle() const {
    if (pMiddleHigh)
        return pMiddleHigh->pFurnitureIdle;
    return 0;
}

void AIProcess::SetFurnitureIdle(const TESIdleForm *apFurnitureIdle) {
    if (pMiddleHigh)
        pMiddleHigh->pFurnitureIdle = apFurnitureIdle;
}

bool AIProcess::GetAlwaysHit() const {
    return pMiddleHigh && pMiddleHigh->bAlwaysHit;
}

void AIProcess::SetAlwaysHit(bool abAlwaysHit) {
    if (pMiddleHigh)
        pMiddleHigh->bAlwaysHit = abAlwaysHit;
}

bool AIProcess::GetDoNoDamage() const {
    return pMiddleHigh && pMiddleHigh->bDoNoDamage;
}

void AIProcess::SetDoNoDamage(bool abDoNoDamage) {
    if (pMiddleHigh)
        pMiddleHigh->bDoNoDamage = abDoNoDamage;
}

bool AIProcess::GetPreventCombat() const {
    return pMiddleHigh && pMiddleHigh->bPreventCombat;
}

void AIProcess::SetPreventCombat(bool abPreventCombat) {
    if (pMiddleHigh)
        pMiddleHigh->bPreventCombat = abPreventCombat;
}

void AIProcess::SetFaceAnimationData(BSFaceGenAnimationData *apAnimData) {
    if (pMiddleHigh)
        pMiddleHigh->pFaceAnimationData = apAnimData;
}

float AIProcess::GetBleedoutRate() const {
    if (pMiddleHigh)
        return pMiddleHigh->fBleedoutRate;
    return 0.0f;
}

void AIProcess::SetBleedoutRate(float afRate) {
    if (pMiddleHigh)
        pMiddleHigh->fBleedoutRate = afRate;
}

float AIProcess::GetBleedoutTimer() const {
    if (pMiddleHigh)
        return pMiddleHigh->fBleedoutTimer;
    return 0.0f;
}

void AIProcess::SetBleedoutTimer(float afTimer) {
    if (pMiddleHigh)
        pMiddleHigh->fBleedoutTimer = afTimer;
}

float AIProcess::GetBleedoutMaxHealth() const {
    if (pMiddleHigh)
        return pMiddleHigh->fBleedoutMaxHealth;
    return 0.0f;
}

void AIProcess::SetBleedoutMaxHealth(float afValue) {
    if (pMiddleHigh)
        pMiddleHigh->fBleedoutMaxHealth = afValue;
}

void AIProcess::SetBleedoutAttacker(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahAttacker) {
    if (pMiddleHigh)
        pMiddleHigh->hBleedoutAttacker = ahAttacker;
}

BSPointerHandle<Actor> AIProcess::GetBleedoutAttacker() const {
    MiddleHighProcessData *member = pMiddleHigh;
    return BSPointerHandle<Actor>(member ? member->hBleedoutAttacker : BSUntypedPointerHandle<21, 5>::hNull);
}

void AIProcess::SetWardState(MagicSystem::WardState aeState) {
    if (pMiddleHigh)
        pMiddleHigh->eWardState = aeState;
}

MagicSystem::WardState AIProcess::GetWardState() const {
    if (pMiddleHigh)
        return pMiddleHigh->eWardState;
    return MagicSystem::WS_NONE;
}

float AIProcess::GetMaxWardPower() const {
    if (pMiddleHigh)
        return pMiddleHigh->fMaxWardPower;
    return -1.0f;
}

void AIProcess::SetMaxWardPower(float afVal) {
    if (pMiddleHigh)
        pMiddleHigh->fMaxWardPower = afVal;
}

unsigned __int64 AIProcess::GetNextExtraArrow3DUpdate() const {
    if (pMiddleHigh)
        return pMiddleHigh->uiNextExtraArrow3DUpdate;
    return 0xFFFFFFFFFFFFFFFF;
}

void AIProcess::SetNextExtraArrow3DUpdate(unsigned __int64 auiNext) {
    if (pMiddleHigh)
        pMiddleHigh->uiNextExtraArrow3DUpdate = auiNext;
}

bool AIProcess::HasPerkEntries(unsigned char acEntryPoint) const {
    return pMiddleHigh && pMiddleHigh->pPerkData && acEntryPoint < 158 && pMiddleHigh->pPerkData->PerkEntryArrays[acEntryPoint].QSize() > 0;
}

void AIProcess::ForEachPerkEntry(unsigned char acEntryPoint, PerkEntryVisitor &arVisitor) {
    if (pMiddleHigh && pMiddleHigh->pPerkData && acEntryPoint < 158 && pMiddleHigh->pPerkData->PerkEntryArrays[acEntryPoint].QSize() > 0)
        pMiddleHigh->pPerkData->PerkEntryArrays[acEntryPoint].ForEach(arVisitor);
}

void AIProcess::NotifyInventoryEvent(const ActorInventoryEvent &arEvent) {
    if (pMiddleHigh)
        pMiddleHigh->InventoryEventSource.Notify(arEvent);
}

void AIProcess::RegisterActorInventoryEventSink(BSTEventSink<ActorInventoryEvent> *apSink) {
    if (pMiddleHigh)
        pMiddleHigh->InventoryEventSource.RegisterSink(apSink);
}

void AIProcess::UnregisterActorInventoryEventSink(BSTEventSink<ActorInventoryEvent> *apSink) {
    if (pMiddleHigh)
        pMiddleHigh->InventoryEventSource.UnregisterSink(apSink);
}

void AIProcess::TrapSoul() {
    if (pMiddleHigh)
        pMiddleHigh->bSoulTrapped = true;
}

bool AIProcess::GetSoulTrapped() const {
    return pMiddleHigh && pMiddleHigh->bSoulTrapped;
}

void AIProcess::StartDeferredKill(bool abFromScript) {
    if (pMiddleHigh) {
        if (pMiddleHigh->uiDeferredKill == 0)
            pMiddleHigh->uiDeferredKill = 1;
        pMiddleHigh->bScriptDeferredKill |= abFromScript;
        if (pMiddleHigh && pMiddleHigh->uiDeferredKill > 0)
            pMiddleHigh->fDeferredKillTimer = fBetaDeferredKillTimer.Float();
    }
}

void AIProcess::EndDeferredKill(bool abFromScript, Actor &arActor) {
    if (pMiddleHigh && abFromScript == pMiddleHigh->bScriptDeferredKill) {
        if (pMiddleHigh->uiDeferredKill > 1) {
            pMiddleHigh->uiDeferredKill = 0;
            arActor.Kill(pPlayer, 0.0f, true, false);
        } else {
            pMiddleHigh->uiDeferredKill = 0;
        }
        pMiddleHigh->bScriptDeferredKill = false;
    }
}

bool AIProcess::IsDeferredKill() const {
    return pMiddleHigh && pMiddleHigh->uiDeferredKill > 0;
}

void AIProcess::ResetDeferredKillStatus() {
    if (pMiddleHigh)
        pMiddleHigh->uiDeferredKill = 0;
}

bool AIProcess::IsScriptDeferredKill() const {
    return pMiddleHigh && pMiddleHigh->bScriptDeferredKill;
}

SettingT<INISettingCollection> fBetaDeferredKillTimer("fBetaDeferredKillTimer:General", 15.0f);

void AIProcess::StartDeferredKillTimer() {
    if (pMiddleHigh && pMiddleHigh->uiDeferredKill > 0)
        pMiddleHigh->fDeferredKillTimer = fBetaDeferredKillTimer.Float();
}

void AIProcess::StartKillMoveTimer() {
    if (pMiddleHigh)
        pMiddleHigh->fKillMoveTimer = fKillMoveMaxDuration.Float();
}

void AIProcess::StartStaggerTimer() {
    if (pMiddleHigh)
        pMiddleHigh->fStaggerTimer = fStaggerMaxDuration.Float();
}

void AIProcess::StartMountDismountTimer() {
    if (pMiddleHigh)
        pMiddleHigh->fMountDismountSafetyTimer = fMountDismountTimeoutG.Float();
}

void AIProcess::ClearMountDismountTimer() {
    if (pMiddleHigh)
        pMiddleHigh->fMountDismountSafetyTimer = -FLT_MAX;
}

void AIProcess::StartRangeWaypointIdleTimer() {
    if (pMiddleHigh)
        pMiddleHigh->RangeWaypointIdleTimer.SetRemainingTime(fAIRangeStartIdlingCooldown.uValue.f);
}

float AIProcess::GetRangeWaypointIdleTimeRemaining() const {
    MiddleHighProcessData *obj = pMiddleHigh;
    float fValue = 0.0f;
    if (obj)
        fValue = obj->RangeWaypointIdleTimer.RemainingTime();
    return fValue;
}

void AIProcess::ClearRangeWaypointIdleTimer() {
    if (pMiddleHigh)
        pMiddleHigh->RangeWaypointIdleTimer = -FLT_MAX;
}

bool AIProcess::CheckRangeWaypointIdleTimer() const {
    if (pMiddleHigh) {
        if (pMiddleHigh->RangeWaypointIdleTimer.RemainingTime() <= 0.0f)
            return true;
    }
    return false;
}

void AIProcess::ClearNodes() {
    if (pMiddleHigh) {
        memset(pMiddleHigh->pDamageRootNode, 0, 208);
        pMiddleHigh->pHeadNode = 0;
        pMiddleHigh->pTorsoNode = 0;
        pMiddleHigh->pFaceTargetSourceNode = 0;
    }
}

void AIProcess::ProcessNotify(Actor *apActor) {
    if (pMiddleHigh && hTarget == 0)
        SetTargetForPackage(apActor);
    AddToProcedureIndexRunning(apActor, 1);
}

void AIProcess::ProcessMovementBlocked(Actor *apActor) {
    bool bexecute = true;
    if (Calendar::QInstance().GetTimeScale() > 0.0f) {
        MiddleHighProcessData *parent = pMiddleHigh;
        float start;
        if (parent) {
            ActorPackage *timing = parent->RunOncePackage.GetTESPackage() ? &parent->RunOncePackage : &CurrentPackage;
            start = timing->GetPackageStartTime();
        } else {
            start = CurrentPackage.GetPackageStartTime();
        }
        float now = Calendar::QInstance().GetHour();
        bexecute = fabsf(now - start) >= fMovementBlockedTimer.uValue.f;
    }
    if (bexecute) {
        AddToProcedureIndexRunning(apActor, 1);
        if (CurrentPackage.GetTESPackage())
            CurrentPackage.GetTESPackage()->SetIsCreated(true);
    }
}

bool AIProcess::QRunningPackageIdle() const {
    return pMiddleHigh && pMiddleHigh->pCurrentIdle;
}

bool AIProcess::ShouldPickPackIdle(Actor *apActor) {
    bool bResult = false;
    if (!GetPackageIdleDone() && pMiddleHigh) {
        if ((!pMiddleHigh->pCurrentIdle || GetPickNewIdle()) && !apActor->IsInActiveCombat()) {
            if (!apActor->IsPathing() || apActor->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
                bResult = true;
        }
    }
    return bResult;
}

bool AIProcess::ProcessEatOneHour_MiddleHigh(Actor *apActor) {
    TESBoundObject *pBestFoodItem = apActor->GetBestFoodItem();
    if (pBestFoodItem) {
        apActor->Eat(pBestFoodItem, 0);
        AddToProcedureIndexRunning(apActor, 1);
    }
    return false;
}

bool AIProcess::GetDyingFromBleedout() const {
    return pMiddleHigh && pMiddleHigh->bDyingFromBleedout;
}

void AIProcess::SetDyingFromBleedout(bool abValue) {
    if (pMiddleHigh)
        pMiddleHigh->bDyingFromBleedout = abValue;
}

void AIProcess::ClearPerks() {
    if (pMiddleHigh)
        MiddleHighUtil::ClearPerks(*pMiddleHigh);
}

BSSpinLock *AIProcess::GetEquippedItemArrayLock() const {
    if (pMiddleHigh)
        return &pMiddleHigh->EquippedItemsLock;
    return 0;
}

const BSTArray<EquippedItem, BSTArrayHeapAllocator> *AIProcess::GetEquippedItemArray() const {
    if (pMiddleHigh)
        return &pMiddleHigh->EquippedItems;
    return 0;
}

void AIProcess::GetCurrentEquipmentArray(const Actor *apActor, BSScrapArray<const IKeywordFormBase *> &arEquipmentArray) const {
    if (apActor)
        MiddleHighUtil::AddActorWeaponsToTargetKeywords(*apActor, arEquipmentArray);
}

bool AIProcess::SetWeaponBonesCulled(const Actor &arActor, bool aCullStateToSet, WEAPON_CULL_TYPE aeWeaponCullType) {
    return (aCullStateToSet ? CullWeapons(aeWeaponCullType) : UncullWeapons(aeWeaponCullType)) &&
        SetWeaponBonesCulledHelper(arActor, aCullStateToSet);
}

void AIProcess::ResetCullWeapons() {
    if (pMiddleHigh) {
        pMiddleHigh->bAnimWeaponCull = false;
        pMiddleHigh->ucWeaponCullCounter = 2;
    }
}

bool AIProcess::GetShouldWeaponsBeCulled() const {
    return !pMiddleHigh || pMiddleHigh->ucWeaponCullCounter > 0;
}

bool AIProcess::QAnimWeaponCulled() const {
    return pMiddleHigh && (pMiddleHigh->ucWeaponCullCounter & 1) != 0;
}

unsigned char AIProcess::QCodeWeaponCulled() const {
    if (pMiddleHigh)
        return pMiddleHigh->ucWeaponCullCounter;
    return 1;
}

MuzzleFlash *AIProcess::GetCurrentMuzzleFlash(BGSEquipIndex aEquipIndex) {
    NiPointer<EquippedWeaponData> spPointer(0);
    return GetEquippedWeaponData(aEquipIndex, spPointer) ? spPointer->QMuzzleFlash() : 0;
}

AimModel *AIProcess::GetAimModel(BGSEquipIndex aEquipIndex) const {
    NiPointer<EquippedWeaponData> spPointer(0);
    return GetEquippedWeaponData(aEquipIndex, spPointer) ? spPointer->QAimModel() : 0;
}

namespace {

BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> *EditorDeadClothCacheExtraData::QClothExtraDataCache() {
    return &ClothCache;
}

const BSFixedString &EditorDeadClothCacheExtraData::QExtraDataStr() {
    return ExtraDataStr;
}

const BSFixedString EditorDeadClothCacheExtraData::ExtraDataStr("CCED");

}  // namespace

const BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> *AIProcess::GetClothExtraDataCache(const Actor &arActor) const {
    return AccessClothExtraDataCache(arActor);
}
