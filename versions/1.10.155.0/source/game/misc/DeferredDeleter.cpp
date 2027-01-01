#include "bsanimation/bsanimationgraphmanager.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourcesdirectory.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystem/ideferreddeleter.h"
#include "game/ai/actor.h"
#include "game/ai/bgsplayerevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/muzzleflash.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/ai/refrinteraction.h"
#include "game/gameenums.h"
#include "game/misc/bgsmovieplayer.h"
#include "game/misc/deferreddeleter.h"
#include "game/misc/deferreddeleter.local.h"
#include "game/misc/main.h"
#include "game/misc/memorylevelmanager.h"
#include "game/savegame/bgssaveloadgame.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bsclonepool.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/handletypes.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSSaveLoadGame *pSaveLoadGame;
#undef BS_FILE
#define BS_FILE "Misc\\DeferredDeleter.cpp"
namespace { bool ReferenceIsPersistent(const TESObjectREFR &aRef); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
namespace DeferredDeleter { void Add(TESBoundObject *apObject); }
namespace DeferredDeleter { void Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &ahRef); }
namespace DeferredDeleter { void Add(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &aspAnimGraph); }
namespace DeferredDeleter { void Add(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBiped); }
namespace DeferredDeleter { void Add(const MovieResource &arResource); }
namespace DeferredDeleter { void Add(const MuzzleFlash *apFlash); }
namespace DeferredDeleter { void Add(const NiPointer<BSCloneReserver> &aspCloneReserver); }
namespace DeferredDeleter { void Add(const NiPointer<BSTempEffect> &aspEffect); }
namespace DeferredDeleter { void Add(const NiPointer<NiAVObject> &aspActor3D); }
namespace DeferredDeleter { void Add(const NiPointer<QueuedFile> &aspQueuedFile); }
namespace DeferredDeleter { void DeleteAll(); }
namespace DeferredDeleter { bool HasItemsToDelete(); }
namespace TESObjectREFR_Events { void SendFormDeleteEvent(unsigned int); }
namespace BSPreCulledObjects { void UpdateIDto3DMap(unsigned int, NiAVObject *); }
namespace DeferredDeleter { void Update(); }
namespace DeferredDeleter { void DeleteTempEffects(); }
namespace DeferredDeleter { void EnableDeferredDeleter(bool abFlagSet); }
namespace DeferredDeleter { void RegisterQueueStatusSink(BSTEventSink<DeferredDeleter::QueueStatusEvent> &aSink); }
namespace DeferredDeleter { void UnregisterQueueStatusSink(BSTEventSink<DeferredDeleter::QueueStatusEvent> &aSink); }
namespace DeferredDeleter { void Initialize(); }
namespace DeferredDeleter { void RegisterForPositionPlayer(BSTEventSource<PositionPlayerEvent> &arSource); }

SettingT<INISettingCollection> fDDUpdateBudgetMS("fUpdateBudgetMS:DeferredDeleter", 1.0f);

