#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsutilities.h"
#include "bsmain/bsvaluenode.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadgame.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr.local.h"

namespace { bool DoAttachedModsHavePhysicsRec(NiAVObject &, bool); }
extern BGSSaveLoadGame *pSaveLoadGame;
extern TESObjectSTAT *pPlaneMarker;
extern TESObjectSTAT *pPortalMarker;
extern TESObjectSTAT *pCollisionMarker;
extern TESObjectSTAT *pWaterCurrentZoneMarker;
extern TESObjectSTAT *pLightBoxMarker;
extern TESObjectSTAT *pLODClipVolume;
extern SettingT<INISettingCollection> fPrimitiveAlphaActivator;
extern SettingT<INISettingCollection> fPrimitiveAlphaMultibound;
extern SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace;
extern SettingT<INISettingCollection> fPrimitiveAlphaSoundEmitter;
extern SettingT<INISettingCollection> fPrimitiveAlphaOcclusion;
extern SettingT<INISettingCollection> fPrimitiveAlphaPortal;
extern SettingT<INISettingCollection> fPrimitiveAlphaRoom;
extern SettingT<INISettingCollection> fPrimitiveAlphaCollision;
extern SettingT<INISettingCollection> fPrimitiveAlphaCurrent;
extern SettingT<INISettingCollection> fPrimitiveAlphaLight;
extern SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume;
extern SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume;
extern SettingT<INISettingCollection> fPrimitiveAlphaMultiplier;
namespace BGSInventoryItemUtils {
int GetInventoryValue(TESBoundObject *apObject, const ExtraDataList &arExtra);
}
extern BGSDefaultObject LODLinkDO;
namespace TESHavokUtilities {
bool Should3DRagDoll(const TESObjectREFR *apRef, NiAVObject *ap3D);
}
namespace Workshop {
bool HasRecipe(const TESObjectREFR &arRef);
}
namespace Workshop {
TESObjectREFR *FindNearestValidWorkshop(const TESObjectREFR &arRef);
}

namespace {

SettingT<INISettingCollection> uiDefaultReferenceSoundFadeTimeMS("uiDefaultReferenceSoundFadeTimeMS:Audio", 1000u);
SettingT<INISettingCollection> uiParentedMarkerSoundFadeTimeMS("uiParentedMarkerSoundFadeTimeMS:Audio", 500u);

}  // namespace

SettingT<INISettingCollection> fPrimitiveAlphaActivator("fPrimitiveAlphaActivator:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaMultibound("fPrimitiveAlphaMultibound:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace("fPrimitiveAlphaAcousticSpace:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaSoundEmitter("fPrimitiveAlphaSoundEmitter:Graphics", 1.0f);
SettingT<INISettingCollection> fPrimitiveAlphaOcclusion("fPrimitiveAlphaOcclusion:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaPortal("fPrimitiveAlphaPortal:Graphics", 0.25f);
SettingT<INISettingCollection> fPrimitiveAlphaRoom("fPrimitiveAlphaRoom:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaCollision("fPrimitiveAlphaCollision:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaCurrent("fPrimitiveAlphaCurrent:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaLight("fPrimitiveAlphaLight:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume("fPrimitiveAlphaLODClipVolume:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume("fPrimitiveAlphaDecalVolume:General", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaMultiplier("fPrimitiveAlphaMultiplier:General", 2.0f);
SettingT<INISettingCollection> bPreventHavokAddClutter("bPreventHavokAddClutter:HAVOK", false);
SettingT<INISettingCollection> bPreventHavokAddAll("bPreventHavokAddAll:HAVOK", false);
SettingT<INISettingCollection> TESObjectREFR::bPrimitivesOn("bPrimitivesOn", false);
SettingT<INISettingCollection> fDefaultWaterfallCurrentVelocity("fDefaultWaterfallCurrentVelocity:HAVOK", 6.0f);
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotX("fDogmeatAttachWEAPRotX", 0.0f);
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotY("fDogmeatAttachWEAPRotY", 90.0f);
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotZ("fDogmeatAttachWEAPRotZ", 90.0f);
SettingT<GameSettingCollection> bDogmeatDropNonCarryItem("bDogmeatDropNonCarryItem", true);

LOADED_REF_DATA::LOADED_REF_DATA()
    : pCurrentWaterType(nullptr), fRelevantWaterHeight(-FLT_MAX), fCachedRadius(-1.0f), iFlags(0), iUnderwaterCount(0) {}

TESContainer *TESObjectREFR::HasContainer() const {
    TESContainer *pcont = nullptr;
    if (GetObjectReference())
        pcont = GetObjectReference()->GetFormComponentT<TESContainer>();
    return pcont;
}

bool TESObjectREFR::MakeInventoryChanges() {
    if (!pInventoryList) {
        TESContainer *pcont = HasContainer();
        if (pcont)
            CreateInventoryList(pcont);
    }
    return pInventoryList != nullptr;
}

FindTextDataFunctor::FindTextDataFunctor(TESObjectREFR &arExtraRef)
    : rExtraRef(arExtraRef), pExtraTextDisplayData(nullptr), eResult(BSContainer::Continue) {}

BSContainer::ForEachResult FindTextDataFunctor::operator()(const ExtraDataList &arExtra) {
    if (arExtra.GetOriginalReferenceHandle() == rExtraRef.GetHandle()) {
        pExtraTextDisplayData = arExtra.GetTextData();
        eResult = BSContainer::Stop;
    }
    return eResult;
}

BSContainer::ForEachResult FindTextDataFunctor::operator()(const BGSInventoryItem &arItem) {
    arItem.ForEachExtraList(*this);
    return eResult;
}

ExtraTextDisplayData *FindTextDataFunctor::QExtra() const {
    return pExtraTextDisplayData;
}

void TESObjectREFR::UpdateCachedAttractFormFlag() {
    bool battract = false;
    BSScrapArray<const BGSKeyword *> keywordA(32);
    CollectAllKeywords(keywordA, nullptr);
    keywordA.ForEach([&battract](const BGSKeyword *apKey) -> BSContainer::ForEachResult {
        battract = apKey && apKey->CheckInGameFormFlags(32);
        return battract ? BSContainer::Stop : BSContainer::Continue;
    });
    if (CheckInGameFormFlags(32) != battract)
        SetInGameFormFlags(32, battract);
}

namespace {

ColObjSaveLoad::ColObjSaveLoad(bhkNPCollisionObject &arColObj)
    : LinVel(NiPoint3::ZERO), AngVel(NiPoint3::ZERO), pColObj(&arColObj), ActiveBody(false), RestoreSetLocal(false), PrevSetLocal(false),
      ForceNoSync(false) {}

ClearOriginalReferenceFunctor::ClearOriginalReferenceFunctor() {}

void ClearOriginalReferenceFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().SetOriginalReferenceHandle(BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle<>::hNull));
}

}  // namespace

void TESObjectREFR::SetDelete(bool abDeleted) {
    if (abDeleted && TESDataHandler::QInitialized() && !GetPersistentFlag() && !TESDataHandler::QInstance().GetClearingData() &&
        TESDataHandler::QInstance().IsFormIDCreated(GetFormID()) && !GetTemporary() && !pSaveLoadGame->GetSaveGameLoading()) {
        pSaveLoadGame->RemoveChanges(this);

        // The item that stands for this reference in a container forgets it.
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcontref(
            spExtraList->GetContainerReferenceHandle());
        if (spcontref && spcontref->HasInventoryChanges()) {
            BSPointerHandle<TESObjectREFR> hthis = GetHandle();
            unsigned int foundstack = 0xFFFFFFFF;
            spcontref->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                if (arItem.QObject() == GetObjectReference()) {
                    unsigned int stackindex = 0;
                    arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                        if (arStack.QExtra().GetOriginalReferenceHandle() == hthis)
                            foundstack = stackindex;
                        else
                            ++stackindex;
                        return foundstack == 0xFFFFFFFF ? BSContainer::Continue : BSContainer::Stop;
                    });
                }
                return foundstack == 0xFFFFFFFF ? BSContainer::Continue : BSContainer::Stop;
            });

            if (foundstack != 0xFFFFFFFF) {
                BGSInventoryItem::CheckStackIDFunctor comparefunc(foundstack);
                ClearOriginalReferenceFunctor writefunc;
                spcontref->pInventoryList->FindAndWriteStackDataForItem(GetObjectReference(), comparefunc, writefunc,
                                                                          &BGSInventoryList::StandardObjectCompareCallbackFn, false);
            }
        }
    }
    TESForm::SetDelete(abDeleted);
}

