#include <float.h>
#include <intrin.h>
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsutilities.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/dialogue/dialogueitem.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorcause.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/extradata/teleportdata.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/bgslocationreftype.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_extradata.local.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace RadioManager { float QInvalidStation(); }
DoorTeleportData *GetLinkedTeleportData(DoorTeleportData *);
extern TESObjectSTAT *pBoundMarker;
extern TESObjectSTAT *pRoomMarker;
namespace BGSAnimSoundStateManager {
void StartSavedSound(TESObjectREFR &arRef, const BSFixedString &arKey, const BSFixedString &arNodeName, unsigned int auiDescriptorID);
}
namespace BGSAudio {
bool KeywordListToSoundData(const BSScrapArray<const BGSKeyword *> &arKeywordA, const BGSSoundKeywordMapping *&apOutMapping);
}

SettingT<GameSettingCollection> iCalcLevelAdjustDown("iCalcLevelAdjustDown", 1);
SettingT<GameSettingCollection> iCalcLevelAdjustUp("iCalcLevelAdjustUp", 1);

unsigned int TESObjectREFR::SetFirstFreeMarkerUsed(Actor &arActor, bool abIgnoreReservations) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(QExtra().QReadWriteLock());
    AddChange(-2147483648);
    unsigned int uiindex = GetFirstFreeMarkerIndex(&arActor, abIgnoreReservations);
    if (uiindex != -1)
        SetMarkerUsed(uiindex, arActor, true, true);
    return uiindex;
}

unsigned int TESObjectREFR::SetFirstFreeMarkerReserved(Actor *apActor, bool abIgnoreReservations) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(QExtra().QReadWriteLock());
    AddChange(-2147483648);
    unsigned int uiindex = GetFirstFreeMarkerIndex(apActor, abIgnoreReservations);
    if (uiindex != -1)
        SetMarkerReserved(uiindex, apActor, true, false);
    return uiindex;
}

bool TESObjectREFR::HasFreeMarker(bool abIgnoreReservations) {
    return (GetFirstFreeMarkerIndex(0, abIgnoreReservations) != 0xFFFFFFFF) ? true : false;
}

namespace {

CalculateFirstFreeMarkerFunctor::CalculateFirstFreeMarkerFunctor(TESObjectREFR &arFurnitureRef, const Actor *apActorC,
                                                                 ExtraReservedMarkers *apReservedMarkerExtraData) : pActorC(apActorC),
                                                                 rFurRef(arFurnitureRef), uiMarkerid(0xFFFFFFFF),
                                                                 pReservedMarkerExtraData(apReservedMarkerExtraData) {}

unsigned int CalculateFirstFreeMarkerFunctor::QFoundMarker() const {
    return uiMarkerid;
}

CheckFurnitureInteractingStateFunctor::CheckFurnitureInteractingStateFunctor(TESObjectREFR &arFurnitureRef) : rFurRef(arFurnitureRef),
                                                                             AllActorsReadyAndMarkersFull(true) {}

bool CheckFurnitureInteractingStateFunctor::QAllActorsReadyAndMarkersFull() const {
    return AllActorsReadyAndMarkersFull;
}

}  // namespace

bool TESObjectREFR::HasUsersOtherThan(Actor *apOtherThanThis, bool abIgnoreReservations) const {
    bool bresult = false;

    if (GetObjectReference() && (GetObjectReference()->GetFormType() == FURN_ID || GetObjectReference()->GetFormType() == TERM_ID)) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(QExtra().QReadWriteLock());
        TESFurniture *pfurniture = static_cast<TESFurniture *>(GetObjectReference());
        ExtraReservedMarkers *preserved = abIgnoreReservations ? nullptr : static_cast<ExtraReservedMarkers *>(QExtra().GetExtraData(EXTRA_RESERVEDMARKERS));

        auto functor = [&](unsigned int aiIndex) -> const BSContainer::ForEachResult {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spuser(GetMarkerUser(aiIndex, true));
            if (spuser && spuser != apOtherThanThis) {
                bresult = true;
                eresult = BSContainer::Stop;
            } else if (preserved) {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spreserver(preserved->GetMarkerReserver(aiIndex));
                if (spreserver && spreserver != apOtherThanThis) {
                    bresult = true;
                    eresult = BSContainer::Stop;
                }
            }
            return eresult;
        };
        pfurniture->ForEachEnabledMarkerIndex(functor);
    }
    return bresult;
}

