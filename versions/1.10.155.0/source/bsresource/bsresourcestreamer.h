#pragma once
#include <new>
#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstintrusiverbtree.h"
#include "bscore/bstlocklessqueue.h"
#include "bsresource/bsresourceconstants.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsresource\\BSResourceStreamer.h"

namespace BSResource {

// Requests of one priority are served in the order of this key: streams of the same archive in the order of their places there.
template <class EntryType>
unsigned __int64 StreamRequestGetStreamKey(const EntryType *apEntry) {
    return apEntry->QStreamKey();
}

// The types of a Streamer, and how its tree of scheduled requests uses them.
template <class Handle, int QUEUE_SIZE>
struct StreamerTraits {
public:
    // The key has, from the highest bits: the priority, the key of the stream, and a number that is counted up.
    struct StreamRequest {
    public:
        StreamRequest() :
            KeyHigh(~0ull), KeyLow(~0ull), pLeft(0), pRight(0), ppRoot(0), ParentAndBlack(0), ppTableSlot(0), pEntry(0) {}
        ~StreamRequest() {}

        void SetKey(unsigned __int64 aStreamKey, unsigned int aPriority, unsigned int aID) {
            KeyHigh = (static_cast<unsigned __int64>(aPriority) << 32) | (aStreamKey >> 32);
            KeyLow = (aStreamKey << 32) | aID;
        }
        void SetPriority(unsigned int aPriority) {
            unsigned int uistreamKeyMask = 0xffffffff;
            KeyHigh &= uistreamKeyMask;
            KeyHigh |= static_cast<unsigned __int64>(aPriority) << 32;
        }
        unsigned int QPriority() const { return static_cast<unsigned int>(KeyHigh >> 32); }

        unsigned __int64 KeyHigh;
        unsigned __int64 KeyLow;
        StreamRequest *pLeft;
        StreamRequest *pRight;  // also the next one in a list
        StreamRequest **ppRoot;
        unsigned __int64 ParentAndBlack;
        StreamRequest **ppTableSlot;
        typename Handle::ObjectType *pEntry;
    };

    struct StreamRequestKey {
    public:
        StreamRequestKey(const StreamRequest *arRhs) : pReq(arRhs) {}
        StreamRequestKey(const StreamRequestKey &arRhs) : pReq(arRhs.pReq) {}

        StreamRequestKey operator=(const StreamRequestKey &arRhs) {
            pReq = arRhs.pReq;
            return *this;
        }

        bool operator==(const StreamRequestKey &arRhs) const {
            return (pReq->KeyHigh == arRhs.pReq->KeyHigh) & (pReq->KeyLow == arRhs.pReq->KeyLow);
        }
        bool operator!=(const StreamRequestKey &arRhs) const { return !(*this == arRhs); }
        bool operator>(const StreamRequestKey &arRhs) const {
            return (pReq->KeyHigh > arRhs.pReq->KeyHigh) |
                   ((pReq->KeyHigh == arRhs.pReq->KeyHigh) & (pReq->KeyLow > arRhs.pReq->KeyLow));
        }
        bool operator<(const StreamRequestKey &arRhs) const {
            return (pReq->KeyHigh < arRhs.pReq->KeyHigh) |
                   ((pReq->KeyHigh == arRhs.pReq->KeyHigh) & (pReq->KeyLow < arRhs.pReq->KeyLow));
        }
        bool operator<=(const StreamRequestKey &arRhs) const { return !(*this > arRhs); }
        bool operator>=(const StreamRequestKey &arRhs) const { return !(*this < arRhs); }

        const StreamRequest *pReq;
    };

    // The color of a node is the lowest bit of its pointer to the parent.
    struct RBTNodeAccess {
    public:
        static bool IsBlack(const StreamRequest *apReq) { return (apReq->ParentAndBlack & BlackBitMaskC) != 0; }
        static bool IsRed(const StreamRequest *apReq) { return (apReq->ParentAndBlack & BlackBitMaskC) == 0; }
        static void SetBlack(StreamRequest *apReq, bool abBlack) {
            apReq->ParentAndBlack = abBlack ? (apReq->ParentAndBlack | BlackBitMaskC) : (apReq->ParentAndBlack & ~BlackBitMaskC);
        }
        static void SetRed(StreamRequest *apReq, bool abRed) {
            apReq->ParentAndBlack = abRed ? (apReq->ParentAndBlack & ~BlackBitMaskC) : (apReq->ParentAndBlack | BlackBitMaskC);
        }