namespace {

template <class QueuePolicy>
bool ProcessQueuePolicyBase<QueuePolicy>::Push(const ItemType &aItem) {
    ItemQueue.Push(aItem);
    return true;
}

template <class QueuePolicy>
ProcessResult ProcessQueuePolicyBase<QueuePolicy>::ProcessNow(const ItemType &aItem, ItemType &arProcessedItem) const {
    return ProcessItemImpl(aItem, arProcessedItem) ? Success : Discard;
}

template <class QueuePolicy>
ProcessResult ProcessQueuePolicyBase<QueuePolicy>::PopProcessedItem(ItemType &arItem) {
    ItemType topItem;
    ProcessResult eretVal = EmptyQueue;
    if (ItemQueue.Pop(topItem))
        eretVal = ProcessItemImpl(topItem, arItem) ? Success : Discard;
    return eretVal;
}

template <class QueuePolicy>
bool ProcessQueuePolicyBase<QueuePolicy>::HasItems() const {
    return ItemQueue.HasItems();
}

template <class QueuePolicy>
unsigned int ProcessQueuePolicyBase<QueuePolicy>::ItemCount() const {
    return ItemQueue.ItemCount();
}

template <class QueuePolicy>
unsigned int ProcessQueuePolicyBase<QueuePolicy>::QueueSize() const {
    return iProcessQueueSize;
}

template <class QueuePolicy>
ProcessQueuePolicyBase<QueuePolicy>::ProcessQueuePolicyBase() {}

template <class QueuePolicy>
ProcessQueuePolicyBase<QueuePolicy>::~ProcessQueuePolicyBase() {}

const char *AnimationQueuePolicy::QName() {
    return "DeferredDeleter:Anim";
}

const char *BaseObjectQueuePolicy::QName() {
    return "DeferredDeleter:BaseObject";
}

const char *ReferenceQueuePolicy::QName() {
    return "DeferredDeleter:Object";
}

const char *Actor3DQueuePolicy::QName() {
    return "DeferredDeleter:Actor3D";
}

const char *BipedAnimQueuePolicy::QName() {
    return "DeferredDeleter:Biped";
}

const char *TempEffectQueuePolicy::QName() {
    return "DeferredDeleter:TempEffect";
}

const char *QueuedFileQueuePolicy::QName() {
    return "DeferredDeleter:QueuedFile";
}

const char *CloneReserverQueuePolicy::QName() {
    return "DeferredDeleter:CloneReserver";
}

const char *MuzzleFlashQueuePolicy::QName() {
    return "DeferredDeleter:MuzzleFlash";
}

const char *MovieResourceQueuePolicy::QName() {
    return "DeferredDeleter:MovieResource";
}

template <class QueuePolicy>
bool PointerCleanupPolicy<QueuePolicy>::CleanupItem(const typename QueuePolicy::ItemType &aItem) {
    delete aItem;
    return true;
}

template <class QueuePolicy>
bool FormPointerCleanupPolicy<QueuePolicy>::CleanupItem(const typename QueuePolicy::ItemType &aItem) {
    TESDataHandler::QInstance().ReleaseForm(aItem);
    delete aItem;
    return true;
}

bool ReferenceIsPersistent(const TESObjectREFR &aRef) {
    return aRef.GetRefPersists() && TESDataHandler::QInitialized() && !TESDataHandler::QInstance().GetClearingData();
}

template <class QueuePolicy>
bool ReferenceHandleCleanupPolicy<QueuePolicy>::CleanupItem(const typename QueuePolicy::ItemType &aItem) {
    TESObjectREFRPtr spref(aItem);
    bool bcleanup = false;
    if (!spref || spref->QRefCount() <= 2 || spref->GetRefPersists()) {
        // Somebody may have made the reference persistent in the meantime.
        if (!spref || !ReferenceIsPersistent(*spref))
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(aItem);
        bcleanup = true;
    }
    return bcleanup;
}

template <class QueuePolicy>
bool MovieResourceCleanupPolicy<QueuePolicy>::CleanupItem(const typename QueuePolicy::ItemType &aItem) {
    // The renderer may still use the textures of the last two frames.
    if (Main::QFrameCount() - aItem.uiQueueFrame >= 2) {
        Movie::HandleDelete(aItem.pTextureSet);
        return true;
    }
    return false;
}

template <class QueuePolicy>
ReferenceHandleProcessPolicy<QueuePolicy>::ReferenceHandleProcessPolicy() {}

template <class QueuePolicy>
bool ReferenceHandleProcessPolicy<QueuePolicy>::ProcessItemImpl(const typename QueuePolicy::ItemType &aItem,
                                                                typename QueuePolicy::ItemType &arProcessedItem) const {
    TESObjectREFRPtr spref(aItem);
    arProcessedItem = aItem;
    const bool bretVal = spref && !ReferenceIsPersistent(*spref);
    if (bretVal) {
        BSASSERT(377, spref->GetTemporary() || !spref->IsStillLoading(), "Form being deleted is still loading");

        if (spref->IsProceduralWater() && spref->GetParentCell())
            spref->GetParentCell()->RemoveAutoWaterFromWaterCollisionManager();
        spref->RemoveParentsFromPersistentChildren();
        spref->SetDelete(true);

        if (spref->Get3D())
            spref->Set3D(nullptr, true);
        else if (spref->IsModelStateQueued())
            ModelLoader::QInstance().CancelReference(spref);

        Actor *pactor = spref->IsActor();
        if (pactor) {
            pactor->StopCombat();
            ProcessLists::QInstance().RemoveActorFromTempChangeList(pactor);
        }

        spref->RemoveInventoryChanges();
        if (spref->HasInteraction())
            RefrInteraction::ClearAllInteractions(*spref);

        TESObjectCELL *pcell = spref->GetParentCell();
        if (pcell) {
            pcell->RemoveReference(spref);
            spref->SetParentCell(nullptr);
        }

        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(spref->GetHandle());
        arProcessedItem = spref->GetHandle();
    }
    return bretVal;
}

template <class QueuePolicy>
TempEffectProcessPolicy<QueuePolicy>::TempEffectProcessPolicy() {}

template <class QueuePolicy>
bool TempEffectProcessPolicy<QueuePolicy>::ProcessItemImpl(const typename QueuePolicy::ItemType &aItem,
                                                           typename QueuePolicy::ItemType &arProcessedItem) const {
    aItem->HandleDeferredDelete();
    arProcessedItem = aItem;
    return true;
}

template <class QueuePolicy>
QueuePostCleanupPolicy<QueuePolicy>::QueuePostCleanupPolicy() {}

template <class QueuePolicy>
bool QueuePostCleanupPolicy<QueuePolicy>::Push(const typename QueuePolicy::ItemType &aItem) {
    ItemQueue.Push(aItem);
    return true;
}

template <class QueuePolicy>
bool QueuePostCleanupPolicy<QueuePolicy>::Pop(typename QueuePolicy::ItemType &arItem) {
    return ItemQueue.Pop(arItem);
}

DDQueueCollection::DDQueueCollection() : bDefferedDeleteEnabled(true) {}

void DDQueueCollection::EnableDeferredDelete(bool abEnable) {
    bDefferedDeleteEnabled = abEnable;
}

bool DDQueueCollection::IsDeletingDefferred() const {
    return bDefferedDeleteEnabled && (!pSaveLoadGame || !pSaveLoadGame->GetSaveGameLoading());
}

void DDQueueCollection::Add(const BSTSmartPointer<BSAnimationGraphManager> &aspAnimGraph) {
    if (aspAnimGraph)
        AddToQueue(aspAnimGraph, AnimationQueue::QInstance());
}

void DDQueueCollection::Add(TESBoundObject *apObject) {
    if (apObject)
        AddToQueue(apObject, BaseObjectQueue::QInstance());
}

void DDQueueCollection::Add(const BSPointerHandle<TESObjectREFR> &ahRef) {
    if (ahRef)
        AddToQueue(ahRef, ReferenceQueue::QInstance());
}

void DDQueueCollection::Add(const NiPointer<NiAVObject> &aspActor3D) {
    if (aspActor3D)
        AddToQueue(aspActor3D, Actor3DQueue::QInstance());
}

void DDQueueCollection::Add(const BSTSmartPointer<BipedAnim> &aspBiped) {
    if (aspBiped)
        AddToQueue(aspBiped, BipedAnimQueue::QInstance());
}

void DDQueueCollection::Add(const NiPointer<BSTempEffect> &aspEffect) {
    if (aspEffect)
        AddToQueue(aspEffect, TempEffectQueue::QInstance());
}

void DDQueueCollection::Add(const NiPointer<QueuedFile> &aspFile) {
    if (aspFile)
        AddToQueue(aspFile, QueuedFileQueue::QInstance());
}

void DDQueueCollection::Add(const NiPointer<BSCloneReserver> &aspReserver) {
    if (aspReserver)
        AddToQueue(aspReserver, CloneReserverQueue::QInstance());
}

void DDQueueCollection::Add(const MuzzleFlash *apFlash) {
    if (apFlash)
        AddToQueue(apFlash, MuzzleFlashQueue::QInstance());
}

void DDQueueCollection::Add(const MovieResource &arResource) {
    if (arResource.pTextureSet)
        AddToQueue(arResource, MovieResourceQueue::QInstance());
}

bool DDQueueCollection::PumpAllQueues() {
    bool bdidWork = false;
    for (IGCQueue *pcurQueue : QueuesToPumpA)
        bdidWork = pcurQueue->PumpQueue() || bdidWork;
    return bdidWork;
}

void DDQueueCollection::PostCleanupAllQueues() {
    for (IGCQueue *pcurQueue : QueuesToPumpA)
        pcurQueue->PostCleanup();
}

void DDQueueCollection::SendQueueUpdates() {
    if (QNumSinks() > 0) {
        for (IGCQueue *pcurQueue : QueuesToPumpA)
            Notify(DeferredDeleter::QueueStatusEvent(BSFixedString(pcurQueue->GetName()), pcurQueue->QueueSize(), pcurQueue->ItemCount()));
    }
}

void DDQueueCollection::DeleteAll() {
    while (PumpAllQueues())
        ;
    PostCleanupAllQueues();
}

void DDQueueCollection::DeleteAllTempEffects() {
    DeleteAllFromQueue(TempEffectQueue::QInstance());
}

bool DDQueueCollection::HasItemsToDelete() const {
    bool bhasItems = false;
    for (IGCQueue *pcurQueue : QueuesToPumpA) {
        bhasItems = pcurQueue->HasItems();
        if (bhasItems)
            break;
    }
    return bhasItems;
}

BSEventNotifyControl DDQueueCollection::ProcessEvent(const PositionPlayerEvent &arPositionPlayerEvent,
                                                     BSTEventSource<PositionPlayerEvent> *apTEventSource) {
    if (arPositionPlayerEvent.QType() == PositionPlayerEvent::POST_POSITION_PLAYER)
        DeleteAll();
    return Continue;
}

}  // namespace

