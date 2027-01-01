#include <intrin.h>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bseventflags.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthread.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bssystemfilestreamer.h"
#include "bssystem/bssystemfilestreamer.local.h"

namespace BSSystemFileStreamer { extern unsigned int SignalCountWaitMS; }
#undef BS_FILE
#define BS_FILE "BSSystemFileStreamer.cpp"

namespace BSSystemFileStreamer {

BSFixedString AllocNameC("SystemFileStreamer");

Entry::~Entry() {}

}  // namespace BSSystemFileStreamer

namespace BSSystemFileStreamer { namespace ControlRequestTree {

bool Node::IsBlack() const {
    return (ParentAndBlack & 1) != 0;
}

bool Node::IsRed() const {
    return (~static_cast<unsigned int>(ParentAndBlack) & 1) != 0;
}

void Node::SetBlack(bool abBlack) {
    if (abBlack)
        ParentAndBlack |= 1;
    else
        ParentAndBlack &= ~0x1;
}

void Node::SetRed(bool abRed) {
    if (abRed)
        ParentAndBlack &= ~0x1;
    else
        ParentAndBlack |= 1;
}

ControlRequest *Node::QParent() const {
    return reinterpret_cast<ControlRequest *>(ParentAndBlack & ~0x1);
}

ControlRequest *Node::QLeftChild() const {
    return pLeft;
}

ControlRequest *Node::QRightChild() const {
    return pRight;
}

void Node::SetLeftChild(ControlRequest *apChild) {
    pLeft = apChild;
}

void Node::SetRightChild(ControlRequest *apChild) {
    pRight = apChild;
}

ControlRequest **Node::QRootPtr() const {
    return ppRoot;
}

void Node::SetRootPtr(ControlRequest **appRoot) {
    ppRoot = appRoot;
}

const Node &PrioAccessNode::QNode(const ControlRequest *apReq) {
    return *reinterpret_cast<const Node *>(apReq);
}

Node &PrioAccessNode::QNode(ControlRequest *apReq) {
    return *reinterpret_cast<Node *>(apReq);
}

unsigned __int64 PrioAccess::QKey(const ControlRequest *apReq) {
    return static_cast<unsigned __int64>(apReq->uiPriority) << 32 | apReq->ArrivalID;
}

FileKey::FileKey(unsigned int aFileID, unsigned __int64 aOffset) : Offset(aOffset), FileID(aFileID) {}

const FileKey &FileKey::operator=(const FileKey &aRhs) {
    Offset = aRhs.Offset;
    FileID = aRhs.FileID;
    return *this;
}

bool FileKey::operator==(const FileKey &aRhs) const {
    return FileID == aRhs.FileID & Offset == aRhs.Offset;
}

const Node &FileAccessNode::QNode(const ControlRequest *apReq) {
    return apReq->TRFile;
}

Node &FileAccessNode::QNode(ControlRequest *apReq) {
    return apReq->TRFile;
}

}}  // namespace BSSystemFileStreamer::ControlRequestTree

BSSystemFileStreamer::Streamer::StreamerThread::StreamerThread() {
    pThis = 0;
    bRunning = false;
}

namespace BSSystemFileStreamer {

Streamer::StreamerThread::~StreamerThread() {}

void Streamer::StreamerThread::SetOwner(Streamer *apThis) {
    pThis = apThis;
}

}  // namespace BSSystemFileStreamer

BSSystemFileStreamer::Streamer::ControlThread::ControlThread() {
}

BSSystemFileStreamer::Streamer::PhysicalReadThread::PhysicalReadThread() {
}

namespace BSSystemFileStreamer {

unsigned __int64 Streamer::GetFileVersion(unsigned int auiID) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(FileVersionProtect);
    return FileVersionA[auiID];
}

}  // namespace BSSystemFileStreamer

BSSystemFileStreamer::Streamer::~Streamer() {
    Enable(false);
}

BSEventFlag *BSSystemFileStreamer::Streamer::GetThreadEventFlag() {
    return static_cast<BSEventFlag *>(TlsGetValue(ThreadEventTls));
}

BSEventFlag *BSSystemFileStreamer::Streamer::SetThreadEventFlag(BSEventFlag *apEventFlag) {
    BSEventFlag *presult = static_cast<BSEventFlag *>(TlsGetValue(ThreadEventTls));
    TlsSetValue(ThreadEventTls, apEventFlag);
    return presult;
}