        static StreamRequest *QParent(const StreamRequest *apReq) {
            return reinterpret_cast<StreamRequest *>(apReq->ParentAndBlack & ~BlackBitMaskC);
        }
        static void SetParent(StreamRequest *apReq, StreamRequest *apParent) {
            BSASSERT(138, (reinterpret_cast<unsigned __int64>(apParent) & BlackBitMaskC) == 0, "Parent address must not be odd.");
            apReq->ParentAndBlack &= BlackBitMaskC;
            apReq->ParentAndBlack |= reinterpret_cast<unsigned __int64>(apParent);
        }

        static StreamRequest *QLeftChild(const StreamRequest *apReq) { return apReq->pLeft; }
        static StreamRequest *QRightChild(const StreamRequest *apReq) { return apReq->pRight; }
        static void SetLeftChild(StreamRequest *apReq, StreamRequest *apChild) { apReq->pLeft = apChild; }
        static void SetRightChild(StreamRequest *apReq, StreamRequest *apChild) { apReq->pRight = apChild; }
        static StreamRequest **QRootPtr(const StreamRequest *apReq) { return apReq->ppRoot; }
        static void SetRootPtr(StreamRequest *apReq, StreamRequest **appRoot) { apReq->ppRoot = appRoot; }

        static StreamRequestKey QMaxKeyValue() { return StreamRequestKey(&MaxKeyValue); }
        static const StreamRequestKey QKey(const StreamRequest *apReq) { return apReq ? StreamRequestKey(apReq) : QMaxKeyValue(); }

        static const unsigned __int64 BlackBitMaskC = 1;
    };

    typedef Handle HandleType;
    typedef typename Handle::ObjectType EntryType;
    typedef typename EntryType::ArgsType ArgsType;
    typedef BSTIntrusiveRBTree<StreamRequest, StreamRequestKey, RBTNodeAccess> SchedTree;
    typedef BSTLocklessQueue::ObjMultiProdCons<StreamRequest, QUEUE_SIZE, 0> QueueType;

    static const StreamRequest MaxKeyValue;
};

template <class Handle, int QUEUE_SIZE>
const typename StreamerTraits<Handle, QUEUE_SIZE>::StreamRequest StreamerTraits<Handle, QUEUE_SIZE>::MaxKeyValue;

// The requests of a database, by priority. Any thread can add a request to the queue; under the lock the requests go from there to the
// tree of scheduled ones, and to a hash table by their entries.
template <class Handle, int QUEUE_SIZE>
class Streamer {
public:
    typedef StreamerTraits<Handle, QUEUE_SIZE> TraitsType;
    typedef typename TraitsType::EntryType EntryType;
    typedef typename TraitsType::HandleType HandleType;
    typedef typename TraitsType::ArgsType ArgsType;
    typedef typename TraitsType::SchedTree SchedTree;
    typedef typename TraitsType::QueueType QueueType;
    typedef typename Handle::MyDB DBType;
    typedef BSAutoLock<BSNonReentrantSpinLock, BSAutoLockDefaultPolicy> AutoLockType;

private:
    typedef typename TraitsType::StreamRequest StreamRequest;
    typedef typename TraitsType::StreamRequestKey StreamRequestKey;
    typedef typename TraitsType::RBTNodeAccess RBTNodeAccess;

    static unsigned int EntryToTableIndex(const EntryType *apEntry) {
        return static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(apEntry) >> 4) & TableMaskC;
    }