bool TESObjectREFR::GetTargeted() {
    return (GetFormFlags() & 0x40000) ? true : false;
}

bool TESObjectREFR::IsContainerRef(TESObjectREFR *apRef, __int64) {
    bool bresult = false;
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        if (apRef->GetObjectReference()->GetFormType() == CONT_ID)
            bresult = true;
    }
    return bresult;
}

bool TESObjectREFR::IsActorRef(TESObjectREFR *apRef, __int64) {
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        TESBoundObject *pobject = apRef->GetObjectReference();
        if (pobject) {
            switch (pobject->GetFormType()) {
            case TACT_ID:
            case NPC__ID:
                return true;
            }
        }
    }
    return false;
}

bool TESObjectREFR::IsRefType(TESObjectREFR *apRef, __int64 aiFilterData) {
    bool bresult = false;
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        if (apRef->GetObjectReference() && apRef->GetObjectReference()->GetFormType() == static_cast<ENUM_FORM_ID>(aiFilterData)) {
            switch (apRef->GetObjectReference()->GetFormType()) {
            case TREE_ID:
            case FLOR_ID:
                break;
            default:
                bresult = true;
                break;
            }
        }
    }
    return bresult;
}

bool TESObjectREFR::IsNonContainerRef(TESObjectREFR *apRef, __int64) {
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        TESBoundObject *pobject = apRef->GetObjectReference();
        if (!pobject || pobject->GetFormType() != CONT_ID) {
            switch (pobject->GetFormType()) {
            case TREE_ID:
            case FLOR_ID:
                return false;
            default:
                return true;
            }
        }
    }
    return false;
}

bool TESObjectREFR::IsNotMultiBoundRef(TESObjectREFR *apRef, __int64) {
    if (!apRef || apRef->GetDelete() || apRef->GetTemporary())
        return false;
    switch (apRef->GetObjectReference()->GetFormType()) {
    case TREE_ID:
    case FLOR_ID:
        return false;
    }
    return !apRef->IsMultiBoundRef();
}

bool TESObjectREFR::IsNotWaterRef(TESObjectREFR *apRef, __int64 aiFilterData) {
    if (!apRef || apRef->GetDelete())
        return false;
    if (apRef->GetParentCell() != reinterpret_cast<TESObjectCELL *>(aiFilterData))
        return false;
    TESBoundObject *pobject = apRef->GetObjectReference();
    if (pobject && pobject->GetFormType() == ACTI_ID && static_cast<TESObjectACTI *>(pobject)->GetWaterType())
        return false;
    return true;
}

bool TESObjectREFR::IsMultiBoundRef(TESObjectREFR *apRef, __int64 aiFilterData) {
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        if (apRef->IsMultiBoundRef()) {
            if (apRef != reinterpret_cast<TESObjectREFR *>(aiFilterData))
                return true;
        }
    }
    return false;
}

namespace {

bool CheckTimeControllers(NiTimeController *apCont, bool abExcludeManagerControlled) {
    bool bvalid = false;
    if (apCont) {
        if (abExcludeManagerControlled && (apCont->GetManagerControlledBit() || apCont->IsNiControllerManager()))
            bvalid = CheckTimeControllers(apCont->GetNext(), abExcludeManagerControlled);
        else
            bvalid = true;
    }
    return bvalid;
}

}  // namespace

bool TESObjectREFR::HasTimeControllers(NiAVObject *ap3D, bool abExcludeManagerControlled) {
    bool bretval = false;
    if (ap3D) {
        if (CheckTimeControllers(ap3D->GetControllers(), abExcludeManagerControlled))
            bretval = true;
        else if (NiIsExactKindOf(NiBillboardNode, ap3D))
            bretval = true;

        BSGeometry *pgeom = ap3D->IsGeometry();
        if (!bretval && pgeom) {
            if (pgeom->QShaderProperty())
                bretval = CheckTimeControllers(pgeom->QShaderProperty()->GetControllers(), abExcludeManagerControlled);
            if (!bretval && pgeom->QAlphaProperty())
                bretval = CheckTimeControllers(pgeom->QAlphaProperty()->GetControllers(), abExcludeManagerControlled);
        }

        if (!bretval) {
            NiNode *pnode = ap3D->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount; ++i) {
                    if (HasTimeControllers(pnode->GetAt(i), false)) {
                        bretval = true;
                        break;
                    }
                }
            }
        }
    }
    return bretval;
}

void TESObjectREFR::AttachEmbeddedWeapons(NiAVObject *apRef3D) {
    if (IsActor() && apRef3D && MakeInventoryChanges()) {
        QInventoryList()->ForEach([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            if (arItem.QObject()->GetFormType() == WEAP_ID) {
                TESObjectWEAP *pweap = static_cast<TESObjectWEAP *>(arItem.QObject());
                if (pweap->IsEmbeddedWeapon() && pweap->QEmbeddedWeaponMod())
                    AttachEmbeddedWeapon(pweap, apRef3D);
            }
            return BSContainer::Continue;
        });
    }
}

// The number behind the '|' in the name of a node.
static const char *GetNodeSuffix(const char *apNodeName) {
    const char *psuffix = strrchr(apNodeName, '|');
    if (psuffix) {
        ++psuffix;
        if (!BSstrempty(psuffix) && !psuffix[1]) {
            char *pend = nullptr;
            BSstrtoul(psuffix, &pend, 10);
            if (!pend || *pend)
                psuffix = nullptr;
        }
    }
    return psuffix;
}

