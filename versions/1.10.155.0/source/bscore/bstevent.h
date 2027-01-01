#pragma once
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"

#undef BS_FILE
#ifdef BS_ALT_BSTEVENT   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSTEvent.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\BSTEvent.h"
#endif

template <class Event>
class BSTEventSource;

// What a sink answers: whether the sinks after it hear of the event.
enum BSEventNotifyControl {
    Continue,
    Stop,
};

template <class Event>
struct BSTEventSourceLockTypeTraits {
    typedef BSSpinLock LockType;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event &arEvent, BSTEventSource<Event> *apSource) = 0;
};

// Sends events to its sinks. A sink can be registered and unregistered while an event is sent, from ProcessEvent: that is done afterwards.
template <class Event>
class BSTEventSource {
public:
    typedef BSTArray<BSTEventSink<Event> *, BSTArrayHeapAllocator> SinkArray;
    typedef BSTArrayIterator<BSTEventSink<Event> *> Iterator;
    typedef typename BSTEventSourceLockTypeTraits<Event>::LockType LockType;
    typedef BSAutoLock<LockType, BSAutoLockDefaultPolicy> AutoLockType;

    BSTEventSource() : cNotifying(0) {}

    void RegisterSink(BSTEventSink<Event> *pSink) {
        if (pSink) {
            AutoLockType lock(mLock);
            if (cNotifying > 0) {
                if (!IsInArray(pPendingRegistersA, pSink))
                    pPendingRegistersA.Add(pSink);
            } else {
                if (!IsInArray(pSinksA, pSink))
                    pSinksA.Add(pSink);
            }

            unsigned int uiPending = Find(pPendingUnregistersA, pSink);
            if (uiPending != -1)
                pPendingUnregistersA.RemoveFast(uiPending, 1);
        }
    }

    void UnregisterSink(BSTEventSink<Event> *pSink) {
        if (pSink) {
            AutoLockType lock(mLock);
            if (cNotifying > 0) {
                if (!IsInArray(pPendingUnregistersA, pSink))
                    pPendingUnregistersA.Add(pSink);
            } else {
                unsigned int uiSink = Find(pSinksA, pSink);
                if (uiSink != -1)
                    pSinksA.RemoveFast(uiSink, 1);
            }

            unsigned int uiPending = Find(pPendingRegistersA, pSink);
            if (uiPending != -1)
                pPendingRegistersA.RemoveFast(uiPending, 1);
        }
    }

    void Notify(const Event &arEvent) {
        AutoLockType lock(mLock);
        if (cNotifying == 0 && !pPendingRegistersA.QEmpty()) {
            for (BSTEventSink<Event> *&pSink : pPendingRegistersA) {
                if (!IsInArray(pSinksA, pSink))
                    pSinksA.Add(pSink);
            }
            pPendingRegistersA.Clear(false);
        }

        ++cNotifying;
        BSASSERT(233, cNotifying != 0, "Notifying count has rolled over.");
        for (BSTEventSink<Event> *&pSink : pSinksA) {
            if (pPendingUnregistersA.QEmpty() || Find(pPendingUnregistersA, pSink) == -1) {
                if (pSink->ProcessEvent(arEvent, this) != Continue)
                    break;
            }
        }
        --cNotifying;

        if (cNotifying == 0 && !pPendingUnregistersA.QEmpty()) {
            for (BSTEventSink<Event> *&pSink : pPendingUnregistersA) {
                unsigned int uiSink = Find(pSinksA, pSink);
                if (uiSink != -1)
                    pSinksA.RemoveFast(uiSink, 1);
            }
            pPendingUnregistersA.Clear(false);
        }
    }

protected:
    unsigned int QNumSinks() const { return pSinksA.QSize(); }

private:
    LockType mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    unsigned char cNotifying;
};
