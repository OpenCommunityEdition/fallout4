#include <float.h>
#include "bscore/bssimplelist.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/dialogue/dialogueitem.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/actorcause.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/extradata/teleportdata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_extradata.local.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace RadioManager { float QInvalidStation(); }
DoorTeleportData *GetLinkedTeleportData(DoorTeleportData *);
extern TESObjectSTAT *pBoundMarker;
extern TESObjectSTAT *pRoomMarker;

SettingT<GameSettingCollection> iCalcLevelAdjustDown("iCalcLevelAdjustDown", 1);
SettingT<GameSettingCollection> iCalcLevelAdjustUp("iCalcLevelAdjustUp", 1);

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

bool TESObjectREFR::IsFurniture() const {
    return data.pObjectReference && (data.pObjectReference->GetFormTypeAsChar() == 42 || data.pObjectReference->GetFormTypeAsChar() == 55);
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

float TESObjectREFR::GetFade(float afFade) const {
    if (data.pObjectReference->GetFormTypeAsChar() == 34) {
        float fLightFade = spExtraList->GetLightFade();
        if (fLightFade == FLT_MAX)
            return FLT_MAX;
        return fLightFade + afFade;
    }
    return afFade;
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

void TESObjectREFR::ShowWaterCurrentGeometry(bool abShow) const {}
