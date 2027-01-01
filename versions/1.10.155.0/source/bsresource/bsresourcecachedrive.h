#pragma once
#include "bscore/bssemaphore.h"
#include "bscore/bstarray.h"
#include "bscore/bsthread.h"
#include "bsresource/bsresourcecachedrive.local.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcelocation.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class ScrapHeap;
template <class T> class BSTArrayIterator;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class AsyncFunctor; class AsyncStream; class CacheDrive; class CacheEvent; class LocationTraverser; class LooseFileLocation; class Stream; struct Info; }

namespace BSResource {

class ICacheDriveOp : public BSIntrusiveRefCounted {
public:
    virtual ~ICacheDriveOp();
private:
    virtual void OnValid(BSResource::CacheDrive &) = 0;
    virtual void OnInit(BSResource::CacheDrive &) = 0;
    virtual void OnPacketWrite(BSResource::CacheDrive &, unsigned __int64) = 0;
    virtual void OnComplete(BSResource::CacheDrive &) = 0;
    virtual void OnError(BSResource::CacheDrive &) = 0;
};

enum CacheEventType {
    ADDOP,
    COPIED,
    PAUSED,
    SETTARGET,
    ALLDONE,
};

class CacheEvent {
    CacheEvent(const BSResource::CacheEvent &);
    CacheEvent();
public:
    CacheEvent(BSResource::CacheEventType aeType, const BSFixedString &arFile, float afValue, const BSFixedString &arStringValue) :
        eType(aeType),
        rFileName(arFile),
        fValue(afValue),
        rStringValue(arStringValue) {
    }
private:
    BSResource::CacheEvent & operator=(const BSResource::CacheEvent &);
public:
    BSResource::CacheEventType eType;
    const BSFixedString &rFileName;
    float fValue;
    const BSFixedString &rStringValue;
};

class CacheDrive : public BSResource::Location {
public:
    struct CacheContext;
    class Task;