    void TableInsert(StreamRequest *apReq);
    void TableRemove(StreamRequest *apReq);
    StreamRequest *TableFind(const EntryType *apEntry);
    StreamRequestKey QRescheduleKeyAtPriority(unsigned int aPriority);
    bool QProcessed(const EntryType *apEntry);
    StreamRequest *PruneHeadProcessed(StreamRequest **appDeadHead);
    void ReleaseRequest(StreamRequest *apReq);
    void ReleaseRequestList(StreamRequest *&apHead);
    void ScheduleRequestList(StreamRequest *&apHead);
    void ScheduleRequest(StreamRequest *apReq);
    void UnscheduleRequest(StreamRequest *apReq, StreamRequest *apSucc);
    void UnscheduleRequest(StreamRequest *apReq);
    EntryType *AcquireEntry(StreamRequest *apReq, ArgsType &arArgs);
    bool ConsumeToSchedule(StreamRequest **appDeadHead);

    static void MaybePrefetch(EntryType *, unsigned int, BSIntToType<0>) {}
    static void MaybePrefetch(EntryType *apEntry, unsigned int aPriority, BSIntToType<1>);
    static void MaybePrefetch(EntryType *apEntry, unsigned int aPriority) { MaybePrefetch(apEntry, aPriority, BSIntToType<0>()); }

    static StreamRequest *QTombstone() {
        static unsigned char deadbeef[] = {0xde, 0xad, 0xbe, 0xef};
        return reinterpret_cast<StreamRequest *>(deadbeef);
    }

public:
    Streamer();
    ~Streamer() { BSASSERT(449, pRoot == 0, " Streamer shutting down with active entries"); }

    bool Request(EntryType *apEntry, unsigned int aPriority, const ArgsType &arArgs);
    // Gives the requests with a priority after aNew, up to aOld, the priority aNew.
    void Reschedule(unsigned int aOld, unsigned int aNew);
    void RescheduleEntry(EntryType *apEntry, unsigned int aNew);
    EntryType *PopBestRequest(ArgsType &arArgsResult);
    EntryType *PopRequestIfSameOrBetter(unsigned int aPriority, ArgsType &arArgsResult);
    EntryType *PopMatchingEntry(const EntryType *apEntry, ArgsType &arArgsResult);

private:
    static const unsigned int TableSizeC = QUEUE_SIZE * 2;
    static const unsigned int TableMaskC = TableSizeC - 1;

    StreamRequest *pTableA[TableSizeC];
    QueueType Queue;
    ArgsType CArgsA[QUEUE_SIZE];
    __declspec(align(128)) BSNonReentrantSpinLock SchedProtect;
    __declspec(align(64)) StreamRequest RescheduleSearchRequest;
    BSTAtomicValue<unsigned int> IDGen;
    StreamRequest *pRoot;
    StreamRequest *pLowest;
    StreamRequest *pTombstone;
    unsigned int TableActive;
};

template <class Handle, int QUEUE_SIZE>
void Streamer<Handle, QUEUE_SIZE>::TableInsert(StreamRequest *apReq) {
    unsigned int insertPos = TableSizeC;
    unsigned int index = EntryToTableIndex(apReq->pEntry);
    for (unsigned int count = TableSizeC; insertPos == TableSizeC && count; --count) {
        if (!pTableA[index] || pTableA[index] == pTombstone)
            insertPos = index;
        index = (index * 5 + 1) & TableMaskC;
    }
    BSASSERT(203, insertPos != TableSizeC, "insertPos != TableSizeC");
    apReq->ppTableSlot = pTableA + insertPos;
    *apReq->ppTableSlot = apReq;
    ++TableActive;
}

template <class Handle, int QUEUE_SIZE>
void Streamer<Handle, QUEUE_SIZE>::TableRemove(StreamRequest *apReq) {
    BSASSERT(212, apReq->ppTableSlot, "apReq->ppTableSlot");
    *apReq->ppTableSlot = pTombstone;
    apReq->ppTableSlot = 0;
    BSASSERT(215, TableActive, "TableActive");
    --TableActive;
}

