#pragma once
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actordef.h"
#include "shared/misc/enums.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class RefrInteraction;
class TESActionData;
class TESObjectREFR;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    enum SYNC_STATUS {
        SYNC_OK,
        SYNC_WAIT,
        SYNC_FAIL,
    };
    virtual ~SyncQueueObj();
    virtual SyncQueueObj::SYNC_STATUS QueuedSync() = 0;
};

class RefrInteraction : public SyncQueueObj {
public:
    enum INTERACT_METHOD {
        MOUNT,
        PASSENGER_MOUNT,
        COUNT,
    };
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetActorHandle() const;
    virtual RefrInteraction::INTERACT_METHOD QInteractMethod() const = 0;
    virtual bool CanInteractionTeleport() const = 0;
    virtual void InitHavok();
    virtual unsigned int GetFurnMarkerIndex() const;
private:
    virtual void AssignInteractionImpl(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual bool CanBeginInteractionImpl(Actor *) const;
    virtual SyncQueueObj::SYNC_STATUS SyncImpl();
    virtual bool DesyncImpl(bool, bool);
    virtual void SaveGameImpl(BGSSaveFormBuffer *) const;
    virtual bool LoadGameImpl(BGSLoadFormBuffer *);
    virtual void FinishLoadGameImpl();
    virtual void BeginInteractionFinalizeImpl();
    virtual void EndInteractionFinalizeImpl();
    virtual SIT_SLEEP_STATE QExpectedSitSleepState() const = 0;
    virtual SyncQueueObj::SYNC_STATUS BeginInteractionImpl(TESActionData &, bool) = 0;
    virtual bool EndInteractionImpl(TESActionData &, bool);
    RefrInteraction(const RefrInteraction &);
public:
    RefrInteraction(Actor & arActor, TESObjectREFR & arTargetRefr);
    RefrInteraction();
    virtual ~RefrInteraction();
    bool operator==(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> & arspInteraction) const;
    bool IsInteractionTarget(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & apTargetRefr) const;
    bool IsInteractionTarget(const TESObjectREFR * apTargetRefr) const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void FinishLoadGame();
    void Revert();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActorHandle() const { return hActor; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QTargetHandle() const { return hTargetRefr; }
    bool GetTargetAsActor(NiPointer<Actor> & arspActor) const;
    bool GetActor(NiPointer<Actor> & arspActor) const;
    static bool BeginInteraction(Actor * apActor, BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> & arspInteraction, bool abInstant);
    static bool EndInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> & arspInteraction, INTERACTION_EXIT aeExitType);
    static void BeginInteractionFinalize(TESObjectREFR & arRef);
    static void EndInteractionFinalize(TESObjectREFR & arRef);
    static void Assign(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> & arspInteraction);
    static void Sync(const TESObjectREFR & arRef);
    static void Desync(const TESObjectREFR & arRef, bool aDeleting);
    static void ClearAllInteractions(TESObjectREFR & arRef);
    static void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    bool CanBeginInteraction(Actor * apInitiator) const;
    bool GetTargetHas3D() const;
    bool QSynced() const;
    void SetSynced(bool abSynced) { bSynced = abSynced; }
private:
    void ClearHelper(bool abEventSent);
    void AssignHelper(bool abEventSent);
    bool BeginInteractionHelper(TESActionData & arActionData, bool abInstant);
    bool EndInteractionHelper(TESActionData & arActionData, bool abInstant);
    void SetInteractionPair(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    RefrInteraction & operator=(const RefrInteraction &);
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRefr;  // 0x14
private:
    bool bSynced;  // 0x18
};