namespace DeferredDeleter {

void Add(const BSPointerHandle<TESObjectREFR> &ahRef) {
    TESObjectREFRPtr spref(ahRef);
    if (spref && spref->GetFormID()) {
        BSASSERT(720, !spref->GetParentCell() || spref->GetParentCell()->ContainsReference(spref),
                 "Ref being added to deferred deleter has non-null parent cell but isn't in the parent cell's reference list");
        BSASSERT(723, !spref->GetRefPersists() || TESDataHandler::QInstance().GetClearingData(), "Adding a persistent ref to the deferred deleter.");

        spref->QExtra().CleanUpLinkedRefs(spref, true);
        TESObjectREFR::CleanUpNewSpecialRef(*spref);

        if (spref->Has3D() && !spref->GetTemporary())
            BSPreCulledObjects::UpdateIDto3DMap(spref->GetFormID(), nullptr);

        Actor *pactor = spref->IsActor();
        if (pactor && pactor->IsUnique())
            TESNPC::ClearUniqueActor(pactor);

        if (!spref->GetTemporary() && spref->QWantsDelete())
            TESObjectREFR_Events::SendFormDeleteEvent(spref->GetFormID());

        // Nobody finds the reference by its handle any more: the queue gets a new one.
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(ahRef);
        spref->RemoveFromDataStructures();
        spref->SetFormID(0, true);
        DDQueueCollection::QInstance().Add(spref->GetHandle());
    }
}

void Add(TESBoundObject *apObject) {
    DDQueueCollection::QInstance().Add(apObject);
}

void Add(const BSTSmartPointer<BSAnimationGraphManager> &aspAnimGraph) {
    DDQueueCollection::QInstance().Add(aspAnimGraph);
}

void Add(const NiPointer<NiAVObject> &aspActor3D) {
    DDQueueCollection::QInstance().Add(aspActor3D);
}

void Add(const BSTSmartPointer<BipedAnim> &aspBiped) {
    DDQueueCollection::QInstance().Add(aspBiped);
}

void Add(const NiPointer<BSTempEffect> &aspEffect) {
    DDQueueCollection::QInstance().Add(aspEffect);
}

void Add(const NiPointer<QueuedFile> &aspFile) {
    DDQueueCollection::QInstance().Add(aspFile);
}

void Add(const NiPointer<BSCloneReserver> &aspReserver) {
    DDQueueCollection::QInstance().Add(aspReserver);
}

void Add(const MuzzleFlash *apFlash) {
    DDQueueCollection::QInstance().Add(apFlash);
}

void Add(const MovieResource &arResource) {
    DDQueueCollection::QInstance().Add(arResource);
}

void Update() {
    float ffreetime = fDDUpdateBudgetMS;
    if (MemoryLevelManager::QInstance().QCloseToLow())
        ffreetime *= 2.0f;

    DDQueueCollection &rdeferredDeleter = DDQueueCollection::QInstance();
    rdeferredDeleter.SendQueueUpdates();

    BSPrecisionTimer timer;
    timer.Reset(ffreetime);
    bool bhasDataLeft;
    do {
        bhasDataLeft = rdeferredDeleter.PumpAllQueues();
    } while (bhasDataLeft && !timer.Check());
    rdeferredDeleter.PostCleanupAllQueues();
}

void DeleteTempEffects() {
    DDQueueCollection::QInstance().DeleteAllTempEffects();
}

void DeleteAll() {
    DDQueueCollection::QInstance().DeleteAll();
}

void EnableDeferredDeleter(bool abFlagSet) {
    DDQueueCollection::QInstance().EnableDeferredDelete(abFlagSet);
}

bool HasItemsToDelete() {
    return DDQueueCollection::QInstance().HasItemsToDelete();
}

void RegisterQueueStatusSink(BSTEventSink<QueueStatusEvent> &aSink) {
    DDQueueCollection::QInstance().BSTEventSource<QueueStatusEvent>::RegisterSink(&aSink);
}

void UnregisterQueueStatusSink(BSTEventSink<QueueStatusEvent> &aSink) {
    DDQueueCollection::QInstance().BSTEventSource<QueueStatusEvent>::UnregisterSink(&aSink);
}

void Initialize() {
    DDQueueCollection::InitSDM();
    AnimationQueue::InitSDM();
    BaseObjectQueue::InitSDM();
    ReferenceQueue::InitSDM();
    Actor3DQueue::InitSDM();
    BipedAnimQueue::InitSDM();
    TempEffectQueue::InitSDM();
    QueuedFileQueue::InitSDM();
    CloneReserverQueue::InitSDM();
    MuzzleFlashQueue::InitSDM();
    MovieResourceQueue::InitSDM();
}

void Shutdown() {
    AnimationQueue::KillSDM();
    BaseObjectQueue::KillSDM();
    ReferenceQueue::KillSDM();
    Actor3DQueue::KillSDM();
    BipedAnimQueue::KillSDM();
    TempEffectQueue::KillSDM();
    QueuedFileQueue::KillSDM();
    CloneReserverQueue::KillSDM();
    MuzzleFlashQueue::KillSDM();
    MovieResourceQueue::KillSDM();
    DDQueueCollection::KillSDM();
}

void RegisterForPositionPlayer(BSTEventSource<PositionPlayerEvent> &arSource) {
    arSource.RegisterSink(&DDQueueCollection::QInstance());
}

}  // namespace DeferredDeleter
