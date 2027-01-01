#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bsclothextradata.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsutilities.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess_middlehigh.local.h"
#include "game/ai/aiprocesspriv.h"
#include "game/magic/activeeffect.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/misc/bipedanim.h"
#include "shared/tesforms/objects/tesobject.h"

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

CommandedActorData::CommandedActorData(const CommandedActorData &arCopy) {
    hCommandedActor = 0;
    hCommandedActor = arCopy.hCommandedActor;
    pActiveEffect = arCopy.pActiveEffect;
}

bool CommandedActorData::operator==(const CommandedActorData &arCompare) const {
    return hCommandedActor == arCompare.hCommandedActor;
}

namespace {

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

SetAmmoItemInfoFunctor::SetAmmoItemInfoFunctor(TESBoundObject *apAmmoObj) : pAmmoObj(apAmmoObj) {}

namespace {

NiNode *GetBoneUtil(MiddleHighProcessData *apMiddleHigh, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBiped, const BSFixedString &arName) {
    if (apMiddleHigh &&aspBiped)
        return static_cast<NiNode *>(BSUtilities::GetObjectByName(aspBiped->GetRoot(), arName, true, true));
    return 0;
}

InvalidateActiveEffectFunctor::InvalidateActiveEffectFunctor(ActiveEffect *apTargetEffect) : pTargetEffect(apTargetEffect) {}

BSContainer::ForEachResult InvalidateActiveEffectFunctor::operator()(CommandedActorData &arCommandedActorData) {
    if (arCommandedActorData.pActiveEffect == pTargetEffect)
        arCommandedActorData.pActiveEffect = 0;
    return BSContainer::Continue;
}

DamageRootNodeSetter::DamageRootNodeSetter(MiddleHighProcessData &arData, NiNode *apNode) : rMiddleHighData(arData), pRootNode(apNode) {}

}  // namespace

SettingT<INISettingCollection> fBetaDeferredKillTimer("fBetaDeferredKillTimer:General", 15.0f);

namespace {

BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> *EditorDeadClothCacheExtraData::QClothExtraDataCache() {
    return &ClothCache;
}

const BSFixedString &EditorDeadClothCacheExtraData::QExtraDataStr() {
    return ExtraDataStr;
}

}  // namespace