bool TESObjectREFR::IsFurniture() const {
    return data.pObjectReference && (data.pObjectReference->GetFormTypeAsChar() == 42 || data.pObjectReference->GetFormTypeAsChar() == 55);
}

float TESObjectREFR::GetCurrentCharge() const {
    float fretval = spExtraList->GetCurrentCharge();
    if (fretval == -1.0f)
        fretval = TESEnchantableForm::GetFormBaseCharge(data.pObjectReference, spExtraList.GetPtr());
    return fretval;
}

float TESObjectREFR::GetRadioStation() const {
    ExtraRadioData *pExtraData = static_cast<ExtraRadioData *>(spExtraList->GetExtraData(EXTRA_RADIO_DATA));
    if (pExtraData)
        return pExtraData->Data.fRadioStation;
    return -1.0f;
}

float TESObjectREFR::GetRadioMinWeakSignalDistance() const {
    ExtraRadioData *pExtraData = static_cast<ExtraRadioData *>(spExtraList->GetExtraData(EXTRA_RADIO_DATA));
    if (pExtraData)
        return pExtraData->Data.fMinWeakSignalRange;
    return -1.0f;
}

float TESObjectREFR::GetRadioMaxWeakSignalDistance() const {
    ExtraRadioData *pExtraData = static_cast<ExtraRadioData *>(spExtraList->GetExtraData(EXTRA_RADIO_DATA));
    if (pExtraData)
        return pExtraData->Data.fMaxWeakSignalRange;
    return -1.0f;
}

bool TESObjectREFR::GetBaseReceiverData(TESObjectACTIDefs::RadioReceiverData &arOutData) const {
    TESBoundObject *pbaseObj = GetObjectReference();
    bool bResult = pbaseObj && pbaseObj->GetFormTypeAsChar() == ACTI_ID && static_cast<TESObjectACTI *>(pbaseObj)->QIsRadio();
    if (bResult) {
        static_cast<TESObjectACTI *>(pbaseObj)->QReceiverData(arOutData);
        return true;
    }
    return false;
}

float TESObjectREFR::GetReceiverFrequency() {
    float fInvalidStation = RadioManager::QInvalidStation();
    TESObjectACTIDefs::RadioReceiverData kRadioReceiverData;
    if (GetCurrentReceiverData(kRadioReceiverData))
        return kRadioReceiverData.fFrequency;
    return fInvalidStation;
}

float TESObjectREFR::GetReceiverVolume() {
    TESObjectACTIDefs::RadioReceiverData kRadioReceiverData;
    if (GetCurrentReceiverData(kRadioReceiverData))
        return kRadioReceiverData.fVolume;
    return 0.0f;
}

void TESObjectREFR::StartSavedAnimSounds() {
    ExtraAnimSounds *pextra = static_cast<ExtraAnimSounds *>(QExtra().GetExtraData(EXTRA_ANIM_SOUNDS));
    if (pextra) {
        pextra->SoundsMap.ForEach([this](const BSFixedString &aKey, const BSTSmartPointer<ExtraAnimSounds::SoundData> &aspData) -> BSContainer::ForEachResult {
            BGSAnimSoundStateManager::StartSavedSound(*this, aKey, aspData->NodeName, aspData->DescriptorID);
            return BSContainer::Continue;
        });
    }
}

