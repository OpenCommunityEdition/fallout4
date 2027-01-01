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
    Entry *pLeft;
    Entry *pRight;
    unsigned __int64 uiPageNo;
    unsigned __int64 uiTotalBytes;
    Entry **ppTableSlot;
    void *pBuffer;
    ControlRequest *pWaiting;
    unsigned __int64 uiFileVersion;
    Entry *pReloadRight;
#ifdef BETAVERSION
    unsigned __int64 LastTouchTime;
#endif
    unsigned int uiID;
    volatile unsigned int uiBusy;
    BSTAtomicValue<unsigned int> PinCtrl;
    BSTAtomicValue<unsigned int> Referenced;
    unsigned int IsHot;
};

namespace ControlRequestTree {

struct Node {
    bool IsBlack() const;
    bool IsRed() const;
    void SetBlack(bool abBlack);
    void SetRed(bool abRed);
    ControlRequest *QParent() const;
    void SetParent(ControlRequest *apParent);
    ControlRequest *QLeftChild() const;
    ControlRequest *QRightChild() const;
    void SetLeftChild(ControlRequest *apChild);
    void SetRightChild(ControlRequest *apChild);
    ControlRequest **QRootPtr() const;
    void SetRootPtr(ControlRequest **appRoot);
    static const unsigned __int64 BlackBitMaskC;
    ControlRequest *pLeft;
    ControlRequest *pRight;
    ControlRequest **ppRoot;
    unsigned __int64 ParentAndBlack;
};

}

struct ControlRequest {
    ControlRequestTree::Node TRPrio;
    ControlRequestTree::Node TRFile;
    BSEventFlag *pEventFlag;
    unsigned __int64 uiSize;
    unsigned __int64 uiOffset;
    ControlRequest *pLeft;
    ControlRequest *pRight;
    const BSSystemFile *pFile;
    volatile unsigned int *puiSignal;
    unsigned __int64 *puiRead;
    void *pDest;
    unsigned int uiID;
    unsigned int uiPriority;
    unsigned int ArrivalID;
    bool bCache;
    bool bFileTreeNode;
};

namespace ControlRequestTree {

template <class T>
struct TAccess {
    static bool IsBlack(const ControlRequest *apReq);
    static bool IsRed(const ControlRequest *apReq);
    static void SetBlack(ControlRequest *apReq, bool abBlack);
    static void SetRed(ControlRequest *apReq, bool abRed);
    static ControlRequest *QParent(const ControlRequest *apReq);
    static void SetParent(ControlRequest *apReq, ControlRequest *apParent);
    static ControlRequest *QLeftChild(const ControlRequest *apReq);
    static void SetLeftChild(ControlRequest *apReq, ControlRequest *apChild);
    static ControlRequest *QRightChild(const ControlRequest *apReq);
    static void SetRightChild(ControlRequest *apReq, ControlRequest *apChild);
    static ControlRequest **QRootPtr(const ControlRequest *apReq);
    static void SetRootPtr(ControlRequest *apReq, ControlRequest **appRoot);
};

struct PrioAccessNode {
    static Node &QNode(ControlRequest *apReq);
    static const Node &QNode(const ControlRequest *apReq);
};

struct PrioAccess : public TAccess<PrioAccessNode> {
    static unsigned __int64 QKey(const ControlRequest *apReq);
    static unsigned __int64 QMaxKeyValue();
};

struct FileKey {
    FileKey(const FileKey &);
    FileKey(unsigned int aFileID, unsigned __int64 aOffset);
    FileKey();
    const FileKey &operator=(const FileKey &aRhs);
    bool operator==(const FileKey &aRhs) const;
    bool operator>(const FileKey &aRhs) const;
    bool operator<(const FileKey &aRhs) const;
    bool operator!=(const FileKey &aRhs) const;
    bool operator>=(const FileKey &aRhs) const;
    bool operator<=(const FileKey &) const;
    unsigned __int64 Offset;
    unsigned int FileID;
};

struct FileAccessNode {
    static Node &QNode(ControlRequest *apReq);
    static const Node &QNode(const ControlRequest *apReq);
};

struct FileAccess : public TAccess<FileAccessNode> {
    static FileKey QKey(const ControlRequest *apReq);
    static FileKey QMaxKeyValue();
};

}

struct PhysicalRequest {
    unsigned __int64 uiOffset;
    const BSSystemFile *pFile;
    Entry *pEntry;
    ControlRequest *pReq;
    unsigned int uiID;
};

