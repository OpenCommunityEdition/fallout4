#include "bsanimation/bsanimationupdatedata.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/processlists.h"
#include "game/magic/modelreferenceeffect.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/animation/weaponanimationgraphmanagerholder.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bipedanim.local.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace ActorUtils { NiAVObject *GetBodyPart3D(const Actor &, NiAVObject &, const BGSBodyPartDefs::LIMB_ENUM &, bool); }
extern bool bSkipRemovePart;

SettingT<GameSettingCollection> fBodyMorphWeaponAdjustMult("fBodyMorphWeaponAdjustMult", 0.5f);
SettingT<GameSettingCollection> sHandToHandIcon("sHandToHandIcon", "Icons\\Weapons\\HandToHand.dds");
SettingT<INISettingCollection> bLoadHelmetsInBackground("bLoadHelmetsInBackground:BackgroundLoad", true);

BIPOBJECT::BIPOBJECT() : Parent(0, 0), pModExtra(0), pArmorAddon(0), pPart(0), pSkinTexture(0), bSkinned(false) {}

void BIPOBJECT::SetModExtra(const BGSObjectInstanceExtra *apExtra) {
    if (pModExtra) {
        delete pModExtra;
        pModExtra = 0;
    }
    if (apExtra)
        pModExtra = BGSObjectInstanceExtra::MakeCopy(*apExtra);
}

UpdateAnimationBIPObjectVisitor::UpdateAnimationBIPObjectVisitor(const BSAnimationUpdateData &arUpdateData) : rUpdateData(arUpdateData) {}

bool UpdateAnimationBIPObjectVisitor::operator()(const BIPED_OBJECT &arBIPED_OBJECT, const BIPOBJECT &arBIPOBJECT) const {
    if (arBIPOBJECT.spObjectGraphManager)
        arBIPOBJECT.spObjectGraphManager->UpdateWeaponManager(rUpdateData);
    return true;
}

namespace {

bool SlotRequiresRetarget(BIPED_OBJECT aeSlotC) {
    bool bResult = false;
    if (static_cast<unsigned int>(aeSlotC - 32) <= 7 || aeSlotC == BO_WEAPON_GUN)
        bResult = true;
    return bResult;
}

}  // namespace

void BipedAnim::InitRoot(const TESObjectREFR &arRefr, NiAVObject &arRoot) {
    const TESObjectREFR *pREFR = arRefr.GetFormTypeAsChar() == 65 ? &arRefr : 0;
    if (pREFR) {
        BGSBodyPartDefs::LIMB_ENUM eLIMB_ENUM = BGSBodyPartDefs::LIMB_ROOT;
        NiAVObject *pBodyPart3D = ActorUtils::GetBodyPart3D(*static_cast<const Actor *>(pREFR), arRoot, eLIMB_ENUM, false);
        if (pBodyPart3D) {
            const NiRTTI *pRTTI = pBodyPart3D->GetRTTI();
            for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
                if (pRTTI2 == &NiNode::ms_RTTI) {
                    pRoot = static_cast<NiNode *>(pBodyPart3D);
                    return;
                }
            }
        }
    }
}

void BipedAnim::RemovePart(BIPED_OBJECT apObj, bool abQueue3DTasks) {
    if (!bSkipRemovePart)
        RemovePart(&object[apObj], abQueue3DTasks);
}

namespace {

RemoveDecalsFunctor::RemoveDecalsFunctor() {}

BSVisit::BSVisitControl RemoveDecalsFunctor::operator()(BSGeometry *apGeometry) {
    BGSDecalManager::QInstance().RemoveAllDecalsFrom3D(apGeometry);
    return BSVisit::Continue;
}

}  // namespace

void BipedAnim::RemoveBipedAmmo() {
    if (!bSkipRemovePart)
        RemovePart(&object[40], true);
}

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

BGSEquipIndex BipedAnim::GetBipedObjectEquipIndex(TESObjectREFR *apREFR, TESForm *apForm, BIPED_OBJECT aeBIPED_OBJECT) {
    return BGSEquipIndex(aeBIPED_OBJECT == apREFR->GetShieldObject());
}

namespace {

Unculler::Unculler(NiAVObject *apSkeleton) : pSkeleton(apSkeleton) {}

}  // namespace

void BipedAnim::Revert() {
    for (unsigned int i = 0; i < 44; ++i) {
        if (object[i].spHitEffect) {
            ProcessLists::QInstance().RemoveTempEffect(object[i].spHitEffect);
            object[i].spHitEffect = 0;
        }
    }
}
