#pragma once
#include "bscore/bstarray.h"
#include "game/ai/refrinteraction.h"
#include "shared/misc/enums.h"

class Actor;
class BSAnimationGraphChannel;
class BSTArrayHeapAllocator;
class TESActionData;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class MountInteraction : public RefrInteraction {
public:
    MountInteraction(Actor & arRider, TESObjectREFR & arTargetMount);
    MountInteraction();
    virtual RefrInteraction::INTERACT_METHOD QInteractMethod() const;
    virtual bool CanInteractionTeleport() const;
protected:
    virtual SIT_SLEEP_STATE QExpectedSitSleepState() const;
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetActorHandle() const;
    virtual bool CanBeginInteractionImpl(Actor *) const;
    virtual SyncQueueObj::SYNC_STATUS BeginInteractionImpl(TESActionData & arActionData, bool abInstant);
    virtual bool EndInteractionImpl(TESActionData & arActionData, bool abInstant);
    virtual void EndInteractionFinalizeImpl();
    virtual SyncQueueObj::SYNC_STATUS SyncImpl();
    virtual bool DesyncImpl(bool abEventSent, bool abDeleting);
    virtual void AssignInteractionImpl(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> & arspInteraction) const;
    virtual SyncQueueObj::SYNC_STATUS QueuedSync();
    virtual void FinishLoadGameImpl();
private:
    SyncQueueObj::SYNC_STATUS SyncWithMount(const NiPointer<Actor> & arspActor, const NiPointer<Actor> & arspMount);
    void BeginMountState();
    void EndMountState();
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CopyOnMountChannelA;  // 0x20
};