namespace {

// Looks up the sounds for the keywords of a weapon that lies in the world, and keeps them with the reference.
ExtraRefWeaponSounds *SetupWeaponSounds(TESObjectREFR &arRef) {
    ExtraRefWeaponSounds *pextra = nullptr;
    const BGSSoundKeywordMapping *pmapping = nullptr;
    if (arRef.GetObjectReference() && arRef.GetObjectReference()->GetFormType() == WEAP_ID) {
        TESObjectWEAP *pweapon = static_cast<TESObjectWEAP *>(arRef.GetObjectReference());
        const TESObjectWEAP::InstanceData *pinstance = static_cast<const TESObjectWEAP::InstanceData *>(arRef.QExtra().GetInstanceData());
        BSScrapArray<const BGSKeyword *> soundKeywords;
        pweapon->CollectSoundKeywords(soundKeywords, pinstance);
        if (BGSAudio::KeywordListToSoundData(soundKeywords, pmapping)) {
            pextra = static_cast<ExtraRefWeaponSounds *>(arRef.QExtra().GetExtraData(EXTRA_REF_WEAPON_SOUNDS));
            if (!pextra) {
                pextra = new ExtraRefWeaponSounds(*pmapping);
                arRef.QExtra().AddExtra(pextra);
            } else {
                pextra->pMapping = pmapping;
            }
        } else {
            arRef.QExtra().RemoveExtra(EXTRA_REF_WEAPON_SOUNDS);
        }
    }
    return pextra;
}

}  // namespace

float TESObjectREFR::GetItemHealthPercent() const {
    return spExtraList->GetHealthPerc();
}

void TESObjectREFR::SetHealth(float afVal) {
    spExtraList->SetHealth(data.pObjectReference, afVal);
}

int TESObjectREFR::GetValue() const {
    return TESValueForm::GetFormValue(data.pObjectReference, spExtraList->GetInstanceData());
}

float TESObjectREFR::GetActorWidthOrRefDiameter() const {
    return GetRadius() * 2.0f;
}

float TESObjectREFR::GetActorHeightOrRefBound() const {
    return GetModelBoundHeight();
}

float TESObjectREFR::GetFOV() const {
    TESBoundObject *object = data.pObjectReference;
    float fVal = 0.0f;
    if (object->GetFormTypeAsChar() == LIGH_ID) {
        fVal = static_cast<TESObjectLIGH *>(object)->GetFOV();
        fVal += spExtraList->GetLightFOV();
    }
    return fVal;
}

void TESObjectREFR::SetFOV(float afVal) {
    float fdelta = 0.0f;
    if (GetObjectReference()->GetFormType() == LIGH_ID) {
        TESObjectLIGH *plight = static_cast<TESObjectLIGH *>(GetObjectReference());
        if (!FloatEQ(plight->GetFOV(), afVal, 0.001f))
            fdelta = afVal - plight->GetFOV();
    }
    QExtra().SetLightFOV(fdelta);
}

float TESObjectREFR::GetFade(float afFade) const {
    if (data.pObjectReference->GetFormTypeAsChar() == 34) {
        float fLightFade = spExtraList->GetLightFade();
        if (fLightFade == FLT_MAX)
            return FLT_MAX;
        return fLightFade + afFade;
    }
    return afFade;
}

void TESObjectREFR::SetFade(float afVal) {
    float fdelta = 0.0f;
    if (GetObjectReference()->GetFormType() == LIGH_ID) {
        TESObjectLIGH *plight = static_cast<TESObjectLIGH *>(GetObjectReference());
        if (!FloatEQ(plight->GetFade(), afVal, 0.001f))
            fdelta = afVal - plight->GetFade();
    }
    QExtra().SetLightFade(fdelta);
}

float TESObjectREFR::GetEndDistanceCap() const {
    float fval = 0.0f;
    if (data.pObjectReference->GetFormTypeAsChar() == LIGH_ID) {
        fval = spExtraList->GetLightEndDistanceCap();
        if (fval == 0.0f)
            fval = GetRadius();
    }
    return fval;
}

