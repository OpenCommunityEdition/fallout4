#include "bsanimation/bsanimationupdatedata.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsxflags.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/processlists.h"
#include "game/magic/modelreferenceeffect.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niintegerextradata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/weaponanimationgraphmanagerholder.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bipedanim.local.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace ActorUtils { NiAVObject *GetBodyPart3D(const Actor &, NiAVObject &, const BGSBodyPartDefs::LIMB_ENUM &, bool); }
extern bool bSkipRemovePart;
namespace { BSFixedString StripFaceBonesName(const BSFixedString &aOriginalName); }
namespace { void StripFaceBonesNamesFromSkins(NiNode &arNode); }

SettingT<GameSettingCollection> fBodyMorphWeaponAdjustMult("fBodyMorphWeaponAdjustMult", 0.5f);
SettingT<GameSettingCollection> sHandToHandIcon("sHandToHandIcon", "Icons\\Weapons\\HandToHand.dds");
SettingT<INISettingCollection> bLoadHelmetsInBackground("bLoadHelmetsInBackground:BackgroundLoad", true);
BSSpinLock sPartsCriticalSection;

namespace {

void StripFaceBonesNamesFromSkins(NiNode &arNode) {
    BSVisit::TraverseScenegraphGeometries(&arNode, [](BSGeometry *apGeom) -> BSVisit::BSVisitControl {
        if (apGeom && apGeom->QSkinInstance())
            apGeom->SetName(StripFaceBonesName(apGeom->GetName()));
        return BSVisit::Continue;
    });
}

}  // namespace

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

BGSDefaultObject AmmoWornKeyword("AmmoWornKeyword_DO", KYWD_ID, "This ammo is worn on the actors body.");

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

BGSDefaultObject SkipSegmentChecksKeyword("SkipSegmentChecksKeyword_DO", KYWD_ID,
                                          "This keyword is added to a race to suppress the missing segment data warnings.");

void BipedAnim::HideShowBufferedSkin(NiAVObject *apObj, BIPED_OBJECT aeBipedObject, bool abFirstPerson) {
    if (!apObj)
        return;
    NiNode *pnode = apObj->IsNode();
    if (pnode) {
        for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i) {
            NiAVObject *child = pnode->GetAt(i);
            HideShowBufferedSkin(child, aeBipedObject, abFirstPerson);
        }
    } else {
        BSTriShape *leaf = apObj->IsTriShape();
        HideShowSkinParts(leaf, aeBipedObject, abFirstPerson);
    }
}

void BipedAnim::HideHeadTri(NiAVObject *apObj, BIPED_OBJECT aeBipedObject) {
    BSVisit::TraverseScenegraphGeometries(apObj, [&](BSGeometry *apGeom) -> BSVisit::BSVisitControl {
        BSGeometrySegmentData *pseg = apGeom->GetSegmentData();
        if (pseg) {
            unsigned int itestUserIndex = aeBipedObject + 30;
            for (unsigned int i = 0; i < pseg->GetNumSegments(); ++i) {
                unsigned int uisubSegmentIndex = pseg->GetSubSegmentIndex(i, itestUserIndex);
                if (uisubSegmentIndex != 0xFF)
                    pseg->DisableSegment(i, uisubSegmentIndex, false);
            }
        }
        return BSVisit::Continue;
    });
}

bool BipedAnim::IsFaceBonesObject(BIPED_OBJECT aBipedObject) {
    return object[aBipedObject].pPart != 0 && object[aBipedObject].pPart->QHasFacebonesData();
}

void BipedAnim::AddAddonNodes(NiNode *apClonedFrom, NiNode *apNode, BIPED_OBJECT aeAttachmentType, TESObjectREFR *apRequester,
    BSTSmartPointer<BipedAnim> &apBiped) {
    BSXFlags *pbsx = BSXFlags::Find(apClonedFrom);
    if (pbsx) {
        if (apRequester && aeAttachmentType != BO_NONE) {
            if (!apBiped)
                apBiped = apRequester->GetBiped();
            if (apBiped.GetPtr()) {
                TESForm *parent = apBiped->object[aeAttachmentType].Parent.QObject();
                if (apBiped->object[aeAttachmentType].Parent.IsValid() && parent->GetFormTypeAsChar() == LIGH_ID)
                    static_cast<TESObjectLIGH *>(parent)->GenDynamic(apRequester, apNode, true, true, false, 0, 0.0f, false);
            }
        }
        if (pbsx->QAddon())
            TESObjectREFR::AddAddonNodes(apNode);
    }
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

bool BipedAnim::SetBipObjectGraphVar(BIPED_OBJECT aeBipedObject, const BSFixedString &arVariable, int aiValue) {
    BIPOBJECT *pbipObj = GetBipObject(aeBipedObject);
    if (pbipObj && pbipObj->spObjectGraphManager.GetPtr())
        return pbipObj->spObjectGraphManager->SetGraphVariable(arVariable, aiValue);
    return false;
}

bool BipedAnim::SetBipObjectGraphVar(BIPED_OBJECT aeBipedObject, const BSFixedString &arVariable, float afValue) {
    BIPOBJECT *pbipObj = GetBipObject(aeBipedObject);
    if (pbipObj && pbipObj->spObjectGraphManager.GetPtr())
        return pbipObj->spObjectGraphManager->SetGraphVariable(arVariable, afValue);
    return false;
}

void BipedAnim::Revert() {
    for (unsigned int i = 0; i < 44; ++i) {
        if (object[i].spHitEffect) {
            ProcessLists::QInstance().RemoveTempEffect(object[i].spHitEffect);
            object[i].spHitEffect = 0;
        }
    }
}

bool BipedAnim::FadeNodeOrParentCulled(NiAVObject *apObj) {
    bool bretVal = false;
    if (apObj) {
        NiNode *pparent = apObj->GetParent();
        bool bfadeNode = false;
        while (pparent && !bretVal && !bfadeNode) {
            bretVal = pparent->GetAppCulled();
            if (!bretVal && pparent->IsFadeNode()) {
                pparent = pparent->GetParent();
                bfadeNode = true;
                if (pparent)
                    bretVal = pparent->GetAppCulled();
            } else {
                pparent = pparent->GetParent();
            }
        }
    }
    return bretVal;
}