class Streamer : public BSTSingletonImplicit<Streamer> {
public:
    class StreamerThread : public BSThread {
    public:
        StreamerThread();
        virtual ~StreamerThread();
        void SetOwner(Streamer *apThis);
        bool QRunning() const;
    protected:
        Streamer *pThis;
        volatile bool bRunning;
    };
    class ControlThread : public StreamerThread {
    public:
        ControlThread();
        virtual unsigned int ThreadProc();
    };
    class PhysicalReadThread : public StreamerThread {
    public:
        PhysicalReadThread();
        virtual unsigned int ThreadProc();
    };
    typedef BSCriticalSection LockType;
    typedef BSAutoLock<BSCriticalSection, BSAutoLockDefaultPolicy> AutoLockType;
    typedef BSTLocklessQueue::ObjMultiProdCons<ControlRequest, 8192, 0> ControlRequestQueueType;
    typedef BSTLocklessQueue::ObjSingleProdCons<PhysicalRequest, 4> PhysicalRequestQueueType;
    typedef BSTLocklessQueue::PtrSingleProdCons<Entry, 8192> CompletedPhysicalQueueType;
    typedef BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> MapType;
    virtual ~Streamer();
private:
    unsigned __int64 GetFileVersion(unsigned int auiID);
public:
    Streamer();
    bool QEnabled() const;
    void Enable(bool abEnable);
    BSEventFlag *GetThreadEventFlag();
    BSEventFlag *SetThreadEventFlag(BSEventFlag *apEventFlag);
    void QueryHitMissStats(unsigned __int64 &aHit, unsigned __int64 &aMiss, unsigned __int64 &aPinHit, unsigned __int64 &aPinMiss);
    void RegisterPath(ID &arID, const BSFixedString &arPath);
    bool Request(const BSSystemFile *apFile, const ID &arID, void *apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, AsyncParams &arParams);
    bool Request(const BSSystemFile *apFile, const ID &arID, void *apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int *apSignal, unsigned int &arSignalsToWait, unsigned __int64 *apRead, bool abCache, BSEventFlag *apEventFlag);
    bool Request(const BSSystemFile *apFile, const ID &arID, void *apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int *apSignal, unsigned __int64 *apRead, bool abCache, BSEventFlag *apEventFlag);
    bool RequestAt(const BSSystemFile *apFile, const ID &arID, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag *apEventFlag);
    Entry *AcquirePinnedEntry(const ID &arID, unsigned __int64 aOffset, unsigned __int64 aFileVersion);
    void ReleasePinnedEntry(Entry *apEntry);
    void Signal();
    bool ReadAtAsync(const BSSystemFile *apFile, const ID &arID, void *apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int *apSignal, unsigned int &arSignalsToWait, unsigned __int64 *apRead, bool abCache, BSEventFlag *apEventFlag);
    bool ReadAtAsync(const BSSystemFile *apFile, const ID &arID, void *apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, AsyncParams &arParams);
    bool ReadAt(const BSSystemFile *apFile, const ID &arID, void *apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, AsyncParams &arParams);
    void RequestUncache(bool abBlock);
    void WaitInactive(unsigned int aWaitTimeMS);
    void WaitOnSignalCount(const volatile unsigned int *apSignal, unsigned int aSignalCount, bool abCached, BSEventFlag *apEventFlag);
    void SetThreadAffinityEnabled(bool aEnabled);
private:
    ControlRequest *FindBestRequest(unsigned int aLastID, unsigned __int64 aLastFileOffset);
    Entry *GetEntry(unsigned int aID, unsigned __int64 aPageNo, Entry **appTableSlot);
    Entry **FindSlot(unsigned int auiID, unsigned __int64 auiPageNo);
    void Schedule(ControlRequest *apReq);
    ControlRequest *Unschedule(ControlRequest *apReq);
    void ReleaseRequest(ControlRequest *&apReq);
    bool ServiceRequestFromCache(ControlRequest *&apReq, Entry *apEntry);
    unsigned int ServiceRequestsFromCache(Entry *apEntry);
    void RemoveEntryFromQueue(Entry *&arpQueue, Entry *apEntry);
    bool UpdateEntryFileVersion(Entry *apEntry);
    void MakeHot(Entry *apEntry);
    void MakeEvictable(Entry *apEntry);
public:
    void RunControl();
    void RunPhysicalRead();
    void UpdateFileVersion(const ID &arFileID);
private:
    static const unsigned int InvalidFileIDC;
    BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> RegisteredPaths;
    BSTArray<unsigned __int64, BSTArrayHeapAllocator> FileVersionA;
    BSReadWriteLock FileVersionProtect;
    ControlThread Control;
    PhysicalReadThread PhysicalRead;
    BSEventFlag ControlHasWork;
    BSEventFlag PhysicalHasWork;
    BSEventFlag ControlEndPhase;
    BSCriticalSection RegisterProtect;
    BSCriticalSection EnableProtect;
    BSCriticalSection SignalWaitLock;
    unsigned __int64 ServicedFromCache;
    unsigned __int64 Misses;
    BSTAtomicValue<unsigned __int64> PinHits;
    BSTAtomicValue<unsigned __int64> PinMisses;
    volatile unsigned __int64 uiUncacheRequestID;
    volatile unsigned __int64 uiUncachedHandledID;
    BSTLocklessQueue::ObjMultiProdCons<ControlRequest, 8192, 0> *pControlRequestQueue;
    BSTLocklessQueue::ObjSingleProdCons<PhysicalRequest, 4> *pPhysicalRequestQueue;
    BSTLocklessQueue::PtrSingleProdCons<Entry, 8192> *pCompletedPhysicalQueue;
    Entry *Entries;
    Entry **CacheTable;
    Entry *pAlloc;
    Entry *pAllocEnd;
    Entry *pTombstone;
    Entry **ppTombstoneSlot;
    Entry *pOldestEntry;
    Entry *pOldestHot;
    void *pPageMemAddr;
    char *pPageMemAlloc;
    char *pPageMemEnd;
    ControlRequest *pActiveControl;
    ControlRequest *pPrioTree;
    ControlRequest *pLowestPrio;
    ControlRequest *pFileTree;
    unsigned int uiCurrentID;
    unsigned int ThreadEventTls;
    unsigned int HotEntryCount;
    volatile bool bRun;
    volatile bool bEnabled;
    volatile bool bSignaledForWait;
#ifdef BETAVERSION
public:
    void QueryEntryTouch(BSTArray<unsigned __int64> &arTouchA);
#endif
};

}
