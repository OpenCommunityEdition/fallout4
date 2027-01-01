#pragma once
#include "game/ai/refrinteraction.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/misc/enums.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class Actor;
class BGSKeyword;
class ExtraInteraction;
class NiAVObject;
class NiNode;
class TESActionData;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class PassengerInteraction : public RefrInteraction {
public:
    PassengerInteraction(Actor & arRider, TESObjectREFR & arTargetMount);
    PassengerInteraction();
    virtual RefrInteraction::INTERACT_METHOD QInteractMethod() const;
    virtual bool CanInteractionTeleport() const;
    virtual void InitHavok();
    const BGSKeyword * QSeatKeyword() { return pSeatKeyword; }
    void SetSeatKeyword(const BGSKeyword * apKeyword) { pSeatKeyword = apKeyword; }
    static bool ActorsGettingOnOrOff(const TESObjectREFR & arMount);
    static NiNode * GetAttachNode(NiAVObject * apModel, const BGSKeyword * apSeatKeyword);
    static ExtraInteraction *GetInteractionExtra(const TESObjectREFR &arMount) {
        return static_cast<ExtraInteraction *>(arMount.QExtra().GetExtraData(EXTRA_ACTOR_INTERACTION));
    }

    template <class Functor>
    static void ForEachPassengerInteraction(const TESObjectREFR &arMount, const Functor &arFunctor) {
        ExtraInteraction *pinteractionExtra = GetInteractionExtra(arMount);
        if (pinteractionExtra) {
            pinteractionExtra->ForEach([&](BSTSmartPointer<RefrInteraction> aspInteraction) -> BSContainer::ForEachResult {
                PassengerInteraction *pinteraction = 0;
                if (aspInteraction && aspInteraction->QInteractMethod() == PASSENGER_MOUNT)
                    pinteraction = static_cast<PassengerInteraction *>(aspInteraction.GetPtr());
                return pinteraction ? arFunctor(pinteraction) : BSContainer::Continue;
            });
        }
    }

    static BGSKeyword * GetFirstUnoccupiedSeatKeyword(const TESObjectREFR & arMount);
    static BGSKeyword * DetermineSeatKeyword(const TESObjectREFR & arRider, const TESObjectREFR & arMount);
    static bool SeatIsAvailable(const TESObjectREFR & arPotentialRider, const TESObjectREFR & arMount, const BGSKeyword * apSeatKeyword);
protected:
    virtual SIT_SLEEP_STATE QExpectedSitSleepState() const;
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetActorHandle() const;
    virtual bool CanBeginInteractionImpl(Actor *) const;
    virtual SyncQueueObj::SYNC_STATUS BeginInteractionImpl(TESActionData & arActionData, bool abInstant);
    virtual bool EndInteractionImpl(TESActionData & arActionData, bool abInstant);
    virtual void EndInteractionFinalizeImpl();
    virtual SyncQueueObj::SYNC_STATUS SyncImpl();
    virtual bool DesyncImpl(bool, bool);
    virtual void AssignInteractionImpl(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> & arspInteraction) const;
    virtual SyncQueueObj::SYNC_STATUS QueuedSync();
    virtual void FinishLoadGameImpl();
private:
    SyncQueueObj::SYNC_STATUS SyncWithMount(const NiPointer<Actor> & arspActor, const NiPointer<Actor> & arspMount);
    void BeginMountState();
    void EndMountState();
    const BGSKeyword * pSeatKeyword;  // 0x20
};
