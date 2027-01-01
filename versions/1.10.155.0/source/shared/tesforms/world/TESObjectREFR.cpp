#include <float.h>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsutilities.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr.local.h"

namespace { bool DoAttachedModsHavePhysicsRec(NiAVObject &, bool); }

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

LOADED_REF_DATA::LOADED_REF_DATA() {
    m_spData3D = 0;
    pCurrentWaterType = 0;
    iFlags = 0;
    iUnderwaterCount = 0;
    fRelevantWaterHeight = -FLT_MAX;
    fCachedRadius = -1.0f;
}

FindTextDataFunctor::FindTextDataFunctor(TESObjectREFR &arExtraRef) : rExtraRef(arExtraRef), pExtraTextDisplayData(0),
                                         eResult(BSContainer::Continue) {}

ExtraTextDisplayData *FindTextDataFunctor::QExtra() const {
    return pExtraTextDisplayData;
}

namespace {

ColObjSaveLoad::ColObjSaveLoad(bhkNPCollisionObject &arColObj) : LinVel(NiPoint3::ZERO), AngVel(NiPoint3::ZERO), pColObj(&arColObj),
                               ActiveBody(false), RestoreSetLocal(false), PrevSetLocal(false), ForceNoSync(false) {}

ClearOriginalReferenceFunctor::ClearOriginalReferenceFunctor() {}

}  // namespace

bool TESObjectREFR::GetTargeted() {
    return (GetFormFlags() & 0x40000) ? true : false;
}

namespace {

bool DoAttachedModsHavePhysics(NiAVObject &arRoot) {
    return DoAttachedModsHavePhysicsRec(arRoot, false);
}

}  // namespace

bool TESObjectREFR::CheckAndAddHavokChangeFlag(NiAVObject *apAVObject) {
    return false;
}

CullAddonsFunctor::CullAddonsFunctor(bool abCull) : bCull(abCull) {}

namespace RefrAudioUtils {

RefrLoopingSoundEntry::RefrLoopingSoundEntry(const BGSSoundDescriptorForm *apSound, float aMaxDistSq, bool aActive) : pSound(apSound),
                                             MaxDistSq(aMaxDistSq), Active(aActive) {}

}  // namespace RefrAudioUtils

void TESObjectREFR::ReleasePhantom() {}

void TESObjectREFR::SetIgnoredBySandbox(bool abVal) {
    spExtraList->SetIgnoredBySandbox(abVal);
}

NiAVObject *TESObjectREFR::GetActorBone(NiAVObject *apRoot, BSFixedString &apSearch) {
    return BSUtilities::GetObjectByName(apRoot, apSearch, true, true);
}

AddCalcedObjectToInventoryFunctor::AddCalcedObjectToInventoryFunctor(TESObjectREFR &arRef, bool abSilent, TESForm *apLevItemSource) :
                                                                     rRef(arRef), pLevItemSource(apLevItemSource), bSilent(abSilent) {}

const BGSObjectInstance &FindEquippedObjectFunctor::QObject() const {
    return Object;
}

CompletelyRemoveWornFunctor::CompletelyRemoveWornFunctor(TESObjectREFR &arRef) : rRef(arRef) {}

GetWornMaskVisitor::GetWornMaskVisitor() : uiMask(0) {}

unsigned int GetWornMaskVisitor::QMask() const {
    return uiMask;
}

InitWornFunctor::InitWornFunctor(TESObjectREFR &arRef, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &arspBipedAnim) :
                                 rRef(arRef), rspBipedAnim(arspBipedAnim), eTargetFormType(NO_FORM), eCurrentFormType(NO_FORM),
                                 pCurrentObj(0), bFavorites(false), bOK(false) {}

InitWornFunctor::InitWornFunctor(TESObjectREFR &arRef, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &arspBipedAnim,
                                 ENUM_FORM_ID aeFormType) : rRef(arRef), rspBipedAnim(arspBipedAnim), eTargetFormType(aeFormType),
                                 eCurrentFormType(NO_FORM), pCurrentObj(0), bFavorites(true), bOK(false) {}

CopyToListFunctor::CopyToListFunctor(BGSInventoryList &arTargetCopy) : bWornItems(true), rTargetCopy(arTargetCopy) {}

FindEquippedObjFunctor::FindEquippedObjFunctor(TESBoundObject *apObj) : pObj(apObj), uiFoundStack(0xFFFFFFFF), uiCurrentStack(0) {}

bool FindEquippedObjFunctor::QFound() const {
    return uiFoundStack != 0xFFFFFFFF;
}

unsigned int FindEquippedObjFunctor::QFoundStack() const {
    return uiFoundStack;
}

FindFormIDFunctor::FindFormIDFunctor(unsigned int auiID, bool abSkipRefHandleCheck) : uiSearchForID(auiID),
                                     bSkipRefHandleCheck(abSkipRefHandleCheck), bFound(false) {}

bool FindFormIDFunctor::QFound() const {
    return bFound;
}

CountInventoryFunctor::CountInventoryFunctor(bool abOnlyCountPlayable, bool abOnlyCountEquipped) : pObject(0), uiCount(0),
                                             bOnlyCountPlayable(abOnlyCountPlayable), bOnlyCountEquipped(abOnlyCountEquipped) {}

unsigned int CountInventoryFunctor::QCount() const {
    return uiCount;
}

CalcContainerWeight::CalcContainerWeight(TESObjectREFR &arRef) : rRef(arRef), pCurrObj(0) {}

bool HasQuestObjectFunctor::QFound() const {
    return bFound;
}

HasAliasedObjectFunctor::HasAliasedObjectFunctor() : bFound(false) {}

bool HasAliasedObjectFunctor::QFound() const {
    return bFound;
}

AddAliasContainerListFunctor::AddAliasContainerListFunctor(TESObjectREFR &arRef, TESQuest *apQuest, unsigned int auiAliasID) : rRef(arRef),
                                                           pQuest(apQuest), uiAliasID(auiAliasID) {}

unsigned int InventoryScoringFunctor::QBestCandidateCount() const {
    return uiBestCandidateCount;
}

float InventoryScoringFunctor::QBestScore() const {
    return fBestScore;
}

namespace {

GetKeywordItemCountFunctor::GetKeywordItemCountFunctor(const BGSKeyword *apKeyword, ENUM_FORM_ID aeFormType, bool abEquippedOnly,
                                                       BSScrapArray<TESForm *> *apOutObjectsA) : pOutObjectsA(apOutObjectsA),
                                                       pBaseKeywords(0), pKeyword(apKeyword), pCurrObject(0), uiCount(0),
                                                       eFormType(aeFormType), bEquippedOnly(abEquippedOnly) {}

unsigned int GetKeywordItemCountFunctor::QCount() const {
    return uiCount;
}

}  // namespace

SettingT<INISettingCollection> bLeveledCreaturesAreMarkers("bLeveledCreaturesAreMarkers:General", true);