void TESObjectREFR::AttachEmbeddedWeapon(TESObjectWEAP *apWeapon, NiAVObject *apRef3D) {
    if (IsActor()) {
        BGSBodyPartData *ppartdata = static_cast<TESNPC *>(GetObjectReference())->GetFormRace()->GetBodyPartData();
        if (ppartdata && apWeapon && apWeapon->QEmbeddedWeaponMod() && apRef3D) {
            BGSBodyPart *ppart = ppartdata->GetBodyPart(apWeapon->GetEquipSlot(nullptr));
            BSFadeNode *pfn = apRef3D->QTopFadeNode() ? apRef3D->IsFadeNode() : nullptr;
            if (pfn) {
                BGSMod::Attachment::Mod &rmod = *apWeapon->QEmbeddedWeaponMod();
                const char *psuffix = ppart ? GetNodeSuffix(ppart->GetNodeName()) : nullptr;
                if (!BGSObjectInstanceExtra::AlreadyAttached(*pfn, rmod, psuffix))
                    rmod.TryAttach3DRecurse(pfn, psuffix, nullptr);
            }
        }
    }
}

void TESObjectREFR::DetachEmbeddedWeapon(TESObjectWEAP *apWeapon, NiAVObject *apRef3D) {
    if (IsActor()) {
        BGSBodyPartData *ppartdata = static_cast<TESNPC *>(GetObjectReference())->GetFormRace()->GetBodyPartData();
        if (ppartdata && apWeapon && apWeapon->QEmbeddedWeaponMod() && apRef3D) {
            const char *psuffix;
            BGSBodyPart *ppart = ppartdata->GetBodyPart(apWeapon->GetEquipSlot(nullptr));
            unsigned char ucattachmentIndex;
            if (ppart && (psuffix = GetNodeSuffix(ppart->GetNodeName())) != nullptr)
                ucattachmentIndex = static_cast<unsigned char>(atoi(psuffix));
            else
                ucattachmentIndex = 0xFF;

            apRef3D->IsNode()->ForEachChild([&](NiAVObject *apObject) -> BSContainer::ForEachResult {
                BSContainer::ForEachResult eresult = BSContainer::Continue;
                if (apObject && apObject->IsGeometry()) {
                    const BSConnectPoint::ChildOrigin *pchildOrigin = BSConnectPoint::ChildOrigin::Find(apObject);
                    if (pchildOrigin && pchildOrigin->QID() != 0 &&
                        (ucattachmentIndex == 0xFF || pchildOrigin->QIndex() == ucattachmentIndex)) {
                        const BGSMod::Attachment::Mod *psourceMod = BGSObjectInstanceExtra::GetModFromID(pchildOrigin->QID());
                        if (psourceMod == apWeapon->QEmbeddedWeaponMod()) {
                            TaskQueueInterface::GetInstance()->QueueBiped3DDetach(GetHandle(), apObject, true);
                            apRef3D->SetWorldBoundChange(false);
                            eresult = BSContainer::Stop;
                        }
                    }
                }
                return eresult;
            });
        }
    }
}

void TESObjectREFR::CollectAllKeywords(BSScrapArray<const BGSKeyword *> &arOutKeywordA, const TBO_InstanceData *apData) const {
    auto collectorfunc = [&arOutKeywordA](const BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
        if (apKeyword)
            AddUnique(arOutKeywordA, apKeyword);
        return BSContainer::Continue;
    };

    const TBO_InstanceData *pdata = apData ? apData : GetInstanceData();
    BGSKeywordForm *pbasekeywords = pdata ? pdata->GetKeywordData() : nullptr;
    if (!pbasekeywords)
        pbasekeywords = BGSKeywordForm::GetFormAsKeywordForm(GetObjectReference());
    if (pbasekeywords)
        pbasekeywords->ForEachKeyword(collectorfunc);

    ExtraAliasInstanceArray *pextra = static_cast<ExtraAliasInstanceArray *>(QExtra().GetExtraData(EXTRA_ALIAS_INSTANCE_ARRAY));
    if (pextra) {
        unsigned int uicount = pextra->QAliasArray().QSize();
        for (unsigned int i = 0; i < uicount; ++i) {
            const BGSRefAlias *palias = pextra->QAliasArray().GetAt(i).pAlias;
            if (palias)
                palias->ForEachKeyword(collectorfunc);
        }
    }

    QExtra().ApplyKeywordOverrides(arOutKeywordA);
}

const BGSKeyword *TESObjectREFR::CheckKeywordAttraction(const TESObjectREFR &arCheckRef) const {
    const BGSKeyword *pattractKeyword = nullptr;
    if (CheckInGameFormFlags(32) && arCheckRef.CheckInGameFormFlags(32)) {
        BSScrapArray<const BGSKeyword *> keywordA;
        CollectAllKeywords(keywordA, nullptr);
        keywordA.ForEach([&](const BGSKeyword *apKey) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            if (apKey && apKey->CheckInGameFormFlags(32) && !QExtra().QAttractionKeywordIgnored(apKey) && arCheckRef.HasKeyword(apKey, nullptr)) {
                eresult = BSContainer::Stop;
                pattractKeyword = apKey;
            }
            return eresult;
        });
    }
    return pattractKeyword;
}

namespace {

bool DoAttachedModsHavePhysics(NiAVObject &arRoot) {
    return DoAttachedModsHavePhysicsRec(arRoot, false);
}

}  // namespace

bool TESObjectREFR::CheckAndAddHavokChangeFlag(NiAVObject *) {
    return false;
}

bool TESObjectREFR::RemoveAddonNodes(NiNode *apNode) {
    if (!apNode)
        return false;

    bool baddonRemoved = false;
    if (NiIsKindOf(BSValueNode, apNode)) {
        bhkWorld::RemoveObjects(apNode, true, true);

        BGSAddonNode *paddonNode = TESDataHandler::QInstance().GetAddonNode(static_cast<BSValueNode *>(apNode)->QValue());
        if (paddonNode) {
            if (paddonNode->GetLight()) {
                BSVisit::TraverseScenegraphAVObjects(apNode, [](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                    if (apObj) {
                        NiLight *ptestLight = apObj->IsLight();
                        if (ptestLight)
                            BSShaderManager::GetShadowSceneNode(0)->RemoveLight(ptestLight);
                    }
                    return BSVisit::Continue;
                });
            }
            if (paddonNode->GetModelLength() && apNode->GetChildCount()) {
                TaskQueueInterface::GetInstance()->QueueNodeRemoveAllChildren(apNode);
                baddonRemoved = true;
            }
        }
    }

    for (unsigned int n = 0; n < apNode->GetArrayCount(); ++n) {
        NiAVObject *pobj = apNode->GetAt(n);
        if (pobj) {
            NiNode *pnode = pobj->IsNode();
            if (pnode)
                RemoveAddonNodes(pnode);
        }
    }
    return baddonRemoved;
}

CullAddonsFunctor::CullAddonsFunctor(bool abCull) : bCull(abCull) {}

BSVisit::BSVisitControl CullAddonsFunctor::operator()(NiNode *apNode) {
    if (apNode && NiIsKindOf(BSValueNode, apNode)) {
        apNode->SetAppCulled(bCull);
        return BSVisit::SkipChildren;
    }
    return BSVisit::Continue;
}