void TESObjectREFR::SetEndDistanceCap(float afVal) {
    if (data.pObjectReference->GetFormTypeAsChar() == 34)
        spExtraList->SetLightEndDistanceCap(afVal);
}

float TESObjectREFR::GetShadowDepthBias() const {
    if (data.pObjectReference->GetFormTypeAsChar() == 34)
        return spExtraList->GetLightShadowDepthBias();
    return 0.0f;
}

float TESObjectREFR::GetLightVolumetricIntensity() const {
    if (data.pObjectReference->GetFormTypeAsChar() == 34)
        return spExtraList->GetLightVolumetricIntensity();
    return 0.0f;
}

void TESObjectREFR::SetLightVolumetricIntensity(float afVal) {
    if (data.pObjectReference->GetFormTypeAsChar() == 34)
        spExtraList->SetLightVolumetricIntensity(afVal);
}

DoorTeleportData *TESObjectREFR::GetTeleport() const {
    return spExtraList->GetTeleport();
}

DoorTeleportData *TESObjectREFR::AddTeleport() {
    DoorTeleportData *pTeleport = spExtraList->GetTeleport();
    if (!pTeleport) {
        DoorTeleportData *pDoorTeleportData = new DoorTeleportData;
        spExtraList->SetTeleportPtr(pDoorTeleportData);
        AddChange(0x20000);
        return pDoorTeleportData;
    }
    return pTeleport;
}

void TESObjectREFR::RemoveTeleport() {
    spExtraList->RemoveTeleportPtr();
    ExtraNavMeshPortal *pNavMeshPortal = spExtraList->GetNavMeshPortal();
    if (pNavMeshPortal) {
        if (pNavMeshPortal->Portal.pNavMesh)
            pNavMeshPortal->Portal.pNavMesh->DeleteDoorPortalFromTriangle(this);
        spExtraList->RemoveNavMeshPortal();
    }
    RemoveChange(0x20000);
}

DoorTeleportData *GetLinkedTeleportData(DoorTeleportData *apTel) {
    DoorTeleportData *pret = 0;
    if (apTel) {
        BSPointerHandle<TESObjectREFR> handle = apTel->QLinkedDoor();
        NiPointer<TESObjectREFR> spdoorRef;
        BSPointerHandleManagerInterface<TESObjectREFR,
            HandleManager>::GetSmartPointer(*reinterpret_cast<const BSPointerHandle<TESObjectREFR> *>(&handle), spdoorRef);
        TESObjectREFR *spdoor = spdoorRef;
        if (spdoor) {
            DoorTeleportData *teleport = spdoor->QExtra().GetTeleport();
            pret = teleport;
        }
    }
    return pret;
}

const NiPoint3 &TESObjectREFR::GetLinkedDoorTeleportPosition() {
    DoorTeleportData *pLinkedTeleportData = GetLinkedTeleportData(spExtraList->GetTeleport());
    if (pLinkedTeleportData)
        return pLinkedTeleportData->GetTeleportPosition();
    return NiPoint3::ZERO;
}

const NiPoint3 &TESObjectREFR::GetLinkedDoorTeleportRotation() {
    DoorTeleportData *pLinkedTeleportData = GetLinkedTeleportData(spExtraList->GetTeleport());
    if (pLinkedTeleportData)
        return pLinkedTeleportData->GetTeleportRotation();
    return NiPoint3::ZERO;
}

MapMarkerData *TESObjectREFR::GetMapMarkerData() {
    return spExtraList->GetMapMarkerData();
}

const char *TESObjectREFR::GetMapMarkerName() {
    MapMarkerData *pMapMarkerData = spExtraList->GetMapMarkerData();
    if (pMapMarkerData)
        return pMapMarkerData->GetLocationName();
    return "";
}

REFR_LOCK *TESObjectREFR::GetMyLock() const {
    return spExtraList->GetLock();
}