namespace BSSystemFileStreamer {

void Streamer::QueryHitMissStats(unsigned __int64 &aHit, unsigned __int64 &aMiss, unsigned __int64 &aPinHit, unsigned __int64 &aPinMiss) {
    aHit = ServicedFromCache - Misses;
    aMiss = Misses;
    aPinHit = PinHits.Get();
    aPinMiss = PinMisses.Get();
}

}  // namespace BSSystemFileStreamer

bool BSSystemFileStreamer::Streamer::Request(const BSSystemFile *apFile, const BSSystemFileStreamer::ID &arID, void *apBuffer,
    unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int *apSignal, unsigned __int64 *apRead,
    bool abCache, BSEventFlag *apEventFlag) {
    bool bcancache = arID != 0xFFFFFFFF;
    if (!(!bcancache && !apBuffer)) {
        unsigned int retries = 0;
        ControlRequest *preq = pControlRequestQueue->AllocObject();
        if (!preq) {
            ControlHasWork.Signal();
            do {
                if (retries < 10000) {
                    ++retries;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                preq = pControlRequestQueue->AllocObject();
            } while (!preq);
        }
        preq->pFile = apFile;
        preq->pEventFlag = apEventFlag;
        preq->pDest = apBuffer;
        preq->uiSize = aSize;
        preq->uiOffset = aOffset;
        preq->puiSignal = apSignal;
        preq->puiRead = apRead;
        preq->uiPriority = aPriority;
        unsigned int id = arID;
        preq->pRight = 0;
        preq->pLeft = 0;
        preq->uiID = id;
        preq->bCache = bcancache && abCache;
        pControlRequestQueue->Produce(preq);
        return true;
    } else {
        return false;
    }
}

namespace BSSystemFileStreamer {

void Streamer::Signal() {
    ControlHasWork.Signal();
}

}  // namespace BSSystemFileStreamer

bool BSSystemFileStreamer::Streamer::ReadAtAsync(const BSSystemFile *apFile, const BSSystemFileStreamer::ID &arID, void *apBuffer,
    unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int *apSignal,
    unsigned int &arSignalsToWait, unsigned __int64 *apRead, bool abCache, BSEventFlag *apEventFlag) {
    bool bresult = Request(apFile, arID, apBuffer, aSize, aOffset, aPriority, apSignal, arSignalsToWait, apRead, abCache, apEventFlag);
    if (bresult && *apSignal != arSignalsToWait)
        ControlHasWork.Signal();
    return bresult;
}

void BSSystemFileStreamer::Streamer::RequestUncache(bool abBlock) {
    if (!bEnabled)
        return;
    unsigned int uiSpin = 0;
    __int64 uiRequestID = BSAtomicIncrement(uiUncacheRequestID);
    ControlHasWork.Signal();
    if (abBlock) {
        while (uiRequestID > uiUncachedHandledID) {
            if (uiSpin < 10000) {
                ++uiSpin;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
    }
}

void BSSystemFileStreamer::Streamer::WaitInactive(unsigned int aWaitTimeMS) {
    BSAutoLock<BSCriticalSection> l(SignalWaitLock);
    ControlHasWork.Signal();
    ControlEndPhase.Wait(aWaitTimeMS, false);
}

void BSSystemFileStreamer::Streamer::WaitOnSignalCount(volatile const unsigned int *apSignal, unsigned int aSignalCount, bool abCached,
    BSEventFlag *apEventFlag) {
    if (apEventFlag) {
        if (*apSignal < aSignalCount) {
            ControlHasWork.Signal();
            while (*apSignal < aSignalCount)
                apEventFlag->Wait(0xFFFFFFFF, false);
        }
    } else if (abCached) {
        while (*apSignal < aSignalCount) {
            BSAutoLock<BSCriticalSection> l(SignalWaitLock);
            if (*apSignal < aSignalCount) {
                if (!bSignaledForWait) {
                    bSignaledForWait = true;
                    ControlHasWork.Signal();
                }
                ControlEndPhase.Wait(BSSystemFileStreamer::SignalCountWaitMS, false);
            }
        }
    } else {
        unsigned int spins = 0;
        while (*apSignal < aSignalCount) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
    }
}

namespace BSSystemFileStreamer {

void Streamer::SetThreadAffinityEnabled(bool aEnabled) {}

}  // namespace BSSystemFileStreamer

BSSystemFileStreamer::Entry **BSSystemFileStreamer::Streamer::FindSlot(unsigned int auiID, unsigned __int64 auiPageNo) {
    Entry **ppresult = 0;
    if (auiID == 0xFFFFFFFF)
        return ppTombstoneSlot;
    char found = '\0';
    unsigned __int64 index = auiPageNo & 0x3FFF;
    unsigned __int64 count = 16384;
    do {
        if (found)
            return ppresult;
        Entry *entry = CacheTable[index];
        if (!entry) {
            if (!ppresult)
                ppresult = &CacheTable[index];
            found = 1;
        } else if (entry == pTombstone) {
            if (!ppresult)
                ppresult = &CacheTable[index];
        } else if (entry->uiID == auiID && entry->uiPageNo == auiPageNo) {
            ppresult = &CacheTable[index];
            found = 1;
        }
        index = 5 * index + 1 & 0x3FFF;
    } while (--count);
    return ppresult;
}

namespace BSSystemFileStreamer {

void Streamer::RemoveEntryFromQueue(Entry *&arpQueue, Entry *apEntry) {
    Entry *pRight = apEntry->pRight;
    if (pRight == apEntry) {
        BSASSERT(1762, apEntry == arpQueue, "Should be removing only entry.");
        arpQueue = 0;
    } else {
        if (apEntry == arpQueue)
            arpQueue = pRight;
        pRight->pLeft = apEntry->pLeft;
        apEntry->pLeft->pRight = pRight;
    }
}

void Streamer::MakeHot(Entry *apEntry) {
    ++HotEntryCount;
    if (pOldestHot) {
        apEntry->pRight = pOldestHot;
        apEntry->pLeft = pOldestHot->pLeft;
        pOldestHot->pLeft->pRight = apEntry;
        pOldestHot->pLeft = apEntry;
        if (apEntry->uiTotalBytes == 0)
            pOldestHot = apEntry;
    } else {
        apEntry->pRight = apEntry;
        apEntry->pLeft = apEntry;
        pOldestHot = apEntry;
    }
    apEntry->IsHot = 1;
}

}  // namespace BSSystemFileStreamer

void BSSystemFileStreamer::Streamer::UpdateFileVersion(const BSSystemFileStreamer::ID &arFileID) {
    if (arFileID != 0xFFFFFFFF) {
        BSReadWriteLock *pReadWriteLock = &FileVersionProtect;
        pReadWriteLock->LockForRead();
        unsigned __int64 *pData = &FileVersionA[arFileID];
        BSAtomicIncrement(FileVersionA[arFileID]);
        if (pReadWriteLock)
            pReadWriteLock->UnlockRead();
    }
}

unsigned int BSSystemFileStreamer::Streamer::ControlThread::ThreadProc() {
    if (pThis) {
        bRunning = true;
        pThis->RunControl();
        bRunning = false;
    }
    return 0;
}

unsigned int BSSystemFileStreamer::Streamer::PhysicalReadThread::ThreadProc() {
    if (pThis) {
        bRunning = true;
        pThis->RunPhysicalRead();
        bRunning = false;
    }
    return 0;
}

BSSystemFileStreamer::ID::~ID() {
}

namespace BSSystemFileStreamer {

AsyncParams &AsyncParams::Reset(unsigned int aPriority, bool abCache) {
    if (pEventFlag)
        pEventFlag->Reset();
    uiPriority = aPriority;
    uiRead = 0;
    uiSignalsToWait = 0;
    uiSignal = 0;
    bCache = abCache;
    return *this;
}

void Enable(bool abEnable) {
    BSTSingletonImplicit<Streamer>::QInstance().Enable(abEnable);
}

void UncacheAll(bool abBlock) {
    BSTSingletonImplicit<Streamer>::QInstance().RequestUncache(abBlock);
}

void GetIDForPath(ID &arID, const BSFixedString &arPath) {
    BSTSingletonImplicit<Streamer>::QInstance().RegisterPath(arID, arPath);
}

void GetIDForPath(ID &arID, const char *apPath) {
    BSTSingletonImplicit<Streamer>::QInstance().RegisterPath(arID, BSFixedString(apPath));
}

void WaitOnSignalCount(volatile unsigned int *apSignal, unsigned int aSignalCount, bool abCached, BSEventFlag *apEventFlag) {
    BSTSingletonImplicit<Streamer>::QInstance().WaitOnSignalCount(apSignal, aSignalCount, abCached, apEventFlag);
}

void EnableBulkLoading(bool abEnable) {
}

}  // namespace BSSystemFileStreamer
