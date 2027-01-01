#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/misc/bgsimpactmanager.h"
#include "game/misc/taskqueueinterface.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptinventoryobj.h"
#include "game/script/bindings/bgstesobjectrefrbindings.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorcause.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/extradata/teleportdata.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/misc/workshop.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/teskey.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace DeferredDeleter { void Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &); }
extern TES *tes;
namespace GameScript { bool SaveObjectReferenceHandle(BSStorage &, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &); }
namespace BGSMotorAction { bool SetOn(TESObjectREFR &, bool); }
namespace BGSMotorAction { bool IsOn(TESObjectREFR &); }
namespace BGSConveyorBelt { bool SetOn(TESObjectREFR &, bool); }
namespace BGSConveyorBelt { bool IsOn(TESObjectREFR &); }
namespace BGSConveyorBelt { bool SetReverse(TESObjectREFR &, bool); }
namespace GameScript { namespace { bool ModifyInventoryItemMod(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESForm *, BGSMod::Attachment::Mod *, bool); } }
namespace GameScript { namespace { void AttachRefHelper(TESObjectREFR &, TESObjectREFR &); } }
namespace GameScript { void LogFormError(const TESForm *, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
namespace Workshop { bool CanProduce(TESObjectREFR &); }
namespace GameScript { namespace { bool DisableImpl(TESObjectREFR *, bool, bool, BSScript::IVirtualMachine *, unsigned int); } }
namespace GameScript { namespace { bool DropObjectHelper(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESForm *, unsigned int, bool); } }
namespace GameScript { namespace { bool EnableImpl(TESObjectREFR *, bool, bool, BSScript::IVirtualMachine *, unsigned int); } }
namespace TravelMarkerStateChange { void NotifyOfChange(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const MapMarkerData *, unsigned int, bool); }
namespace GameScript { namespace { unsigned int GetItemCount(TESObjectREFR *, TESForm *, bool, BSScript::IVirtualMachine *, unsigned int); } }
namespace TESHavokUtilities { float GetSceneGraphMass(NiAVObject *); }
namespace RadioManager { float QInvalidStation(); }
namespace GameScript { namespace { bool RecursiveParentSearch(unsigned int, TESObjectREFR *); } }
namespace Workshop { bool IsPowered(TESObjectREFR &); }
namespace GameScript { namespace { void SayTopic(TESObjectREFR *, TESTopic *, TESTopicInfo *, Actor *, TESObjectREFR *, bool); } }
namespace Workshop { bool IsWorkshopActi(const TESObjectREFR &); }
namespace Workshop { bool QEnabled(); }
extern NiPointer<PlayerCharacter> pPlayer;
namespace Workshop { void ToggleWorkshopMode(const ContextData &, TESObjectREFR *); }
namespace Workshop { BGSConstructibleObject *GetRecipe(unsigned int); }
namespace Workshop { void AddStoredItem(TESObjectREFR *, const TESForm *, unsigned int); }

namespace {

SettingT<INISettingCollection> fMinPlayerMoveToDistForLoadScreen("fMinPlayerMoveToDistForLoadScreen:General", 128.0f);

}  // namespace

namespace GameScript { namespace {

void DeleteRefr(TESObjectREFR *apObjToDelete) {
    if (apObjToDelete && !apObjToDelete->GetRefPersists())
        DeferredDeleter::Add(apObjToDelete->GetHandle());
}

UniqueIDCompareFunctor::UniqueIDCompareFunctor(unsigned short ausTargetID) : TargetID(ausTargetID) {}

bool AddItemFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType AddItemFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_ADD_ITEM;
}

bool RemoveItemFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType RemoveItemFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_REMOVE_ITEM;
}

bool RemoveComponentFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType RemoveComponentFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_REMOVE_COMPONENT;
}

bool IsRefLoadedOrWontLoad(TESObjectREFR &aObj) {
    return aObj.Get3D() || !tes->IsCellLoaded(aObj.GetParentCell(), false) || !TESObjectCELL::CheckRefWants3D(aObj.GetParentCell(), &aObj);
}

bool DropRefFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType DropRefFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DROP_REF;
}