void TESObjectREFR::CullAddonNodes(NiNode *apNode, bool abCull) {
    CullAddonsFunctor cullAddons(abCull);
    BSVisit::TraverseScenegraphNodes(apNode, cullAddons);
}

// The lights of addons that are off until something switches them on, such as an effect.
void TESObjectREFR::ShowDefaultOffAddonLights(NiNode *apNode, bool abShow, bool abForceShadowsOff) {
    if (apNode) {
        if (NiIsKindOf(BSValueNode, apNode)) {
            BGSAddonNode *paddonNode = TESDataHandler::QInstance().GetAddonNode(static_cast<BSValueNode *>(apNode)->QValue());
            if (paddonNode) {
                TESObjectLIGH *plightForm = paddonNode->GetLight();
                if (plightForm && plightForm->GetOffByDefault() && !plightForm->GetModelLength()) {
                    NiLight *ptestLight = nullptr;
                    if (abShow) {
                        BSVisit::TraverseScenegraphAVObjects(apNode, [&ptestLight](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                            ptestLight = apObj ? apObj->IsLight() : nullptr;
                            return ptestLight ? BSVisit::Stop : BSVisit::Continue;
                        });
                        if (!ptestLight) {
                            plightForm->GenDynamic(nullptr, apNode, true, true, false, nullptr, 0.0f, abForceShadowsOff);
                            BSVisit::TraverseScenegraphAVObjects(apNode, [](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                                apObj->SetAppCulled(false);
                                return BSVisit::Continue;
                            });
                        }
                    } else {
                        BSVisit::TraverseScenegraphAVObjects(apNode, [&ptestLight](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                            ptestLight = apObj ? apObj->IsLight() : nullptr;
                            return ptestLight ? BSVisit::Stop : BSVisit::Continue;
                        });
                        if (ptestLight) {
                            ShadowSceneNode *pnode = BSShaderManager::GetShadowSceneNode(0);
                            if (pnode)
                                pnode->RemoveLight(ptestLight);
                            TaskQueueInterface::GetInstance()->QueueNodeDetach(ptestLight);
                        }
                        BSVisit::TraverseScenegraphNodes(apNode, [](NiNode *apUnderNode) -> BSVisit::BSVisitControl {
                            apUnderNode->SetAppCulled(true);
                            return BSVisit::Continue;
                        });
                    }
                }
            }
        }

        for (unsigned int n = 0; n < apNode->GetArrayCount(); ++n) {
            NiAVObject *pobj = apNode->GetAt(n);
            if (pobj) {
                NiNode *pnode = pobj->IsNode();
                if (pnode)
                    ShowDefaultOffAddonLights(pnode, abShow, abForceShadowsOff);
            }
        }
    }
}

namespace RefrAudioUtils {

RefrLoopingSoundEntry::RefrLoopingSoundEntry(const BGSSoundDescriptorForm *apSound, float aMaxDistSq, bool aActive) : pSound(apSound),
                                             MaxDistSq(aMaxDistSq), Active(aActive) {}

}  // namespace RefrAudioUtils

void TESObjectREFR::ReleasePhantom() {}

void TESObjectREFR::SetIgnoredBySandbox(bool abVal) {
    spExtraList->SetIgnoredBySandbox(abVal);
}

BSPointerHandle<TESObjectREFR> TESObjectREFR::GetHandle() {
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(this);
}

NiAVObject *TESObjectREFR::GetActorBone(NiAVObject *apRoot, const char *apSearch) {
    return BSUtilities::GetObjectByName(apRoot, BSFixedString(apSearch), true, true);
}

NiAVObject *TESObjectREFR::GetActorBone(NiAVObject *apRoot, BSFixedString &apSearch) {
    return BSUtilities::GetObjectByName(apRoot, apSearch, true, true);
}

AddCalcedObjectToInventoryFunctor::AddCalcedObjectToInventoryFunctor(TESObjectREFR &arRef, bool abSilent, TESForm *apLevItemSource)
    : rRef(arRef), pLevItemSource(apLevItemSource), bSilent(abSilent) {}

int TESObjectREFR::GetInventoryValue() const {
    int ivalue = 0;
    ForEachInventoryItem([&ivalue](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        ivalue += arItem.GetInventoryValue(true);
        return BSContainer::Continue;
    });
    return ivalue;
}

FindEquippedObjectFunctor::FindEquippedObjectFunctor(TESBoundObject *apObject, BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType)
    : pObject(apObject), eBodyPart(aeBodyPart), eFormType(aeFormType), Object(nullptr, nullptr) {}

BSContainer::ForEachResult FindEquippedObjectFunctor::operator()(const BGSInventoryItem &arItem) {
    if ((!pObject || arItem.QObject() == pObject) && arItem.IsEquipped(eBodyPart) &&
        (eFormType == NO_FORM || arItem.QObject()->GetFormType() == eFormType))
        Object = BGSObjectInstance(arItem.QObject(), arItem.GetInstanceData(0));
    return Object.QObject() ? BSContainer::Stop : BSContainer::Continue;
}

const BGSObjectInstance &FindEquippedObjectFunctor::QObject() const {
    return Object;
}

BGSObjectInstance TESObjectREFR::GetEquippedObject(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const {
    FindEquippedObjectFunctor findIt(nullptr, aeBodyPart, aeFormType);
    ForEachEquippedItem(findIt);
    return findIt.QObject();
}

BGSObjectInstance TESObjectREFR::GetEquippedObject(TESBoundObject *apObject) const {
    FindEquippedObjectFunctor findIt(apObject, static_cast<BIPED_OBJECT>(-1), NO_FORM);
    ForEachEquippedItem(findIt);
    return findIt.QObject();
}

BGSEquipIndex TESObjectREFR::GetEquipIndex(const BGSEquipSlot *apEquipSlot) const {
    BGSEquipIndex equipIndex = BGSEquipIndex::DEFAULT;
    if (apEquipSlot) {
        TESRace *prace = GetVisualsRace();
        equipIndex = prace ? prace->GetEquipIndex(apEquipSlot->GetBaseSlot(0)) : BGSEquipIndex::DEFAULT;
    }
    return equipIndex;
}

CompletelyRemoveWornFunctor::CompletelyRemoveWornFunctor(TESObjectREFR &arRef) : rRef(arRef) {}

void CompletelyRemoveWornFunctor::operator()(TESBoundObject *apPreviouslyWornObject, const BGSEquipSlot *apEquipSlot) {
    BGSObjectInstance object(apPreviouslyWornObject, nullptr);
    rRef.PostRemoveWornObject(object, apEquipSlot);
}

void TESObjectREFR::RemoveAllObjectsWorn() {
    if (HasInventoryChanges()) {
        CompletelyRemoveWornFunctor completelyRemoveWorn(*this);
        pInventoryList->UnequipAll(completelyRemoveWorn);
        pInventoryList->SetCachedWeightDirty();
    }
}

GetWornMaskVisitor::GetWornMaskVisitor() : uiMask(0) {}

unsigned int GetWornMaskVisitor::QMask() const {
    return uiMask;
}

BSContainer::ForEachResult GetWornMaskVisitor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject() && arItem.IsEquipped(0)) {
        switch (arItem.QObject()->GetFormType()) {
        case LIGH_ID:
        case WEAP_ID:
        case AMMO_ID:
            break;
        default:
            uiMask |= arItem.QObject()->GetFilledSlots();
            break;
        }
    }
    return BSContainer::Continue;
}