int TESObjectREFR::GetLockLevel() {
    REFR_LOCK *pLock = GetLock();
    if (pLock)
        return pLock->GetLevel(this);
    return 0;
}

ExtraLock *TESObjectREFR::GetExtraLock() {
    return const_cast<ExtraLock *>(const_cast<const TESObjectREFR *>(this)->GetExtraLock());
}

void TESObjectREFR::Lock() {
    const ExtraLock *pExtraLock = const_cast<const TESObjectREFR *>(this)->GetExtraLock();
    if (pExtraLock) {
        pExtraLock->pLock->SetLocked(true);
        AddLockChange();
    }
}

void TESObjectREFR::UnLock() {
    const ExtraLock *pExtraLock = const_cast<const TESObjectREFR *>(this)->GetExtraLock();
    if (pExtraLock) {
        pExtraLock->pLock->SetLocked(false);
        AddLockChange();
    }
}

const BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> *TESObjectREFR::GetLocRefTypeArray() const {
    ExtraLocationRefType *pExtraData = static_cast<ExtraLocationRefType *>(spExtraList->GetExtraData(EXTRA_LOCATIONREFTYPE));
    if (pExtraData)
        return &pExtraData->LocRefTypeA;
    return 0;
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFR::GetSpawnContainer() const {
    return spExtraList->GetSpawnContainer();
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFR::GetAcousticParent() const {
    return spExtraList->GetAcousticParent();
}

TESForm *TESObjectREFR::GetEmittanceSource() {
    return spExtraList->GetEmittanceSource();
}

bool TESObjectREFR::QCenterInsideMultibound(const BSMultiBound *apBound) const {
    NiPoint3 kPoint3(data.Location.x, data.Location.y, data.Location.z);
    return apBound->GetPointWithin(kPoint3);
}

bool TESObjectREFR::QVerticesInsideMultiboundRecurse(NiAVObject *apObject, BSMultiBound *apMulti, bool &abFoundGeom, bool abAllVertices) {
    return false;
}

bool TESObjectREFR::QVerticesInsideMultibound(BSMultiBound *apBound, bool abAllVertices) {
    Get3D();
    return false;
}

void TESObjectREFR::FreeMultiBound() {
    spExtraList->SetMultiBound(0);
}

TESObjectREFR *TESObjectREFR::GetMultiBoundRef() const {
    return spExtraList->GetMultiBoundRef();
}

void TESObjectREFR::SetMultiBoundRef(TESObjectREFR *apRef) {
    if (apRef && apRef->data.pObjectReference != pBoundMarker) {
        if (apRef->data.pObjectReference == pRoomMarker && this != apRef)
            spExtraList->SetMultiBoundRef(apRef);
    } else if (this != apRef)
        spExtraList->SetMultiBoundRef(apRef);
}

TESObjectREFR *TESObjectREFR::GetRandomTeleportMarker() const {
    return spExtraList->GetRandomTeleportMarker();
}

void TESObjectREFR::SetRandomTeleportMarker(TESObjectREFR *apMarker) {
    spExtraList->SetRandomTeleportMarker(apMarker);
}

TESObjectREFR *TESObjectREFR::GetLinkedRef(BGSKeyword *apKeyword) const {
    return spExtraList->GetLinkedRef(apKeyword, true);
}

bool TESObjectREFR::AreRefLinksCircular() {
    TESObjectREFR *plinkedref = spExtraList->GetLinkedRef(0, true);
    if (plinkedref) {
        do {
            if (this == plinkedref)
                return true;
            plinkedref = plinkedref->spExtraList->GetLinkedRef(0, true);
        } while (plinkedref);
    }
    return false;
}

bool TESObjectREFR::IsActivatingChildren() {
    return spExtraList->GetActivateChildrenTimer() > 0.0f;
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFR::GetEnableStateParent() const {
    return spExtraList->GetEnableStateParent();
}

bool TESObjectREFR::GetEnableStateInverse() const {
    return spExtraList->IsEnableStateInverse();
}

void TESObjectREFR::SetEnableStateInverse(bool abVal) {
    spExtraList->SetEnableStateInverse(abVal);
}

BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *TESObjectREFR::GetEnableStateChildList() {
    return spExtraList->GetEnableStateChildren();
}

TESWorldSpace *TESObjectREFR::GetPackageStartLocationWorld() {
    WORLD_LOCATION *pPackageStartLocation = spExtraList->GetPackageStartLocation();
    if (pPackageStartLocation && pPackageStartLocation->pLocationForm && pPackageStartLocation->pLocationForm->GetFormTypeAsChar() == 74)
        return static_cast<TESWorldSpace *>(pPackageStartLocation->pLocationForm);
    return 0;
}

TESObjectCELL *TESObjectREFR::GetPackageStartLocationInteriorCell() {
    WORLD_LOCATION *pPackageStartLocation = spExtraList->GetPackageStartLocation();
    if (pPackageStartLocation && pPackageStartLocation->pLocationForm && pPackageStartLocation->pLocationForm->GetFormTypeAsChar() == 63)
        return static_cast<TESObjectCELL *>(pPackageStartLocation->pLocationForm);
    return 0;
}

const NiPoint3 &TESObjectREFR::GetPackageStartLocationCoord() {
    WORLD_LOCATION *pPackageStartLocation = spExtraList->GetPackageStartLocation();
    if (pPackageStartLocation)
        return pPackageStartLocation->locPt;
    return data.Location;
}

void TESObjectREFR::SetPackageStartLocation(TESWorldSpace *apWorld, TESObjectCELL *apIntCell, const NiPoint3 &aPt, float afzrotation) {
    spExtraList->SetPackageStartLocation(apWorld, apIntCell, aPt, afzrotation);
    AddChange(2048);
}

bool TESObjectREFR::GetHasOwner() const {
    return spExtraList->GetOwner() != 0;
}

TESNPC *TESObjectREFR::GetOwnerAsNPC() const {
    return spExtraList->GetOwnerAsNPC();
}

TESFaction *TESObjectREFR::GetOwnerAsFaction() const {
    return spExtraList->GetOwnerFaction();
}

TESForm *TESObjectREFR::GetOwner() const {
    TESNPC *pOwnerAsNPC = spExtraList->GetOwnerAsNPC();
    if (!pOwnerAsNPC)
        return spExtraList->GetOwnerFaction();
    return pOwnerAsNPC;
}

TESForm *TESObjectREFR::GetOwnerRawForm() const {
    TESForm *powner = spExtraList->GetOwner();
    const TESObjectREFR *actor = GetFormTypeAsChar() == ACHR_ID ? this : 0;
    if (actor)
        return powner;
    if (!powner) {
        DoorTeleportData *ptel = spExtraList->GetTeleport();
        if (ptel) {
            BSPointerHandle<TESObjectREFR> handle = ptel->QLinkedDoor();
            NiPointer<TESObjectREFR> sp;
            BSPointerHandleManagerInterface<TESObjectREFR,
                HandleManager>::GetSmartPointer(*reinterpret_cast<const BSPointerHandle<TESObjectREFR> *>(&handle), sp);
            TESObjectREFR *ref = sp;
            if (ref)
                powner = ref->spExtraList->GetOwner();
        }
        if (!powner) {
            TESBoundObject *base = data.pObjectReference;
            if (!(base && (base->GetFormTypeAsChar() == FURN_ID || base->GetFormTypeAsChar() == TERM_ID))) {
                unsigned char type = base->GetFormTypeAsChar();
                if (!(type == 27 || type == 32 || type == 49)) {
                    BGSEncounterZone *pzone = const_cast<TESObjectREFR *>(this)->GetEncounterZone();
                    if (pzone && pzone != BGSEncounterZone::GetNoZone())
                        powner = pzone->QOwnerForm();
                    if (!powner && pParentCell)
                        powner = pParentCell->GetOwner();
                }
            }
        }
    }
    return powner;
}

BGSEncounterZone *TESObjectREFR::GetEncounterZone() const {
    BGSEncounterZone *pretzone = spExtraList->GetEncounterZone();
    if (pretzone)
        return pretzone;
    if (pParentCell) {
        pretzone = pParentCell->GetEncounterZone();
        if (pretzone)
            return pretzone;
    }
    TESWorldSpace *pworld = const_cast<TESObjectREFR *>(this)->GetWorldSpace();
    if (pworld) {
        BGSLocation *ploc = pworld->GetLocationForWorldCoord(GetLocationOnReference());
        if (ploc) {
            BGSEncounterZone *resolved = ploc->GetEncounterZone(true);
            if (resolved)
                return resolved;
        }
        return pworld->GetEncounterZone();
    }
    BGSLocation *instance = spExtraList->GetLocation();
    if (instance)
        return instance->GetEncounterZone(true);
    return pretzone;
}

BGSEncounterZone *TESObjectREFR::GetLocationEncounterZone() const {
    if (pParentCell)
        return pParentCell->GetEncounterZone();
    TESWorldSpace *pWorldSpace = GetWorldSpace();
    if (pWorldSpace)
        return pWorldSpace->GetEncounterZone();
    return 0;
}

void TESObjectREFR::SetEncounterZone(BGSEncounterZone *apZone) {
    spExtraList->SetEncounterZone(apZone);
    AddChange(0x20000000);
}

void TESObjectREFR::SetSayToTopicInfo(DialogueItem *apItem, const BGSSoundOutput *apSoundoutput, const BGSSoundCategory *apCategory) {
    spExtraList->SetExtraSayToTopicDialogueItem(apItem, apSoundoutput, apCategory);
    AddChange(-2147483648);
}

void TESObjectREFR::SetSayToTopic(TESTopic *apTopic) {
    spExtraList->SetExtraSayToTopicOnExtra(apTopic);
    AddChange(-2147483648);
}

ActorCause *TESObjectREFR::GetActorCause() const {
    ExtraActorCause *pActorCauseExtra = spExtraList->GetActorCauseExtra();
    if (pActorCauseExtra)
        return pActorCauseExtra->spActorCause;
    return 0;
}

void TESObjectREFR::SetActorCause(ActorCause *apActorCause) {
    spExtraList->SetActorCauseExtra(apActorCause);
    AddChange(-2147483648);
}

bool TESObjectREFR::IsLeveledCreature() const {
    bool bretval = false;
    bool bResult = GetObjectReference() && GetObjectReference()->IsActorBase();
    if (bResult) {
        if (spExtraList->HasLevCreaCalced()) {
            bretval = true;
        } else if (static_cast<TESActorBase *>(GetObjectReference())->GetUsesLeveledTemplate(-1))
            bretval = true;
    }
    return bretval;
}

bool TESObjectREFR::HasLeveledCreatureCalced() const {
    if (data.pObjectReference && data.pObjectReference->GetFormTypeAsChar() == 45)
        return spExtraList->HasLevCreaCalced();
    return false;
}

void TESObjectREFR::SetLeveledCreature(TESActorBase *apOriginalBase, TESActorBase **appTemplateA) {
    if (data.pObjectReference->GetFormTypeAsChar() == 45) {
        if (apOriginalBase && appTemplateA)
            ForceChange(0x40000);
        else
            RemoveChange(0x40000);
        spExtraList->SetLeveledCreature(apOriginalBase, appTemplateA);
    }
}

namespace {

BSFixedString WaterCurrentGeometryNodeName("WaterCurrentGeometryNode");

}  // namespace

void TESObjectREFR::ShowWaterCurrentGeometry(bool abShow) const {}