bool MoveToBaseFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType MoveToFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_MOVE_TO;
}

DelayFunctor::FunctorType MoveToOwnEditorLocFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_MOVE_TO_OWN_EDITOR_LOC;
}

bool MoveToOwnEditorLocFunctor::SaveImpl(BSStorage &arStorage) const {
    return SaveBaseData(arStorage);
}

DelayFunctor::FunctorType MoveToNearestNavmeshLocFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_MOVE_TO_NEAREST_NAVMESH;
}

bool MoveToNearestNavmeshLocFunctor::SaveImpl(BSStorage &arStorage) const {
    return SaveBaseData(arStorage);
}

bool MoveToNearestNavmeshLocFunctor::LoadImpl(const BSStorage &arStorage, unsigned int auiValue, bool &arValue) {
    return LoadBaseData(arStorage);
}

bool DamageObjectFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType DamageObjectFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DAMAGE_OBJECT;
}

bool EnableFunctor::WantsRequeue() const {
    return (ucFlags & FLAG_WAITING_FOR_FADE) != 0 || (ucFlags & FLAG_WAITING_FOR_3D) != 0;
}

DelayFunctor::FunctorType EnableFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_ENABLE;
}

bool EnableFunctor::QWaitingForFade() const {
    return (ucFlags & 1) != 0;
}

bool EnableFunctor::QWaitingFor3D() const {
    return ((ucFlags >> 2) & 1) != 0;
}

bool DisableFunctor::WantsRequeue() const {
    return (ucFlags & FLAG_WAITING_FOR_FADE) != 0 || (ucFlags & FLAG_WAITING_FOR_DISABLE) != 0;
}

DelayFunctor::FunctorType DisableFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DISABLE;
}

bool DisableFunctor::QWaitingForFade() const {
    return (ucFlags & 1) != 0;
}

bool DisableFunctor::QWaitingForDisable() const {
    return ((ucFlags >> 2) & 1) != 0;
}

void DisableFunctor::SetWaitingForDisable(bool aValue) {
    if (aValue)
        ucFlags |= FLAG_WAITING_FOR_DISABLE;
    else
        ucFlags &= ~FLAG_WAITING_FOR_DISABLE;
}

bool DeleteFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType DeleteFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DELETE;
}

bool DeleteFunctor::SaveImpl(BSStorage &arStorage) const {
    return SaveObjectReferenceHandle(arStorage, hkObjectToDelete);
}

bool NonLatentDeleteFunctor::IsLatent() const {
    return false;
}

DelayFunctor::FunctorType NonLatentDeleteFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_NON_LATENT_DELETE;
}

DelayFunctor::FunctorType SetPositionFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SET_POSITION;
}

DelayFunctor::FunctorType SetAngleFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SET_ANGLE;
}

bool DropObjectFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType DropObjectFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DROP_OBJECT;
}

bool ForceAddRemoveRagdollFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ForceAddRemoveRagdollFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_ADD_REMOVE_RAGDOLL;
}

bool ApplyHavokImpulseFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ApplyHavokImpulseFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_APPLY_HAVOK_IMPULSE;
}

bool ResetFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ResetFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_RESET_REFR;
}

bool ResetFunctor::SaveImpl(BSStorage &arStorage) const {
    return SaveObjectReferenceHandle(arStorage, hkObjectToReset) && SaveObjectReferenceHandle(arStorage, hkTargetObject);
}

bool WaitFor3DFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType WaitFor3DFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_WAIT_FOR_3D;
}

bool WaitForResourceRecalcFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType WaitForResourceRecalcFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_WAIT_FOR_RESOURCE_RECALC;
}

bool ClearDestructionFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ClearDestructionFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_CLEAR_DESTRUCTION;
}

bool ClearDestructionFunctor::SaveImpl(BSStorage &arStorage) const {
    return SaveObjectReferenceHandle(arStorage, ObjectToClear);
}

void mem_ObjectReference_FanMotorOn(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    BGSMotorAction::SetOn(*apSelf, arg1);
}