InitWornFunctor::InitWornFunctor(TESObjectREFR &arRef, const BSTSmartPointer<BipedAnim> &arspBipedAnim)
    : rRef(arRef), rspBipedAnim(arspBipedAnim), eTargetFormType(NO_FORM), eCurrentFormType(NO_FORM), pCurrentObj(nullptr), bFavorites(false),
      bOK(false) {}

InitWornFunctor::InitWornFunctor(TESObjectREFR &arRef, const BSTSmartPointer<BipedAnim> &arspBipedAnim, ENUM_FORM_ID aeFormType)
    : rRef(arRef), rspBipedAnim(arspBipedAnim), eTargetFormType(aeFormType), eCurrentFormType(NO_FORM), pCurrentObj(nullptr), bFavorites(true),
      bOK(false) {}

bool InitWornFunctor::ItemQualifies(const BGSInventoryItem &arItem) {
    bool bresult = false;
    if (bFavorites) {
        if ((eTargetFormType == NO_FORM || eTargetFormType == arItem.QObject()->GetFormType()) &&
            GetShouldAttemptVisitFavorite(arItem.QObject()) && arItem.HasExtra(EXTRA_FAVORITE))
            bresult = true;
    } else {
        if (arItem.IsEquipped(0) && (arItem.QObject()->GetFilledSlots() || arItem.QObject()->GetFormType() == LIGH_ID))
            bresult = true;
    }
    return bresult;
}

BSContainer::ForEachResult InitWornFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    BGSObjectInstance currentObject(pCurrentObj, arStack.QExtra().GetInstanceData());
    switch (eCurrentFormType) {
    case LIGH_ID:
        arStack.GetEquipSlots().ForEachEquipSlotIndex([&](BGSInventoryEquipSlotIndex aSlotIndex) -> BSContainer::ForEachResult {
            const BGSEquipSlot *pequipSlot = BGSEquipType::GetEquipSlot(currentObject, aSlotIndex.QIndex());
            BGSEquipIndex equipIndex = rRef.GetEquipIndex(pequipSlot);
            rspBipedAnim->SetBipedTorch(static_cast<TESObjectLIGH *>(currentObject.QObject()), equipIndex);
            bOK = true;

            Actor *pactor = rRef.IsActor();
            if (pactor && pactor->GetCurrentAIProcess() && pactor->GetCurrentAIProcess()->GetEquippedItem(pequipSlot) != currentObject)
                pactor->GetCurrentAIProcess()->SetEquippedItem(pactor, currentObject, pequipSlot);
            return BSContainer::Continue;
        });
        break;
    case WEAP_ID:
        arStack.GetEquipSlots().ForEachEquipSlotIndex([&](BGSInventoryEquipSlotIndex aSlotIndex) -> BSContainer::ForEachResult {
            const BGSEquipSlot *pequipSlot = BGSEquipType::GetEquipSlot(currentObject, aSlotIndex.QIndex());
            BGSEquipIndex equipIndex = rRef.GetEquipIndex(pequipSlot);
            rspBipedAnim->SetBipedWeapon(static_cast<const BGSObjectInstanceT<TESObjectWEAP> &>(currentObject), equipIndex);
            bOK = true;

            Actor *pactor = rRef.IsActor();
            if (pactor && pactor->GetCurrentAIProcess() && pactor->GetCurrentAIProcess()->GetEquippedItem(pequipSlot) != currentObject)
                pactor->GetCurrentAIProcess()->SetEquippedItem(pactor, currentObject, pequipSlot);
            return BSContainer::Continue;
        });
        break;
    case ARMO_ID:
        if (arStack.IsEquipped()) {
            TESNPC *pnpc = static_cast<TESNPC *>(rRef.GetObjectReference());
            BGSObjectInstanceT<TESObjectARMO> armor(static_cast<TESObjectARMO *>(pCurrentObj), arStack.QExtra().GetInstanceData());
            TESObjectARMO::AddToBiped(armor, pnpc->GetFormRace(), rspBipedAnim, static_cast<SEX>(*pnpc->GetFlags() & 1),
                                      armor->GetArmorAddonIndex(armor.QInstanceData()));
            bOK = true;
        }
        break;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult InitWornFunctor::operator()(const BGSInventoryItem &arItem) {
    if (ItemQualifies(arItem)) {
        bOK = false;
        pCurrentObj = arItem.QObject();
        if (pCurrentObj) {
            switch (pCurrentObj->GetFormType()) {
            case AMMO_ID:
                rspBipedAnim->SetBipedAmmo(static_cast<TESAmmo *>(pCurrentObj));
                bOK = true;
                break;
            case ARMO_ID:
            case LIGH_ID:
            case WEAP_ID:
                eCurrentFormType = pCurrentObj->GetFormType();
                arItem.ForEachStack(*this);
                break;
            }
        }
        if (!bOK)
            BSWARNING(WARN_MODELS, "Need to add support for BipedObject object name '%s' in TESNPC::InitWornObject.",
                      TESFullName::GetFullName(pCurrentObj));
    }
    return BSContainer::Continue;
}

// A weapon has to have a free place on the body.
bool InitWornFunctor::GetShouldAttemptVisitFavorite(TESBoundObject *apObj) const {
    bool bresult = true;
    if (apObj->GetFormType() == WEAP_ID) {
        if (rspBipedAnim) {
            TESObjectWEAP *pweap = static_cast<TESObjectWEAP *>(apObj);
            BIPOBJECT *pbipedObject = rspBipedAnim->GetBipObject(weaponToBipedObject[pweap->QWeaponType()]);
            if ((pbipedObject && pbipedObject->Parent.QObject()) || pweap->QWeaponType() == WEAPON_STAFF)
                bresult = false;
        }
    }
    return bresult;
}

CopyToListFunctor::CopyToListFunctor(BGSInventoryList &arTargetCopy) : bWornItems(true), rTargetCopy(arTargetCopy) {}

BSContainer::ForEachResult CopyToListFunctor::operator()(const BGSInventoryItem &arItem) {
    if (bWornItems || !arItem.IsEquipped(0))
        rTargetCopy.AddItem(arItem);
    return BSContainer::Continue;
}

unsigned int TESObjectREFR::GetInventoryObjectCount(const TESBoundObject *apObject) const {
    unsigned int uicount = 0;
    if (apObject) {
        if (HasInventoryChanges()) {
            uicount = QInventoryList()->GetCount(apObject);
        } else {
            TESContainer *pcont = HasContainer();
            if (pcont)
                uicount = pcont->GetObjectCount(apObject);
        }
    }
    return uicount;
}

void TESObjectREFR::RemoveAllOutfitItems() {
    BSScrapArray<TESBoundObject *> removeItemsA;
    ForEachInventoryItem([&](const BGSInventoryItem aeItem) -> BSContainer::ForEachResult {
        if (aeItem.HasExtra(EXTRA_OUTFIT_ITEM))
            removeItemsA.Add(aeItem.QObject());
        return BSContainer::Continue;
    }, true);
    removeItemsA.ForEach([&](TESBoundObject *apObj) -> BSContainer::ForEachResult {
        RemoveItemData data(apObj, 1, IRR_NONE, 0xFFFFFFFF, nullptr, nullptr, nullptr);
        RemoveItem(data);
        return BSContainer::Continue;
    });
}

FindEquippedObjFunctor::FindEquippedObjFunctor(TESBoundObject *apObj) : pObj(apObj), uiFoundStack(NoStack()), uiCurrentStack(0) {}

BSContainer::ForEachResult FindEquippedObjFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if (arStack.IsEquipped())
        uiFoundStack = uiCurrentStack;
    else
        ++uiCurrentStack;
    return QFound() ? BSContainer::Stop : BSContainer::Continue;
}