template <class Handle, int QUEUE_SIZE>
typename Streamer<Handle, QUEUE_SIZE>::StreamRequest *Streamer<Handle, QUEUE_SIZE>::TableFind(const EntryType *apEntry) {
    StreamRequest *preq = 0;
    unsigned int active = TableActive;
    unsigned int index = EntryToTableIndex(apEntry);
    for (unsigned int count = TableSizeC; active && count; --count) {
        if (!pTableA[index]) {
            active = 0;
        } else if (pTableA[index] != pTombstone) {
            if (pTableA[index]->pEntry == apEntry) {
                preq = pTableA[index];
                active = 0;
            } else {
                --active;
            }
        }
        index = (index * 5 + 1) & TableMaskC;
    }
    return preq;
}

template <class Handle, int QUEUE_SIZE>
typename Streamer<Handle, QUEUE_SIZE>::StreamRequestKey Streamer<Handle, QUEUE_SIZE>::QRescheduleKeyAtPriority(unsigned int aPriority) {
    RescheduleSearchRequest.SetPriority(aPriority);
    return StreamRequestKey(&RescheduleSearchRequest);
}

// Whether the request has nothing to do any more.
template <class Handle, int QUEUE_SIZE>
bool Streamer<Handle, QUEUE_SIZE>::QProcessed(const EntryType *apEntry) {
    bool bresult = true;
    if (apEntry) {
        unsigned int currState = apEntry->QCtrl() & RS_MASK;
        bresult = currState == RS_AVAILABLE || currState == RS_RELEASING || currState == RS_FAILED;
    }
    return bresult;
}

// Removes the first requests as long as they are processed, and returns the first one that is not.
template <class Handle, int QUEUE_SIZE>
typename Streamer<Handle, QUEUE_SIZE>::StreamRequest *Streamer<Handle, QUEUE_SIZE>::PruneHeadProcessed(StreamRequest **appDeadHead) {
    StreamRequest *preq = pLowest;
    while (preq && QProcessed(preq->pEntry)) {
        StreamRequest *pnext = SchedTree::GetSuccessor(preq);
        UnscheduleRequest(preq, pnext);
        TableRemove(preq);
        preq->pRight = *appDeadHead;
        *appDeadHead = preq;
        preq = pnext;
    }
    return preq;
}

template <class Handle, int QUEUE_SIZE>
void Streamer<Handle, QUEUE_SIZE>::ReleaseRequest(StreamRequest *apReq) {
    HandleType h(apReq->pEntry);
    apReq->pEntry = 0;
    CArgsA[Queue.QObjectIndex(apReq)].~ArgsType();
    Queue.FreeObject(apReq);
}

template <class Handle, int QUEUE_SIZE>
void Streamer<Handle, QUEUE_SIZE>::ReleaseRequestList(StreamRequest *&apHead) {
    StreamRequest *preq = apHead;
    while (preq) {
        StreamRequest *pnext = preq->pRight;
        ReleaseRequest(preq);
        preq = pnext;
    }
    apHead = 0;
}

template <class Handle, int QUEUE_SIZE>
void Streamer<Handle, QUEUE_SIZE>::ScheduleRequestList(StreamRequest *&apHead) {
    StreamRequest *preq = apHead;
    while (preq) {
        StreamRequest *pnext = preq->pRight;
        ScheduleRequest(preq);
        preq = pnext;
    }
    apHead = 0;
}

template <class Handle, int QUEUE_SIZE>
void Streamer<Handle, QUEUE_SIZE>::ScheduleRequest(StreamRequest *apReq) {
    StreamRequest *pcurr = apReq;
    if (RBTNodeAccess::QKey(apReq) < RBTNodeAccess::QKey(pLowest))
        pLowest = apReq;
    SchedTree::Insert(pRoot, apReq, pcurr);
    BSASSERT(332, pcurr == apReq, "Request collision....");
}

template <class Handle, int QUEUE_SIZE>
void Streamer<Handle, QUEUE_SIZE>::UnscheduleRequest(StreamRequest *apReq, StreamRequest *apSucc) {
    if (apReq == pLowest)
        pLowest = apSucc;
    SchedTree::Remove(apReq);
}