    struct ValidateContext {
    private:
        ValidateContext(const BSResource::CacheDrive::ValidateContext &);
    public:
        ValidateContext(BSResource::CacheDrive &arCacheDrive, const BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> &arspTask, unsigned int auiInitialTargetPriority);
        BSResource::LooseFileLocation *AllocatePartition(unsigned __int64 auiSize);
        bool GetShouldValidate() const;
        void PostValidate();
        bool ValidateTask(const BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> &arspTask);
    private:
        void InitPartitionInfo();
        const BSResource::CacheDrive::ValidateContext & operator=(const BSResource::CacheDrive::ValidateContext &);
    public:
        static const unsigned int uiMaxValidPartitions;
    private:
        unsigned __int64 uiPartitionFreeSpace[2];
        BSResource::LooseFileLocation *pPartitionsA[2];
    public:
        BSResource::CacheDrive &rCacheDrive;
        unsigned __int64 uiTotalSize;
        unsigned __int64 uiInitialTargetPriority;
        bool bFullyCached;
    private:
        unsigned int uiNumPartitions;
    };
    class Op : public BSResource::ICacheDriveOp {
        friend class BSResource::CacheDrive::Task;
        Op(const BSResource::CacheDrive::Op &);
        Op();
    public:
        Op(const BSFixedString &arPath, BSResource::Location &arSource);
        virtual ~Op();
    protected:
        const BSFixedString &QPath() const { return Path; }
        BSResource::LooseFileLocation *QDestination() const;
    private:
        virtual void OnValid(BSResource::CacheDrive &);
        virtual void OnInit(BSResource::CacheDrive &);
        virtual void OnPacketWrite(BSResource::CacheDrive &, unsigned __int64);
        virtual void OnComplete(BSResource::CacheDrive &);
        virtual void OnError(BSResource::CacheDrive &);
        const BSResource::CacheDrive::Op & operator=(const BSResource::CacheDrive::Op &);
        unsigned __int64 uiFileSize;
        BSFixedString Path;
        BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncSource;
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spSource;
        BSResource::Location *pSourceLocation;
        BSResource::LooseFileLocation *pDestLocation;
        unsigned int uiPriority;
    };
    class Task : public BSIntrusiveRefCounted {
    public:
        struct OpSortFunctor {
            int operator()(const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> &arspOp0, const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> &arspOp1) const;
        };
        typedef BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> OpContainer;
        typedef BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> > OpIterator;
        virtual ~Task() {}
        virtual void OnBeginInitial(unsigned int, volatile unsigned int *);
    private:
        virtual void OnAccumulateTotalsComplete();
        virtual void OnValidateFilesComplete(unsigned __int64);
        virtual void OnValidateSpaceComplete();
        virtual void OnUpdateTotalProcessed(unsigned __int64);
        virtual void OnBeginCaching();
        virtual void OnInitialCachingComplete();
    public:
        Task(const char *apCleanFilesList);
        void AccumulateTotals(unsigned __int64 &arRunningTotal);
        void CleanFilesFromDrive(BSResource::CacheDrive::ValidateContext &arCtx);
        bool ValidateFiles(BSResource::CacheDrive::ValidateContext &arCtx);
        bool ValidateSpace(BSResource::CacheDrive::ValidateContext &arCtx);
        void Cache(BSResource::CacheDrive::CacheContext &arCtx);
        void AddOp(const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> &arspOp, unsigned int auiPriority);
        bool QCancelled() const;
        unsigned int QMaxPacketAlign() const;
        unsigned int QMaxBufferSize() const { return uiMaximumBufferSize; }
        void Cancel() { bCancel = true; }
        void InitialCachingComplete();
    private:
        void BeginCaching();
        void UpdateTotalProcessed(unsigned __int64 auiAmountCached);
        static bool InfoEqual(const BSResource::Info &arLhs, const BSResource::Info &arRhs);
        static void OnValid(const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> &arspOp, BSResource::CacheDrive &arCacheDrive);
        BSResource::ErrorCode CopyStreamASync(BSResource::CacheDrive::CacheContext &arCtx, const BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arspDest, const BSResource::AsyncFunctor &arFunctor, const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> &arspOp);
        void SortOps();
        static BSResource::ErrorCode SetDestStreamSize(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arStream, unsigned __int64 auiSize);
        BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Ops;
        const char *pCleanFilesList;
        unsigned int uiMaximumPacketAlign;
        unsigned int uiMaximumBufferSize;
        bool bCancel;
        bool bInitialCachingCompleted;
    };
    struct CacheContext {
    private:
        CacheContext(const BSResource::CacheDrive::CacheContext &);
        CacheContext();
    public:
        CacheContext(BSResource::CacheDrive &arCacheDrive, volatile unsigned int &arPauseFlags, const BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> &arspTask, unsigned int auiInitialTargetPriority, unsigned int &aruiCurrentPriority);
        ~CacheContext();
        void SetCurrentPriority(unsigned int auiPriority);
        void TestProgress();
    private:
        const BSResource::CacheDrive::CacheContext & operator=(const BSResource::CacheDrive::CacheContext &);
    public:
        BSResource::CacheDrive &rCacheDrive;
        ScrapHeap *pScrapHeap;
        void *pBuffer;
        unsigned int uiBufferSize;
        BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> spTask;
        unsigned int uiInitialTargetPriority;
        unsigned int &ruiCurrentPriority;
        BSResource::CachePauseEvent PauseEvent;
        BSResource::PauseBlockMutex BlockingMutex;
        volatile unsigned int &ruiPauseFlags;
    };
    class Impl : public BSIntrusiveRefCounted, public BSThread {
    public:
        enum State {
            ACTIVE,
            PAUSING,
            PAUSED,
            RESUMING,
            EXITED,
        };
        Impl(BSResource::CacheDrive &arOwner, const BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> &arspTask, unsigned int auiInitialTargetPriority);
        virtual ~Impl();
        void Begin();
        void Pause(bool abBlocking);
        void Resume();
        void Exit();
        virtual unsigned int ThreadProc();
        bool QExited() const;
        void WaitExit();
    private:
        BSResource::CacheDrive &rOwner;
        BSSemaphore ExitSema;
        BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> spTask;
        volatile unsigned int uiState;
        unsigned int uiInitialTargetPriority;
        unsigned int uiCurrentPriority;
        BSResource::CachePauseEvent PauseEvent;
        BSResource::PauseBlockMutex BlockingMutex;
        volatile unsigned int uiPauseFlags;
        bool bBlocked;
    };
    typedef BSTSmartPointer<BSResource::CacheDrive::Impl, BSTSmartPointerIntrusiveRefCount> ImplSmartPtr;
    typedef BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> OpSmartPtr;
    typedef BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> TaskSmartPtr;
    static void Message(const char *apLogMessage);
    static void VMessage(const char *apLogMessage, ...);
    CacheDrive(unsigned int auiMinimumAsyncPacketSize, bool abAsyncSupported, bool abClearOnStartup);
    CacheDrive(bool abClearOnStartup);
    virtual ~CacheDrive();
    bool RegisterTask(const BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> &arspTask, unsigned int auiPriority);
    void Pause(bool abBlocking);
    void Resume();
    void Exit();
    void FlushCache();
    bool QAvailable() const;
    unsigned int GetPartitionInfo(BSResource::LooseFileLocation **apPartitionDestA, unsigned int auiMaxPartitions);
    unsigned int QNumPartitions() const;
    BSResource::LooseFileLocation *QPartition(unsigned int auiPartition) const;
    bool GetIsLocationCacheDrivePartition(const BSResource::Location *apLocation) const;
private:
    virtual BSResource::ErrorCode DoCreateStream(const char *apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspResult, BSResource::Location *&arpLocation, bool abWritable, BSResource::LocationTraverser *apTraverser);
    virtual BSResource::ErrorCode DoCreateAsyncStream(const char *apPath, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arspResult, BSResource::Location *&arpLocation, bool abWritable, BSResource::LocationTraverser *apTraverser);
    virtual BSResource::ErrorCode DoTraversePrefix(const char *apPrefix, BSResource::LocationTraverser &arTraverser);
    virtual BSResource::ErrorCode DoGetInfo(const char *apPath, BSResource::Info &arResult, BSResource::Location *&apTraverser);
    virtual BSResource::ErrorCode DoGetInfo(const char *apPath, BSResource::Info &arResult, BSResource::LocationTraverser *apTraverser);
    virtual BSResource::ErrorCode DoDelete(const char *apPath);
    virtual unsigned int DoGetMinimumAsyncPacketSize() const;
    BSResource::ErrorCode CreateStreamInternal(const char *apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspResult, BSResource::LooseFileLocation *&arpLocation);
    static bool SetupDrive(bool);
    bool GetShouldValidate(unsigned __int64);
    void PostValidate(unsigned __int64);
public:
    static const unsigned int PRIORITY_LOWEST;
#ifdef BETAVERSION
    static bool bShowFileCachingOutput;
#endif
private:
    BSTSmartPointer<BSResource::CacheDrive::Impl, BSTSmartPointerIntrusiveRefCount> spImpl;
    unsigned int uiMinimumAsyncPacketSize;
    BSResource::LooseFileLocation *pPartitions;
    unsigned int uiNumPartitions;
    bool bAsyncSupported;
    bool bAvailable;
};

}  // namespace BSResource