BSContainer::ForEachResult FindEquippedObjFunctor::operator()(const BGSInventoryItem &arItem) {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    if (arItem.QObject() == pObj) {
        arItem.ForEachStack(*this);
        eresult = BSContainer::Stop;
    }
    return eresult;
}

bool FindEquippedObjFunctor::QFound() const {
    return uiFoundStack != NoStack();
}

unsigned int FindEquippedObjFunctor::QFoundStack() const {
    return uiFoundStack;
}

unsigned int FindEquippedObjFunctor::NoStack() {
    return 0xFFFFFFFF;
}

FindFormIDFunctor::FindFormIDFunctor(unsigned int auiID, bool abSkipRefHandleCheck)
    : uiSearchForID(auiID), bSkipRefHandleCheck(abSkipRefHandleCheck), bFound(false) {}

BSContainer::ForEachResult FindFormIDFunctor::operator()(const ExtraDataList &arExtra) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(arExtra.GetOriginalReferenceHandle());
    if (spref && spref->GetFormID() == uiSearchForID)
        bFound = true;
    return bFound ? BSContainer::Stop : BSContainer::Continue;
}

BSContainer::ForEachResult FindFormIDFunctor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject()->GetFormID() == uiSearchForID)
        bFound = true;
    else if (!bSkipRefHandleCheck)
        arItem.ForEachExtraList(*this);
    return bFound ? BSContainer::Stop : BSContainer::Continue;
}

bool FindFormIDFunctor::QFound() const {
    return bFound;
}

bool TESObjectREFR::HasObjectId(unsigned int aId, bool abSkipRefHandleCheck) const {
    FindFormIDFunctor findFormID(aId, abSkipRefHandleCheck);
    ForEachInventoryItem(findFormID);
    return findFormID.QFound();
}

CountInventoryFunctor::CountInventoryFunctor(bool abOnlyCountPlayable, bool abOnlyCountEquipped)
    : pObject(nullptr), uiCount(0), bOnlyCountPlayable(abOnlyCountPlayable), bOnlyCountEquipped(abOnlyCountEquipped) {}

BSContainer::ForEachResult CountInventoryFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if ((!bOnlyCountPlayable || IsPlayable(pObject, arStack.QExtra().GetInstanceData())) && (!bOnlyCountEquipped || arStack.IsEquipped()))
        uiCount += BSMAX(1u, arStack.QCount());
    return BSContainer::Continue;
}

BSContainer::ForEachResult CountInventoryFunctor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject()->GetFormType() != LVLI_ID) {
        pObject = arItem.QObject();
        arItem.ForEachStack(*this);
        pObject = nullptr;
    }
    return BSContainer::Continue;
}

unsigned int CountInventoryFunctor::QCount() const {
    return uiCount;
}

int TESObjectREFR::GetInventoryCount(bool abPlayableCount, bool abEquippedCount) const {
    int icount = -1;
    if (HasContainer()) {
        CountInventoryFunctor countInventory(abPlayableCount, abEquippedCount);
        ForEachInventoryItem(countInventory);
        icount = countInventory.QCount();
    }
    return icount;
}

CalcContainerWeight::CalcContainerWeight(TESObjectREFR &arRef) : rRef(arRef), pCurrObj(nullptr) {}

float CalcContainerWeight::CalcItemWeight(const BGSInventoryItem &arItem) {
    pCurrObj = arItem.QObject();
    fItemWeight = 0.0f;
    arItem.ForEachStack(*this);
    return fItemWeight;
}

BSContainer::ForEachResult CalcContainerWeight::operator()(const BGSInventoryItem::Stack &arStack) {
    float fstackWeight = 0.0f;
    if (!arStack.QExtra().HasQuestObjectAlias()) {
        float fweight = BSMAX(0.0f, TESWeightForm::GetFormWeight(pCurrObj, arStack.QExtra().GetInstanceData()));
        unsigned int uinumAdjusted = 0;
        float fadjustedWeight = 0.0f;
        if (pCurrObj && arStack.QCount() > 0) {
            bool bmodifyWholeStack = false;
            fadjustedWeight = rRef.AdjustItemWeight(*pCurrObj, arStack, fweight, &bmodifyWholeStack);
            uinumAdjusted = bmodifyWholeStack ? arStack.QCount() : 1;
        }
        fstackWeight = (arStack.QCount() - uinumAdjusted) * fweight + uinumAdjusted * fadjustedWeight;
    }
    fItemWeight += fstackWeight;
    return BSContainer::Continue;
}

BSContainer::ForEachResult CalcContainerWeight::operator()(const BGSInventoryItem &arItem) {
    return InventoryWeightFunctor::operator()(arItem);
}

bool HasQuestObjectFunctor::QFound() const {
    return bFound;
}

HasAliasedObjectFunctor::HasAliasedObjectFunctor() : bFound(false) {}

BSContainer::ForEachResult HasAliasedObjectFunctor::operator()(const BGSInventoryItem &arItem) {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    if (arItem.HasExtra(EXTRA_ALIAS_INSTANCE_ARRAY)) {
        bFound = true;
        eresult = BSContainer::Stop;
    }
    return eresult;
}

bool HasAliasedObjectFunctor::QFound() const {
    return bFound;
}

bool TESObjectREFR::HasAliasedObject() const {
    HasAliasedObjectFunctor hasAliasedObject;
    ForEachInventoryItem(hasAliasedObject, true);
    return hasAliasedObject.QFound();
}

void TESObjectREFR::RemoveQuestAlias(const BGSRefAlias *apRefAlias) {
    if (apRefAlias) {
        spExtraList->RemoveAliasFromExtraInstanceArray(apRefAlias);
        if (pInventoryList)
            pInventoryList->RemoveQuestAlias(spExtraList->GetOriginalReferenceHandle(), *apRefAlias);
    }
}

AddAliasContainerListFunctor::AddAliasContainerListFunctor(TESObjectREFR &arRef, TESQuest *apQuest, unsigned int auiAliasID)
    : rRef(arRef), pQuest(apQuest), uiAliasID(auiAliasID) {}

InventoryScoringFunctor::InventoryScoringFunctor(const TESForm *apUser)
    : pUser(apUser), BestCandidate(nullptr, nullptr), uiBestCandidateCount(0), fBestScore(-FLT_MAX) {}