bool mem_ObjectReference_IsFanMotorOn(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return BGSMotorAction::IsOn(*apSelf);
}

void mem_ObjectReference_ConveyorBeltOn(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    BGSConveyorBelt::SetOn(*apSelf, arg1);
}

bool mem_ObjectReference_IsConveyorBeltOn(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return BGSConveyorBelt::IsOn(*apSelf);
}

void mem_ObjectReference_ReverseConveyorBelt(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    BGSConveyorBelt::SetReverse(*apSelf, arg1);
}

bool mem_ObjectReference_AttachModToInventoryItem(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                                  TESForm *arg1, BGSMod::Attachment::Mod *arg2) {
    return ModifyInventoryItemMod(apVM, auiStackID, apSelf, arg1, arg2, true);
}

void mem_ObjectReference_AttachTo(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, TESObjectREFR *arg1) {
    if (arg1) {
        if (apSelf->IsCreated())
            AttachRefHelper(*arg1, *apSelf);
        else
            LogFormError(apSelf, "is not a created ref and so cannot be attached to another ref", apVM, auiStackID,
                BSScript::ErrorLogger::ERR_ERROR);
    } else {
        LogFormError(apSelf, "cannot be attached to a None reference", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

bool mem_ObjectReference_CanFastTravelToMarker(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    MapMarkerData *pMapMarkerData = apSelf->GetMapMarkerData();
    if (pMapMarkerData)
        return pMapMarkerData->GetTravelLoc();
    LogFormError(apSelf, "is not a marker", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return false;
}

bool mem_ObjectReference_CanProduceForWorkshop(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return Workshop::CanProduce(*apSelf);
}

void mem_ObjectReference_ClearFromOldLocations(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    if (apSelf->IsCreated())
        BGSLocation::RemoveNewRefFromInvalidLocations(*apSelf);
    else
        LogFormError(apSelf, "was not created in-game and thus cannot have changed locations", apVM, auiStackID,
            BSScript::ErrorLogger::ERR_ERROR);
}

bool latentMem_ObjectReference_Disable(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    return DisableImpl(apSelf, arg1, true, apVM, auiStackID);
}

void mem_ObjectReference_DisableNoWait(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    DisableImpl(apSelf, arg1, false, apVM, auiStackID);
}

bool latentMem_ObjectReference_DropObject(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, TESForm *arg1,
                                          unsigned int arg2) {
    return DropObjectHelper(apVM, auiStackID, apSelf, arg1, arg2, false);
}

bool latentMem_ObjectReference_Enable(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    return EnableImpl(apSelf, arg1, true, apVM, auiStackID);
}

void mem_ObjectReference_EnableFastTravel(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    if (apSelf->GetMapMarkerData()) {
        apSelf->GetMapMarkerData()->SetTravelLoc(arg1);
        apSelf->AddChange(-2147483648);
        TravelMarkerStateChange::NotifyOfChange(apSelf->GetHandle(), apSelf->GetMapMarkerData(), 0, false);
    } else {
        LogFormError(apSelf, "is not a map marker", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ObjectReference_EnableNoWait(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    EnableImpl(apSelf, arg1, false, apVM, auiStackID);
}

int mem_ObjectReference_GetCurrentDestructionStage(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return BGSDestructibleObjectForm::CalcDestructionStage(apSelf);
}

float mem_ObjectReference_GetHeight(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return apSelf->GetBoundMax().z - apSelf->GetBoundMin().z;
}

unsigned int mem_ObjectReference_GetItemCount(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                              TESForm *arg1) {
    return GetItemCount(apSelf, arg1, false, apVM, auiStackID);
}

unsigned int mem_ObjectReference_GetComponentCount(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                                   TESForm *arg1) {
    return GetItemCount(apSelf, arg1, true, apVM, auiStackID);
}

TESObjectREFR *mem_ObjectReference_GetContainer(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, RefrOrInventoryObj *apSelf) {
    return apSelf->QContainer();
}

TESKey *mem_ObjectReference_GetKey(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    REFR_LOCK *pLock = apSelf->GetLock();
    if (pLock)
        return pLock->pKey;
    return 0;
}

float mem_ObjectReference_GetLength(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return apSelf->GetBoundMax().y - apSelf->GetBoundMin().y;
}

int mem_ObjectReference_GetLockLevel(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    REFR_LOCK *pLock = apSelf->GetLock();
    if (pLock)
        return pLock->GetLevel(apSelf);
    return 0;
}

float mem_ObjectReference_GetMass(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return TESHavokUtilities::GetSceneGraphMass(apSelf->Get3D());
}

unsigned int mem_ObjectReference_GetOpenState(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return BGSOpenCloseForm::GetOpenState(apSelf);
}

float mem_ObjectReference_GetRadioFrequency(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    float fInvalidStation = RadioManager::QInvalidStation();
    TESObjectACTIDefs::RadioReceiverData kRadioReceiverData;
    if (apSelf->GetCurrentReceiverData(kRadioReceiverData))
        return kRadioReceiverData.fFrequency;
    LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return fInvalidStation;
}

float mem_ObjectReference_GetRadioVolume(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    TESObjectACTIDefs::RadioReceiverData kRadioReceiverData;
    if (apSelf->GetCurrentReceiverData(kRadioReceiverData))
        return kRadioReceiverData.fVolume;
    LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return 0.0f;
}

TESObjectCELL *mem_ObjectReference_GetTeleportCell(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    if (apSelf->GetTeleport())
        return apSelf->GetTeleport()->GetTeleportCell();
    LogFormError(apSelf, "is not a teleport door", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return 0;
}

TESObjectCELL *mem_ObjectReference_GetTransitionCell(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    if (apSelf->GetTeleport())
        return apSelf->GetTeleport()->QTransitionCell();
    LogFormError(apSelf, "is not a teleport door", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return 0;
}

float mem_ObjectReference_GetWidth(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return apSelf->GetBoundMax().x - apSelf->GetBoundMin().x;
}

void mem_ObjectReference_IgnoreFriendlyHits(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    apSelf->SetIgnoreFriendlyHits(arg1);
    apSelf->AddChange(1);
}

bool mem_ObjectReference_IsActivateChild(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                         TESObjectREFR *arg1) {
    if (arg1)
        return RecursiveParentSearch(apSelf->GetFormID(), arg1);
    return false;
}

bool mem_ObjectReference_IsActivationBlocked(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return apSelf->IsActivationBlocked();
}

bool mem_ObjectReference_IsFurnitureMarkerInUse(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                                unsigned int arg1, bool arg2) {
    return apSelf->IsFurniture() && apSelf->GetMarkerUsed(arg1, arg2);
}

bool mem_ObjectReference_IsLockBroken(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    REFR_LOCK *pLock = apSelf->GetLock();
    if (pLock)
        return pLock->IsBroken();
    return false;
}

bool mem_ObjectReference_IsMapMarkerVisible(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    MapMarkerData *pMapMarkerData = apSelf->GetMapMarkerData();
    if (pMapMarkerData)
        return pMapMarkerData->GetVisible();
    LogFormError(apSelf, "is not a marker", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return false;
}

bool mem_ObjectReference_IsOwnedBy(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, Actor *arg1) {
    return apSelf->IsAnOwner(arg1, true, true);
}

bool mem_ObjectReference_IsPowered(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return Workshop::IsPowered(*apSelf);
}

bool mem_ObjectReference_IsRadioOn(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    TESObjectACTIDefs::RadioReceiverData kRadioReceiverData;
    if (apSelf->GetCurrentReceiverData(kRadioReceiverData))
        return kRadioReceiverData.bActive;
    LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return false;
}

void mem_ObjectReference_KnockAreaEffect(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, float arg1,
                                         float arg2) {
    BGSImpactManager::QInstance().KnockAreaEffect(apSelf, arg1, arg2);
}

bool CanBeMovedByScript(TESObjectREFR &apREFR) {
    return apREFR.CanBeMoved() && apREFR.GetObjectReference()->GetFormTypeAsChar() != 90;
}

void mem_ObjectReference_RemoveAllModsFromInventoryItem(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                                        TESForm *arg1) {
    ModifyInventoryItemMod(apVM, auiStackID, apSelf, arg1, 0, false);
}

void mem_ObjectReference_RemoveModFromInventoryItem(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                                    TESForm *arg1, BGSMod::Attachment::Mod *arg2) {
    ModifyInventoryItemMod(apVM, auiStackID, apSelf, arg1, arg2, false);
}

void mem_ObjectReference_Repair(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    TaskQueueInterface::GetInstance()->QueueRepairWorkshopObject(*apSelf);
}

void mem_ObjectReference_Say(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, TESTopic *arg1, Actor *arg2,
                             bool arg3, TESObjectREFR *arg4) {
    if (arg1)
        SayTopic(apSelf, arg1, 0, arg2, arg4, arg3);
    else
        LogFormError(apSelf, "cannot speak a None topic info", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

void mem_ObjectReference_SetActorCause(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, Actor *arg1) {
    apSelf->SetActorCause(arg1 ? new ActorCause(arg1) : 0);
}

void mem_ObjectReference_SetAttractionActive(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                             BGSKeyword *arg1, bool arg2) {
    if (arg1)
        apSelf->SetAttractionActive(arg1, arg2);
    else
        LogFormError(apSelf, "No keyword specified.", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

bool SetScaleFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType SetScaleFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SET_SCALE;
}

void mem_ObjectReference_SetHarvested(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    if (!TESProduceForm::SetHarvested(apSelf, arg1))
        LogFormError(apSelf, "is not a Produce form", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

bool SetMotionTypeFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType SetMotionTypeFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SET_MOTION_TYPE;
}

void mem_ObjectReference_SetRadioOn(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    if (!apSelf->SetReceiverActive(arg1))
        LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    else
        BGSOpenCloseForm::SetOpenState(apSelf, arg1, false);
}

void mem_ObjectReference_SetRadioFrequency(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, float arg1) {
    if (!apSelf->SetReceiverFrequency(arg1))
        LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

void mem_ObjectReference_SetRadioVolume(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, float arg1) {
    if (!apSelf->SetReceiverVolume(arg1))
        LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

void mem_ObjectReference_StartWorkshop(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    if (Workshop::IsWorkshopActi(*apSelf)) {
        if (arg1 != Workshop::QEnabled()) {
            Workshop::ContextData kContextData(*pPlayer);
            Workshop::ToggleWorkshopMode(kContextData, apSelf);
        }
    } else {
        LogFormError(apSelf, "StartWorkshop called on non-workshop reference.", apVM, auiStackID, BSScript::ErrorLogger::ERR_WARNING);
    }
}

void mem_ObjectReference_StoreInWorkshop(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                         const TESForm *arg1, unsigned int arg2) {
    if (Workshop::IsWorkshopActi(*apSelf)) {
        if (arg1) {
            if (arg2 > 0) {
                if (!Workshop::GetRecipe(arg1->GetFormID()))
                    LogFormError(apSelf, "StoreInWorkshop called with a form that has no recipe.", apVM, auiStackID,
                        BSScript::ErrorLogger::ERR_WARNING);
                else
                    Workshop::AddStoredItem(apSelf, arg1, arg2);
            } else {
                LogFormError(apSelf, "StoreInWorkshop called with an invalid count: must be greater than 0.", apVM, auiStackID,
                    BSScript::ErrorLogger::ERR_WARNING);
            }
        } else {
            LogFormError(apSelf, "StoreInWorkshop called with a none Base Object.", apVM, auiStackID, BSScript::ErrorLogger::ERR_WARNING);
        }
    } else {
        LogFormError(apSelf, "StoreInWorkshop called on non-workshop reference.", apVM, auiStackID, BSScript::ErrorLogger::ERR_WARNING);
    }
}

}}  // namespace GameScript

namespace GameScript {

void BindTESObjectREFRTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &apVM) {
    apVM->RegisterObjectType(64, "ObjectReference");
}

}  // namespace GameScript