template <class Handle, int QUEUE_SIZE>
void Streamer<Handle, QUEUE_SIZE>::UnscheduleRequest(StreamRequest *apReq) {
    if (apReq == pLowest)
        pLowest = SchedTree::GetSuccessor(apReq);
    SchedTree::Remove(apReq);
}

// Takes the entry, with the reference that the request had, and its arguments.
template <class Handle, int QUEUE_SIZE>
typename Streamer<Handle, QUEUE_SIZE>::EntryType *Streamer<Handle, QUEUE_SIZE>::AcquireEntry(StreamRequest *apReq, ArgsType &arArgs) {
    EntryType *presult = apReq->pEntry;
    arArgs = CArgsA[Queue.QObjectIndex(apReq)];
    apReq->pEntry = 0;
    return presult;
}

template <class Handle, int QUEUE_SIZE>
bool Streamer<Handle, QUEUE_SIZE>::ConsumeToSchedule(StreamRequest **appDeadHead) {
    AutoLockType lock(SchedProtect);
    bool banyScheduled = false;
    for (StreamRequest *preq = Queue.Consume(); preq; preq = Queue.Consume()) {
        _mm_mfence();
        if (!QProcessed(preq->pEntry)) {
            ScheduleRequest(preq);
            TableInsert(preq);
            banyScheduled = true;
        } else {
            preq->pRight = *appDeadHead;
            *appDeadHead = preq;
        }
    }
    return banyScheduled;
}

template <class Handle, int QUEUE_SIZE>
void Streamer<Handle, QUEUE_SIZE>::MaybePrefetch(EntryType *apEntry, unsigned int aPriority, BSIntToType<1>) {
    if (apEntry->pStream)
        apEntry->pStream->PrefetchAll(aPriority);
}

template <class Handle, int QUEUE_SIZE>
Streamer<Handle, QUEUE_SIZE>::Streamer() : IDGen(0), pRoot(0), pLowest(0), pTombstone(QTombstone()), TableActive(0) {
    RescheduleSearchRequest.KeyHigh = 0;
    RescheduleSearchRequest.KeyLow = 0;
    memset(pTableA, 0, sizeof(pTableA));
}

template <class Handle, int QUEUE_SIZE>
bool Streamer<Handle, QUEUE_SIZE>::Request(EntryType *apEntry, unsigned int aPriority, const ArgsType &arArgs) {
    bool bresult = false;
    StreamRequest *preq = Queue.AllocObject();
    if (preq) {
        new (&CArgsA[Queue.QObjectIndex(preq)]) ArgsType(arArgs);
        preq->SetKey(StreamRequestGetStreamKey(apEntry), aPriority, IDGen.Increment());
        preq->pEntry = apEntry;
        preq->ppTableSlot = 0;
        Queue.Produce(preq);
        bresult = true;
    }
    return bresult;
}

template <class Handle, int QUEUE_SIZE>
void Streamer<Handle, QUEUE_SIZE>::Reschedule(unsigned int aOld, unsigned int aNew) {
    BSASSERT(479, aNew < aOld, "Bad reschedule request");
    StreamRequest *pdead = 0;
    {
        AutoLockType lock(SchedProtect);
        StreamRequestKey keyAtNewPriority(QRescheduleKeyAtPriority(aNew + 1));
        StreamRequest *plive = 0;
        StreamRequest *preq = SchedTree::Search(pRoot, keyAtNewPriority);
        while (preq && preq->QPriority() <= aOld) {
            StreamRequest *pnext = SchedTree::GetSuccessor(preq);
            UnscheduleRequest(preq, pnext);
            if (QProcessed(preq->pEntry)) {
                TableRemove(preq);
                preq->pRight = pdead;
                pdead = preq;
            } else {
                preq->SetPriority(aNew);
                preq->pRight = plive;
                plive = preq;
            }
            preq = pnext;
        }
        while (plive) {
            StreamRequest *pnext = plive->pRight;
            ScheduleRequest(plive);
            plive = pnext;
        }

        for (StreamRequest *preq = Queue.Consume(); preq; preq = Queue.Consume()) {
            _mm_mfence();
            if (QProcessed(preq->pEntry)) {
                preq->pRight = pdead;
                pdead = preq;
            } else {
                if (preq->QPriority() > aNew && preq->QPriority() <= aOld)
                    preq->SetPriority(aNew);
                ScheduleRequest(preq);
                TableInsert(preq);
            }
        }
    }
    ReleaseRequestList(pdead);
}