BSContainer::ForEachResult InventoryScoringFunctor::operator()(const BGSInventoryItem &arItem) {
    BSTSmallArray<TBO_InstanceData *, 64> instanceDataArray;
    arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
        AddUnique(instanceDataArray, arStack.QExtra().GetInstanceData());
        return BSContainer::Continue;
    });
    return instanceDataArray.ForEach([&](TBO_InstanceData *apInstanceData) -> BSContainer::ForEachResult {
        return EvaluateObject(arItem, BGSObjectInstance(arItem.QObject(), apInstanceData));
    });
}

BSContainer::ForEachResult InventoryScoringFunctor::EvaluateObject(const BGSInventoryItem &arItem, const BGSObjectInstance &arObject) {
    if (ItemQualifies(arObject)) {
        float fcandidateScore = arObject->GetDesirability(arObject.QInstanceDataPtr().GetPtr(), pUser);
        if (fcandidateScore > fBestScore) {
            BestCandidate = arObject;
            fBestScore = fcandidateScore;
            uiBestCandidateCount = arItem.SumStackCounts();
        }
    }
    return BSContainer::Continue;
}

BGSObjectInstance InventoryScoringFunctor::QBestCandidate() const {
    return BestCandidate;
}

unsigned int InventoryScoringFunctor::QBestCandidateCount() const {
    return uiBestCandidateCount;
}

float InventoryScoringFunctor::QBestScore() const {
    return fBestScore;
}

namespace {

GetKeywordItemCountFunctor::GetKeywordItemCountFunctor(const BGSKeyword *apKeyword, ENUM_FORM_ID aeFormType, bool abEquippedOnly,
                                                       BSScrapArray<TESForm *> *apOutObjectsA)
    : pOutObjectsA(apOutObjectsA), pBaseKeywords(nullptr), pKeyword(apKeyword), pCurrObject(nullptr), uiCount(0), eFormType(aeFormType),
      bEquippedOnly(abEquippedOnly) {}

BSContainer::ForEachResult GetKeywordItemCountFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if ((!bEquippedOnly || arStack.IsEquipped()) && arStack.HasKeyword(pKeyword, pBaseKeywords)) {
        uiCount += arStack.QCount();
        if (pOutObjectsA)
            AddUnique(*pOutObjectsA, pCurrObject);
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult GetKeywordItemCountFunctor::operator()(const BGSInventoryItem &arItem) {
    pBaseKeywords = arItem.QObject() ? BGSKeywordForm::GetFormAsKeywordForm(arItem.QObject()) : nullptr;
    if (eFormType == NO_FORM || (arItem.QObject() && arItem.QObject()->GetFormType() == eFormType)) {
        pCurrObject = arItem.QObject();
        arItem.ForEachStack(*this);
    }
    return BSContainer::Continue;
}

unsigned int GetKeywordItemCountFunctor::QCount() const {
    return uiCount;
}

}  // namespace

unsigned int TESObjectREFR::GetKeywordItemCount(const BGSKeyword *apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly,
                                                BSScrapArray<TESForm *> *apOutObjects) const {
    GetKeywordItemCountFunctor func(apKeyword, aeFilterType, abEquippedOnly, apOutObjects);
    ForEachInventoryItem(func);
    return func.QCount();
}

void TESObjectREFR::GetComponentItems(BGSComponent *apComponent, BSScrapArray<TESForm *> &arOutObjects) const {
    ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        TESObjectMISC *pmisc = arItem.QObject() && arItem.QObject()->GetFormType() == MISC_ID ? static_cast<TESObjectMISC *>(arItem.QObject()) : nullptr;
        if (pmisc && BGSTypedFormValuePair::GetFormValue(pmisc->QComponentData(), apComponent))
            AddUnique(arOutObjects, static_cast<TESForm *>(arItem.QObject()));
        return BSContainer::Continue;
    });
}

bool TESObjectREFR::GetItemCount(unsigned int &arRetVal, TESForm *apItem, bool abCountComponents) {
    bool bresult = true;
    if (apItem) {
        if (apItem->GetFormType() == KYWD_ID) {
            arRetVal = GetKeywordItemCount(static_cast<BGSKeyword *>(apItem), NO_FORM, false, nullptr);
        } else if (apItem->GetFormType() == CMPO_ID) {
            arRetVal = GetComponentItemCount(static_cast<BGSComponent *>(apItem), abCountComponents);
        } else if (apItem->IsBoundObject()) {
            arRetVal = GetInventoryObjectCount(static_cast<TESBoundObject *>(apItem));
        } else if (apItem->GetFormType() == FLST_ID) {
            unsigned int uicount = 0;
            static_cast<BGSListForm *>(apItem)->ForEachInList([&](TESForm *apForm) -> BSContainer::ForEachResult {
                if (apForm->GetFormType() == KYWD_ID)
                    uicount += GetKeywordItemCount(static_cast<BGSKeyword *>(apForm), NO_FORM, false, nullptr);
                else if (apForm->GetFormType() == CMPO_ID)
                    uicount += GetComponentItemCount(static_cast<BGSComponent *>(apForm), abCountComponents);
                else if (apForm->IsBoundObject())
                    uicount += GetInventoryObjectCount(static_cast<TESBoundObject *>(apForm));
                return BSContainer::Continue;
            });
            arRetVal += uicount;
        } else if (apItem->IsReference()) {
            arRetVal = static_cast<TESObjectREFR *>(apItem)->QExtra().GetContainerReferenceHandle() == GetHandle() ? 1 : 0;
        } else {
            bresult = false;
        }
    } else {
        unsigned int uicount = 0;
        ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            if (HasInventoryChanges() || arItem.QObject()->GetFormType() != LVLI_ID)
                uicount += arItem.SumStackCounts();
            return BSContainer::Continue;
        });
        arRetVal = uicount;
    }
    return bresult;
}

unsigned int TESObjectREFR::GetComponentItemCount(BGSComponent *apComponent, bool abCountComponents) const {
    unsigned int uicount = 0;
    ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        TESObjectMISC *pmisc = arItem.QObject() && arItem.QObject()->GetFormType() == MISC_ID ? static_cast<TESObjectMISC *>(arItem.QObject()) : nullptr;
        if (pmisc) {
            unsigned int inumcomponents = BGSTypedFormValuePair::GetFormValue(pmisc->QComponentData(), apComponent);
            unsigned int imult = abCountComponents ? inumcomponents : BSMIN(inumcomponents, 1u);
            uicount += arItem.SumStackCounts() * imult;
        }
        return BSContainer::Continue;
    });
    return uicount;
}

