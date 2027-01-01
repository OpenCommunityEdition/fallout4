#pragma once
#include "bscore/bscrc32.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstsmallarray.h"
#include "game/ai/combat/combatdelegate.h"

// Something that happens in combat and that others can register for. Each class of events has a number.
class CombatEvent {
public:
    static unsigned int GenerateEventID();
    static unsigned int GenerateClassType(const char *apClassName) {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, apClassName);
        return uiCRC;
    }
};

// T is the class that derives from this one.
template <class T>
class CombatEventT : public CombatEvent {
public:
    static unsigned int QEventID() { return uiEventID; }

protected:
    static unsigned int uiEventID;
};

class CombatEventSource {
public:
    typedef BSTSmallArray<CombatDelegateBase, 2> DelegateArray;
    typedef BSTHashMap<unsigned int, DelegateArray *> DelegateMap;

    CombatEventSource();
    ~CombatEventSource();

    template <class T> void Register(const CombatDelegate<void(T &)> &arDelegate);
    template <class T> void Register(const CombatDelegate<void(const T &)> &arDelegate);
    template <class T> void Unregister(const CombatPtr &arObjectPtr);
    template <class T> bool IsEventRegistered() const;
    template <class T> bool IsRegistered(const CombatDelegateBase &arDelegate) const;
    template <class T> bool Notify(const T &arEvent) { return NotifyInternal(arEvent); }
    template <class T> bool Notify(T &arEvent) { return NotifyInternal(arEvent); }

    BSSpinLock &QLock() const { return Lock; }

protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase &arDelegate);
    void Unregister(unsigned int auiEventID, const CombatPtr &arObjectPtr);
    template <class T> bool NotifyInternal(T &arEvent);

    DelegateMap Map;
    mutable BSSpinLock Lock;
    // A bit for each event that somebody is registered for.
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

// An event that is sent later.
class CombatQueuedEvent {
public:
    virtual ~CombatQueuedEvent() {}
    virtual bool SendEvent(CombatEventSource &arSource) = 0;
};

template <class T>
class CombatQueuedEventT : public CombatQueuedEvent {
public:
    CombatQueuedEventT(const T &arEvent) : Event(arEvent) {}
    virtual bool SendEvent(CombatEventSource &arSource) { return arSource.Notify(Event); }

protected:
    T Event;
};

// Gives up a lock if this thread has it, and takes it again at the end.
struct CombatAutoUnlockSpinlock {
    CombatAutoUnlockSpinlock(BSSpinLock &arSpinLock) : pSpinLock(arSpinLock.IsLockedByUs() ? &arSpinLock : 0) {
        if (pSpinLock)
            pSpinLock->Unlock();
    }

    ~CombatAutoUnlockSpinlock() {
        if (pSpinLock)
            pSpinLock->Lock(0);
    }

    BSSpinLock *pSpinLock;
};

// Takes a second lock in place of the first, for as long as it lives.
struct CombatAutoSwapSpinlocks {
    CombatAutoSwapSpinlocks() : pSpinLock1(0), pSpinLock2(0) {}
    CombatAutoSwapSpinlocks(BSSpinLock &arSpinLock1, BSSpinLock &arSpinLock2) : pSpinLock1(0), pSpinLock2(0) {
        Lock(arSpinLock1, arSpinLock2);
    }

    ~CombatAutoSwapSpinlocks() { Unlock(); }

    void Lock(BSSpinLock &arSpinLock1, BSSpinLock &arSpinLock2) {
        if (arSpinLock1.IsLockedByUs()) {
            pSpinLock1 = &arSpinLock1;
            pSpinLock2 = &arSpinLock2;
            pSpinLock1->Unlock();
            pSpinLock2->Lock(0);
        }
    }

    void Unlock() {
        if (QLocked()) {
            pSpinLock2->Unlock();
            pSpinLock1->Lock(0);
            pSpinLock1 = 0;
            pSpinLock2 = 0;
        }
    }

    bool QLocked() const { return pSpinLock1 && pSpinLock2; }

    BSSpinLock *pSpinLock1;
    BSSpinLock *pSpinLock2;
};

#include "game/ai/combat/combatevent.inl"