template <class Handle, int QUEUE_SIZE>
void Streamer<Handle, QUEUE_SIZE>::RescheduleEntry(EntryType *apEntry, unsigned int aNew) {
    if (!QProcessed(apEntry)) {
        StreamRequest *pdead = 0;
        {
            AutoLockType lock(SchedProtect);
            StreamRequest *preq = TableFind(apEntry);
            if (preq) {
                if (preq->QPriority() > aNew) {
                    UnscheduleRequest(preq);
                    preq->SetPriority(aNew);
                    ScheduleRequest(preq);
                    MaybePrefetch(apEntry, aNew);
                }
            } else {
                for (preq = Queue.Consume(); preq; preq = Queue.Consume()) {
                    _mm_mfence();
                    if (!QProcessed(preq->pEntry)) {
                        if (preq->pEntry == apEntry)
                            preq->SetPriority(aNew);
                        ScheduleRequest(preq);
                        TableInsert(preq);
                    } else {
                        preq->pRight = pdead;
                        pdead = preq;
                    }
                }
            }
        }
        ReleaseRequestList(pdead);
    }
}

template <class Handle, int QUEUE_SIZE>
typename Streamer<Handle, QUEUE_SIZE>::EntryType *Streamer<Handle, QUEUE_SIZE>::PopBestRequest(ArgsType &arArgsResult) {
    EntryType *pentry = 0;
    StreamRequest *pdead = 0;
    ConsumeToSchedule(&pdead);
    do {
        AutoLockType lock(SchedProtect);
        StreamRequest *preq = PruneHeadProcessed(&pdead);
        if (preq) {
            pentry = AcquireEntry(preq, arArgsResult);
            UnscheduleRequest(preq);
            TableRemove(preq);
            preq->pRight = pdead;
            pdead = preq;
        }
    } while (!pentry && ConsumeToSchedule(&pdead));
    ReleaseRequestList(pdead);
    return pentry;
}

template <class Handle, int QUEUE_SIZE>
typename Streamer<Handle, QUEUE_SIZE>::EntryType *Streamer<Handle, QUEUE_SIZE>::PopRequestIfSameOrBetter(unsigned int aPriority,
                                                                                                         ArgsType &arArgsResult) {
    EntryType *pentry = 0;
    StreamRequest *pdead = 0;
    ConsumeToSchedule(&pdead);
    do {
        AutoLockType lock(SchedProtect);
        StreamRequest *preq = PruneHeadProcessed(&pdead);
        if (preq && preq->QPriority() <= aPriority) {
            pentry = AcquireEntry(preq, arArgsResult);
            UnscheduleRequest(preq);
            TableRemove(preq);
            preq->pRight = pdead;
            pdead = preq;
        }
    } while (!pentry && ConsumeToSchedule(&pdead));
    ReleaseRequestList(pdead);
    return pentry;
}

template <class Handle, int QUEUE_SIZE>
typename Streamer<Handle, QUEUE_SIZE>::EntryType *Streamer<Handle, QUEUE_SIZE>::PopMatchingEntry(const EntryType *apEntry,
                                                                                                 ArgsType &arArgsResult) {
    EntryType *pentry = 0;
    StreamRequest *pdead = 0;
    ConsumeToSchedule(&pdead);
    {
        AutoLockType l(SchedProtect);
        StreamRequest *preq = TableFind(apEntry);
        if (preq) {
            pentry = AcquireEntry(preq, arArgsResult);
            UnscheduleRequest(preq);
            TableRemove(preq);
            preq->pRight = pdead;
            pdead = preq;
        }
    }
    ReleaseRequestList(pdead);
    return pentry;
}

}  // namespace BSResource