float TESObjectREFR::GetPrimitiveAlpha() const {
    float falpha = 0.0f;
    if (GetObjectReference() == pBoundMarker)
        falpha = fPrimitiveAlphaMultibound.Float();
    else if (GetObjectReference() == pPlaneMarker)
        falpha = fPrimitiveAlphaOcclusion.Float();
    else if (GetObjectReference() == pPortalMarker)
        falpha = fPrimitiveAlphaPortal.Float();
    else if (GetObjectReference() == pRoomMarker)
        falpha = fPrimitiveAlphaRoom.Float();
    else if (GetObjectReference() == pCollisionMarker)
        falpha = fPrimitiveAlphaCollision.Float();
    else if (GetObjectReference() == pWaterCurrentZoneMarker)
        falpha = fPrimitiveAlphaCurrent.Float();
    else if (GetObjectReference() == pLightBoxMarker)
        falpha = fPrimitiveAlphaLight.Float();
    else if (GetObjectReference() == pLODClipVolume)
        falpha = fPrimitiveAlphaLODClipVolume.Float();
    else if (GetObjectReference()->GetFormType() == ACTI_ID)
        falpha = fPrimitiveAlphaActivator.Float();
    else if (GetObjectReference()->GetFormType() == ASPC_ID)
        falpha = fPrimitiveAlphaAcousticSpace.Float();
    else if (GetObjectReference()->GetFormType() == SOUN_ID)
        falpha = fPrimitiveAlphaSoundEmitter.Float();
    else if (GetObjectReference()->GetFormType() == LIGH_ID)
        falpha = fPrimitiveAlphaLight.Float();
    else if (GetObjectReference()->GetFormType() == TXST_ID)
        falpha = fPrimitiveAlphaDecalVolume.Float();

    falpha *= fPrimitiveAlphaMultiplier.Float();
    if (falpha > 1.0f)
        falpha = 1.0f;
    return falpha;
}

SettingT<INISettingCollection> bLeveledCreaturesAreMarkers("bLeveledCreaturesAreMarkers:General", true);

namespace {

// Collected objects have no reference of their own any more, so links other than those to a LOD object would be lost.
bool HasSafeLinkData(const ExtraDataList &arExtra) {
    bool bretval = true;
    if (arExtra.HasExtra(EXTRA_LINKED_REF) || arExtra.HasExtra(EXTRA_LINKED_REF_CHILDREN)) {
        BGSKeyword *plodlink = LODLinkDO.QFormT<BGSKeyword>();
        if (plodlink) {
            arExtra.ForEachLinkedRef([&](BGSKeyword *apKey, TESObjectREFR *) -> BSContainer::ForEachResult {
                bretval = apKey == plodlink;
                return bretval ? BSContainer::Continue : BSContainer::Stop;
            });

            if (bretval) {
                ExtraLinkedRefChildren *plinkchildextra = static_cast<ExtraLinkedRefChildren *>(arExtra.GetExtraData(EXTRA_LINKED_REF_CHILDREN));
                if (plinkchildextra) {
                    for (const ExtraLinkedRefChildren::LinkedRefChild &child : plinkchildextra->LinkedChildrenA) {
                        if (child.pKeyword != plodlink) {
                            bretval = false;
                            break;
                        }
                    }
                }
            }
        } else {
            bretval = false;
        }
    }
    return bretval;
}

}  // namespace

bool TESObjectREFR::CanCollectObject() const {
    bool bcollectable = false;
    switch (GetObjectReference()->GetFormType()) {
    case STAT_ID:
    case SCOL_ID:
        if (Get3D() && !GetInitiallyDisabled() && !HasAnimationGraphManager() && !IsSkyStaticRef() && !IsMarker()) {
            bcollectable = !QFormRetainsID() && !GetObjectReference()->QFormRetainsID();
            bcollectable = bcollectable && !QExtra().GetExtraData(EXTRA_OCCLUSION_SHAPE);
            bcollectable = bcollectable && !QExtra().HasExtra(EXTRA_LOCATIONREFTYPE) && !GetBaseLocationRefType();
            bcollectable = bcollectable && HasSafeLinkData(QExtra());
            bcollectable = bcollectable && !QExtra().HasExtra(EXTRA_ENABLESTATEPARENT);
            bcollectable = bcollectable && !QExtra().HasExtra(EXTRA_ATTACH_REF) && !QExtra().HasExtra(EXTRA_ATTACH_REF_CHILDREN);
            bcollectable = bcollectable && !QExtra().HasExtra(EXTRA_EMITTANCE_SOURCE);
            bcollectable = bcollectable && !BGSDestructibleObjectForm::IsDestructible(GetObjectReference());
            bcollectable = bcollectable && !(Workshop::HasRecipe(*this) && Workshop::FindNearestValidWorkshop(*this));
            bcollectable = bcollectable && !TESHavokUtilities::Should3DRagDoll(this, Get3D());

            if (bcollectable) {
                bool bfoundtrishape = false;
                BSVisit::TraverseScenegraphAVObjects(Get3D(), [&](NiAVObject *ap3D) -> BSVisit::BSVisitControl {
                    bcollectable = bcollectable && !ap3D->IsParticlesGeom();
                    bcollectable = bcollectable && !ap3D->IsSwitchNode();
                    bcollectable = bcollectable && !NiIsKindOf(NiBillboardNode, ap3D);
                    bcollectable = bcollectable && !ap3D->GetControllers();

                    BSGeometry *pgeom = ap3D->IsTriShape();
                    if (bcollectable && pgeom) {
                        bfoundtrishape |= true;
                        if (pgeom->QShaderProperty())
                            bcollectable = !CheckTimeControllers(pgeom->QShaderProperty()->GetControllers(), false);
                        if (bcollectable && pgeom->QAlphaProperty())
                            bcollectable = !CheckTimeControllers(pgeom->QAlphaProperty()->GetControllers(), false);
                    }
                    bfoundtrishape = bfoundtrishape || ap3D->IsTriShape();
                    return bcollectable ? BSVisit::Continue : BSVisit::Stop;
                });
                bcollectable = bcollectable && bfoundtrishape;
            }
        }
        break;
    }
    return bcollectable;
}

unsigned int TESObjectREFR::GetGoldAmount() const {
    unsigned int uiamount = 0;
    ForEachInventoryItem([&uiamount](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        if (TESContainer::IsGold(arItem.QObject())) {
            uiamount = arItem.SumStackCounts();
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    });
    return uiamount;
}

void TESObjectREFR::DisableInputForPlayer(const char *astrDisableReason, unsigned int auiDisableFlags) {
    BSTSmartPointer<BSInputEnableLayer> penableLayer;
    spExtraList->GetInputEnableLayer(penableLayer);
    if (!penableLayer) {
        BSInputEnableManager::QInstance().AllocateNewLayer(penableLayer, [&](BSFixedString &arsStringOut) {
            BSStaticStringT<256> buffer;
            buffer.SPrintF("%s on %s (%08X)", astrDisableReason, GetFormEditorID(), GetFormID());
            arsStringOut << buffer;
        });
        if (penableLayer) {
            AddChange(0x80000000);
            spExtraList->SetInputEnableLayer(penableLayer);
        }
    }
    if (penableLayer)
        penableLayer->EnableUserEvent(auiDisableFlags, false, UserEvents::SENDER_GAMEPLAY);
}

void TESObjectREFR::ReenableInputForPlayer() {
    BSTSmartPointer<BSInputEnableLayer> penableLayer;
    spExtraList->GetInputEnableLayer(penableLayer);
    if (penableLayer) {
        AddChange(0x80000000);
        spExtraList->SetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer>());
    }
}
