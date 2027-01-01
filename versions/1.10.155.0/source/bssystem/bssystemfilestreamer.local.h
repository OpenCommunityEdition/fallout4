#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bseventflags.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthread.h"
#include "bscore/bstsingleton.h"

class BSEventFlag;
class BSFixedString;
class BSSystemFile;
class BSTArrayHeapAllocator;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSAutoLock;
template <class T> struct BSAutoLockDefaultPolicy;
namespace BSSystemFileStreamer { class Streamer; struct AsyncParams; struct ControlRequest; struct Entry; struct ID; struct PhysicalRequest; }
namespace BSSystemFileStreamer { namespace ControlRequestTree { struct FileAccessNode; struct FileKey; struct Node; struct PrioAccessNode; }}
namespace BSTLocklessQueue { template <class T, int U, int V> class ObjMultiProdCons; template <class T, int U> class ObjSingleProdCons; template <class T, int U> class PtrSingleProdCons; }

namespace BSSystemFileStreamer {

struct Entry {
    Entry();
    ~Entry();
    BSSystemFileStreamer::Entry * pLeft;  // 0x0
    BSSystemFileStreamer::Entry * pRight;  // 0x8
    unsigned __int64 uiPageNo;  // 0x10
    unsigned __int64 uiTotalBytes;  // 0x18
    BSSystemFileStreamer::Entry ** ppTableSlot;  // 0x20
    void * pBuffer;  // 0x28
    BSSystemFileStreamer::ControlRequest * pWaiting;  // 0x30
    unsigned __int64 uiFileVersion;  // 0x38
    BSSystemFileStreamer::Entry * pReloadRight;  // 0x40
    unsigned int uiID;  // 0x48
    volatile unsigned int uiBusy;  // 0x4c
    BSTAtomicValue<unsigned int> PinCtrl;  // 0x50
    BSTAtomicValue<unsigned int> Referenced;  // 0x54
    unsigned int IsHot;  // 0x58
};

namespace ControlRequestTree {

struct Node {
    bool IsBlack() const;
    bool IsRed() const;
    void SetBlack(bool abBlack);
    void SetRed(bool abRed);
    BSSystemFileStreamer::ControlRequest * QParent() const;
    void SetParent(BSSystemFileStreamer::ControlRequest * apParent);
    BSSystemFileStreamer::ControlRequest * QLeftChild() const;
    BSSystemFileStreamer::ControlRequest * QRightChild() const;
    void SetLeftChild(BSSystemFileStreamer::ControlRequest * apChild);
    void SetRightChild(BSSystemFileStreamer::ControlRequest * apChild);
    BSSystemFileStreamer::ControlRequest ** QRootPtr() const;
    void SetRootPtr(BSSystemFileStreamer::ControlRequest ** appRoot);
    static const unsigned __int64 BlackBitMaskC;
    BSSystemFileStreamer::ControlRequest * pLeft;  // 0x0
    BSSystemFileStreamer::ControlRequest * pRight;  // 0x8
    BSSystemFileStreamer::ControlRequest ** ppRoot;  // 0x10
    unsigned __int64 ParentAndBlack;  // 0x18
};

}  // namespace ControlRequestTree

struct ControlRequest {
    BSSystemFileStreamer::ControlRequestTree::Node TRPrio;  // 0x0
    BSSystemFileStreamer::ControlRequestTree::Node TRFile;  // 0x20
    BSEventFlag * pEventFlag;  // 0x40
    unsigned __int64 uiSize;  // 0x48
    unsigned __int64 uiOffset;  // 0x50
    BSSystemFileStreamer::ControlRequest * pLeft;  // 0x58
    BSSystemFileStreamer::ControlRequest * pRight;  // 0x60
    const BSSystemFile * pFile;  // 0x68
    volatile unsigned int * puiSignal;  // 0x70
    unsigned __int64 * puiRead;  // 0x78
    void * pDest;  // 0x80
    unsigned int uiID;  // 0x88
    unsigned int uiPriority;  // 0x8c
    unsigned int ArrivalID;  // 0x90
    bool bCache;  // 0x94
    bool bFileTreeNode;  // 0x95
};

namespace ControlRequestTree {

template <class T>
struct TAccess {
    static bool IsBlack(const BSSystemFileStreamer::ControlRequest * apReq);
    static bool IsRed(const BSSystemFileStreamer::ControlRequest * apReq);
    static void SetBlack(BSSystemFileStreamer::ControlRequest * apReq, bool abBlack);
    static void SetRed(BSSystemFileStreamer::ControlRequest * apReq, bool abRed);
    static BSSystemFileStreamer::ControlRequest * QParent(const BSSystemFileStreamer::ControlRequest * apReq);
    static void SetParent(BSSystemFileStreamer::ControlRequest * apReq, BSSystemFileStreamer::ControlRequest * apParent);
    static BSSystemFileStreamer::ControlRequest * QLeftChild(const BSSystemFileStreamer::ControlRequest * apReq);
    static void SetLeftChild(BSSystemFileStreamer::ControlRequest * apReq, BSSystemFileStreamer::ControlRequest * apChild);
    static BSSystemFileStreamer::ControlRequest * QRightChild(const BSSystemFileStreamer::ControlRequest * apReq);
    static void SetRightChild(BSSystemFileStreamer::ControlRequest * apReq, BSSystemFileStreamer::ControlRequest * apChild);
    static BSSystemFileStreamer::ControlRequest ** QRootPtr(const BSSystemFileStreamer::ControlRequest * apReq);
    static void SetRootPtr(BSSystemFileStreamer::ControlRequest * apReq, BSSystemFileStreamer::ControlRequest ** appRoot);
};

struct PrioAccessNode {
    static BSSystemFileStreamer::ControlRequestTree::Node & QNode(BSSystemFileStreamer::ControlRequest * apReq);
    static const BSSystemFileStreamer::ControlRequestTree::Node & QNode(const BSSystemFileStreamer::ControlRequest * apReq);
};

struct PrioAccess : public BSSystemFileStreamer::ControlRequestTree::TAccess<BSSystemFileStreamer::ControlRequestTree::PrioAccessNode> {
    static unsigned __int64 QKey(const BSSystemFileStreamer::ControlRequest * apReq);
    static unsigned __int64 QMaxKeyValue();
};

struct FileKey {
    FileKey(const BSSystemFileStreamer::ControlRequestTree::FileKey &);
    FileKey(unsigned int aFileID, unsigned __int64 aOffset);
    FileKey();
    const BSSystemFileStreamer::ControlRequestTree::FileKey & operator=(const BSSystemFileStreamer::ControlRequestTree::FileKey & aRhs);
    bool operator==(const BSSystemFileStreamer::ControlRequestTree::FileKey & aRhs) const;
    bool operator>(const BSSystemFileStreamer::ControlRequestTree::FileKey & aRhs) const;
    bool operator<(const BSSystemFileStreamer::ControlRequestTree::FileKey & aRhs) const;
    bool operator!=(const BSSystemFileStreamer::ControlRequestTree::FileKey & aRhs) const;
    bool operator>=(const BSSystemFileStreamer::ControlRequestTree::FileKey & aRhs) const;
    bool operator<=(const BSSystemFileStreamer::ControlRequestTree::FileKey &) const;
    unsigned __int64 Offset;  // 0x0
    unsigned int FileID;  // 0x8
};

struct FileAccessNode {
    static BSSystemFileStreamer::ControlRequestTree::Node & QNode(BSSystemFileStreamer::ControlRequest * apReq);
    static const BSSystemFileStreamer::ControlRequestTree::Node & QNode(const BSSystemFileStreamer::ControlRequest * apReq);
};

struct FileAccess : public BSSystemFileStreamer::ControlRequestTree::TAccess<BSSystemFileStreamer::ControlRequestTree::FileAccessNode> {
    static BSSystemFileStreamer::ControlRequestTree::FileKey QKey(const BSSystemFileStreamer::ControlRequest * apReq);
    static BSSystemFileStreamer::ControlRequestTree::FileKey QMaxKeyValue();
};

}  // namespace ControlRequestTree

struct PhysicalRequest {
    unsigned __int64 uiOffset;  // 0x0
    const BSSystemFile * pFile;  // 0x8
    BSSystemFileStreamer::Entry * pEntry;  // 0x10
    BSSystemFileStreamer::ControlRequest * pReq;  // 0x18
    unsigned int uiID;  // 0x20
};

class Streamer : public BSTSingletonImplicit<BSSystemFileStreamer::Streamer> {
public:
    class StreamerThread : public BSThread {
    public:
        StreamerThread();
        virtual ~StreamerThread();
        void SetOwner(BSSystemFileStreamer::Streamer * apThis);
        bool QRunning() const;
    protected:
        BSSystemFileStreamer::Streamer * pThis;  // 0x50
        volatile bool bRunning;  // 0x58
    };
    class ControlThread : public BSSystemFileStreamer::Streamer::StreamerThread {
    public:
        ControlThread();
        virtual unsigned int ThreadProc();
    };
    class PhysicalReadThread : public BSSystemFileStreamer::Streamer::StreamerThread {
    public:
        PhysicalReadThread();
        virtual unsigned int ThreadProc();
    };
    typedef BSCriticalSection LockType;
    typedef BSAutoLock<BSCriticalSection, BSAutoLockDefaultPolicy> AutoLockType;
    typedef BSTLocklessQueue::ObjMultiProdCons<BSSystemFileStreamer::ControlRequest, 8192, 0> ControlRequestQueueType;
    typedef BSTLocklessQueue::ObjSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 4> PhysicalRequestQueueType;
    typedef BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::Entry, 8192> CompletedPhysicalQueueType;
    typedef BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> MapType;
    virtual ~Streamer();
private:
    unsigned __int64 GetFileVersion(unsigned int auiID);
public:
    Streamer();
    bool QEnabled() const;
    void Enable(bool abEnable);
    BSEventFlag * GetThreadEventFlag();
    BSEventFlag * SetThreadEventFlag(BSEventFlag * apEventFlag);
    void QueryHitMissStats(unsigned __int64 & aHit, unsigned __int64 & aMiss, unsigned __int64 & aPinHit, unsigned __int64 & aPinMiss);
    void RegisterPath(BSSystemFileStreamer::ID & arID, const BSFixedString & arPath);
    bool Request(const BSSystemFile * apFile, const BSSystemFileStreamer::ID & arID, void * apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, BSSystemFileStreamer::AsyncParams & arParams);
    bool Request(const BSSystemFile * apFile, const BSSystemFileStreamer::ID & arID, void * apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int * apSignal, unsigned int & arSignalsToWait, unsigned __int64 * apRead, bool abCache, BSEventFlag * apEventFlag);
    bool Request(const BSSystemFile * apFile, const BSSystemFileStreamer::ID & arID, void * apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int * apSignal, unsigned __int64 * apRead, bool abCache, BSEventFlag * apEventFlag);
    bool RequestAt(const BSSystemFile * apFile, const BSSystemFileStreamer::ID & arID, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag * apEventFlag);
    BSSystemFileStreamer::Entry * AcquirePinnedEntry(const BSSystemFileStreamer::ID & arID, unsigned __int64 aOffset, unsigned __int64 aFileVersion);
    void ReleasePinnedEntry(BSSystemFileStreamer::Entry * apEntry);
    void Signal();
    bool ReadAtAsync(const BSSystemFile * apFile, const BSSystemFileStreamer::ID & arID, void * apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int * apSignal, unsigned int & arSignalsToWait, unsigned __int64 * apRead, bool abCache, BSEventFlag * apEventFlag);
    bool ReadAtAsync(const BSSystemFile * apFile, const BSSystemFileStreamer::ID & arID, void * apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, BSSystemFileStreamer::AsyncParams & arParams);
    bool ReadAt(const BSSystemFile * apFile, const BSSystemFileStreamer::ID & arID, void * apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, BSSystemFileStreamer::AsyncParams & arParams);
    void RequestUncache(bool abBlock);
    void WaitInactive(unsigned int aWaitTimeMS);
    void WaitOnSignalCount(const volatile unsigned int * apSignal, unsigned int aSignalCount, bool abCached, BSEventFlag * apEventFlag);
    void SetThreadAffinityEnabled(bool aEnabled);
private:
    BSSystemFileStreamer::ControlRequest * FindBestRequest(unsigned int aLastID, unsigned __int64 aLastFileOffset);
    BSSystemFileStreamer::Entry * GetEntry(unsigned int aID, unsigned __int64 aPageNo, BSSystemFileStreamer::Entry ** appTableSlot);
    BSSystemFileStreamer::Entry ** FindSlot(unsigned int auiID, unsigned __int64 auiPageNo);
    void Schedule(BSSystemFileStreamer::ControlRequest * apReq);
    BSSystemFileStreamer::ControlRequest * Unschedule(BSSystemFileStreamer::ControlRequest * apReq);
    void ReleaseRequest(BSSystemFileStreamer::ControlRequest *& apReq);
    bool ServiceRequestFromCache(BSSystemFileStreamer::ControlRequest *& apReq, BSSystemFileStreamer::Entry * apEntry);
    unsigned int ServiceRequestsFromCache(BSSystemFileStreamer::Entry * apEntry);
    void RemoveEntryFromQueue(BSSystemFileStreamer::Entry *& arpQueue, BSSystemFileStreamer::Entry * apEntry);
    bool UpdateEntryFileVersion(BSSystemFileStreamer::Entry * apEntry);
    void MakeHot(BSSystemFileStreamer::Entry * apEntry);
    void MakeEvictable(BSSystemFileStreamer::Entry * apEntry);
public:
    void RunControl();
    void RunPhysicalRead();
    void UpdateFileVersion(const BSSystemFileStreamer::ID & arFileID);
private:
    static const unsigned int InvalidFileIDC;
    BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> RegisteredPaths;  // 0x8
    BSTArray<unsigned __int64, BSTArrayHeapAllocator> FileVersionA;  // 0x38
    BSReadWriteLock FileVersionProtect;  // 0x50
    BSSystemFileStreamer::Streamer::ControlThread Control;  // 0x58
    BSSystemFileStreamer::Streamer::PhysicalReadThread PhysicalRead;  // 0xb8
    BSEventFlag ControlHasWork;  // 0x118
    BSEventFlag PhysicalHasWork;  // 0x120
    BSEventFlag ControlEndPhase;  // 0x128
    BSCriticalSection RegisterProtect;  // 0x130
    BSCriticalSection EnableProtect;  // 0x158
    BSCriticalSection SignalWaitLock;  // 0x180
    unsigned __int64 ServicedFromCache;  // 0x1a8
    unsigned __int64 Misses;  // 0x1b0
    BSTAtomicValue<unsigned __int64> PinHits;  // 0x1b8
    BSTAtomicValue<unsigned __int64> PinMisses;  // 0x1c0
    volatile unsigned __int64 uiUncacheRequestID;  // 0x1c8
    volatile unsigned __int64 uiUncachedHandledID;  // 0x1d0
    BSTLocklessQueue::ObjMultiProdCons<BSSystemFileStreamer::ControlRequest, 8192, 0> * pControlRequestQueue;  // 0x1d8
    BSTLocklessQueue::ObjSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 4> * pPhysicalRequestQueue;  // 0x1e0
    BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::Entry, 8192> * pCompletedPhysicalQueue;  // 0x1e8
    BSSystemFileStreamer::Entry * Entries;  // 0x1f0
    BSSystemFileStreamer::Entry ** CacheTable;  // 0x1f8
    BSSystemFileStreamer::Entry * pAlloc;  // 0x200
    BSSystemFileStreamer::Entry * pAllocEnd;  // 0x208
    BSSystemFileStreamer::Entry * pTombstone;  // 0x210
    BSSystemFileStreamer::Entry ** ppTombstoneSlot;  // 0x218
    BSSystemFileStreamer::Entry * pOldestEntry;  // 0x220
    BSSystemFileStreamer::Entry * pOldestHot;  // 0x228
    void * pPageMemAddr;  // 0x230
    char * pPageMemAlloc;  // 0x238
    char * pPageMemEnd;  // 0x240
    BSSystemFileStreamer::ControlRequest * pActiveControl;  // 0x248
    BSSystemFileStreamer::ControlRequest * pPrioTree;  // 0x250
    BSSystemFileStreamer::ControlRequest * pLowestPrio;  // 0x258
    BSSystemFileStreamer::ControlRequest * pFileTree;  // 0x260
    unsigned int uiCurrentID;  // 0x268
    unsigned int ThreadEventTls;  // 0x26c
    unsigned int HotEntryCount;  // 0x270
    volatile bool bRun;  // 0x274
    volatile bool bEnabled;  // 0x275
    volatile bool bSignaledForWait;  // 0x276
};

}  // namespace BSSystemFileStreamer
