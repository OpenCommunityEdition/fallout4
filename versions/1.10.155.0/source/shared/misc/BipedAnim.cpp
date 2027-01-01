#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bipedanim.local.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<GameSettingCollection> fBodyMorphWeaponAdjustMult("fBodyMorphWeaponAdjustMult", 0.5f);
SettingT<GameSettingCollection> sHandToHandIcon("sHandToHandIcon", "Icons\\Weapons\\HandToHand.dds");
SettingT<INISettingCollection> bLoadHelmetsInBackground("bLoadHelmetsInBackground:BackgroundLoad", true);

namespace {

bool SlotRequiresRetarget(BIPED_OBJECT aeSlotC) {
    bool bResult = false;
    if (static_cast<unsigned int>(aeSlotC - 32) <= 7 || aeSlotC == BO_WEAPON_GUN)
        bResult = true;
    return bResult;
}

RemoveDecalsFunctor::RemoveDecalsFunctor() {}

}  // namespace

FindEquippedExtraDataFunctor::FindEquippedExtraDataFunctor(unsigned char acExtraType) : pExtraData(0), uiStackIndex(0),
                                                           cExtraType(acExtraType) {}

const BSExtraData *FindEquippedExtraDataFunctor::QExtraData() const {
    return pExtraData;
}

unsigned int FindEquippedExtraDataFunctor::QStackIndex() const {
    return uiStackIndex;
}

bool BipedAnim::IsFaceBonesObject(BIPED_OBJECT aBipedObject) {
    return object[aBipedObject].pPart != 0 && object[aBipedObject].pPart->QHasFacebonesData();
}

DoAdjustSkinComplexion::DoAdjustSkinComplexion(BIPED_OBJECT aeBipObj, BIPOBJECT *apBipObj,
                                               BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActorRef) :
                                               eBipObj(aeBipObj), pBipObj(apBipObj), hActorRef(ahActorRef) {}

BuildObjectArrayFunctor::BuildObjectArrayFunctor(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> &arObjectA) : rObjectA(arObjectA) {}

namespace {

Unculler::Unculler(NiAVObject *apSkeleton) : pSkeleton(apSkeleton) {}

}  // namespace
