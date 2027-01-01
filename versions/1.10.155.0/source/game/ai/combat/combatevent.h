#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"

class BSSpinLock;
class CombatDelegateBase;
class CombatEventSource;
class CombatPtr;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U> class BSTSmallArray;
template <class T> class CombatQueuedEventT;

class CombatEvent {
public:
    static unsigned int GenerateEventID();
    static unsigned int GenerateClassType(const char * apClassName);
};

template <class T>
class CombatEventT : public CombatEvent {
public:
    static unsigned int QEventID();
protected:
    static unsigned int uiEventID;
};

class CombatEventSource {
public:
    typedef BSTSmallArray<CombatDelegateBase, 2> DelegateArray;
    typedef BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable> DelegateMap;
    CombatEventSource();
    ~CombatEventSource();
protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase & arDelegate);
    void Unregister(unsigned int auiEventID, const CombatPtr & arObjectPtr);
public:
    BSSpinLock & QLock() const { return Lock; }
protected:
    BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable> Map;  // 0x0
    mutable BSSpinLock Lock;  // 0x30
    unsigned int uiRegisteredEvents;  // 0x38
    unsigned int uiModifiedCount;  // 0x3c
};

class CombatQueuedEvent {
public:
    virtual ~CombatQueuedEvent();
    virtual bool SendEvent(CombatEventSource &) = 0;
};

template <class T>
class CombatQueuedEventT : public CombatQueuedEvent {
    // TODO CombatQueuedEventT: DEPENDENT CombatQueuedEventT(const CombatQueuedEventT<T> &)
    // TODO CombatQueuedEventT: DEPENDENT CombatQueuedEventT(const T &)
    // TODO SendEvent: DEPENDENT SendEvent(CombatEventSource &)
protected:
    CombatQueuedEventT<T> & operator=(const CombatQueuedEventT<T> &);
    T Event;
};

struct CombatAutoUnlockSpinlock {
    CombatAutoUnlockSpinlock(BSSpinLock & arSpinLock);
    ~CombatAutoUnlockSpinlock();
    BSSpinLock * pSpinLock;  // 0x0
};

struct CombatAutoSwapSpinlocks {
    CombatAutoSwapSpinlocks(BSSpinLock &, BSSpinLock &);
    CombatAutoSwapSpinlocks();
    ~CombatAutoSwapSpinlocks();
    void Lock(BSSpinLock & arSpinLock1, BSSpinLock & arSpinLock2);
    void Unlock();
    bool QLocked() const;
    BSSpinLock * pSpinLock1;  // 0x0
    BSSpinLock * pSpinLock2;  // 0x8
};
