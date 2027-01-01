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
    CacheEvent(BSResource::CacheEventType aeType, const BSFixedString & arFile, float afValue, const BSFixedString & arStringValue);
private:
    BSResource::CacheEvent & operator=(const BSResource::CacheEvent &);
public:
    BSResource::CacheEventType eType;  // 0x0
    const BSFixedString & rFileName;  // 0x8
    float fValue;  // 0x10
    const BSFixedString & rStringValue;  // 0x18
};

class CacheDrive : public BSResource::Location {
public:
    struct ValidateContext {
    private:
        ValidateContext(const BSResource::CacheDrive::ValidateContext &);
    public:
        ValidateContext(BSResource::CacheDrive & arCacheDrive, const BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> & arspTask, unsigned int auiInitialTargetPriority);
        BSResource::LooseFileLocation * AllocatePartition(unsigned __int64 auiSize);
        bool GetShouldValidate() const;
        void PostValidate();
        bool ValidateTask(const BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> & arspTask);
    private:
        void InitPartitionInfo();
        const BSResource::CacheDrive::ValidateContext & operator=(const BSResource::CacheDrive::ValidateContext &);
    public:
        static const unsigned int uiMaxValidPartitions;
    private:
        unsigned __int64 uiPartitionFreeSpace[2];  // 0x0
        BSResource::LooseFileLocation * pPartitionsA[2];  // 0x10
    public:
        BSResource::CacheDrive & rCacheDrive;  // 0x20
        unsigned __int64 uiTotalSize;  // 0x28
        unsigned __int64 uiInitialTargetPriority;  // 0x30
        bool bFullyCached;  // 0x38
    private:
        unsigned int uiNumPartitions;  // 0x3c
    };
    class Op : public BSResource::ICacheDriveOp {
        Op(const BSResource::CacheDrive::Op &);
        Op();
    public:
        Op(const BSFixedString & arPath, BSResource::Location & arSource);
        virtual ~Op();
    protected:
        const BSFixedString & QPath() const;
        BSResource::LooseFileLocation * QDestination() const;
    private:
        virtual void OnValid(BSResource::CacheDrive &);
        virtual void OnInit(BSResource::CacheDrive &);
        virtual void OnPacketWrite(BSResource::CacheDrive &, unsigned __int64);
        virtual void OnComplete(BSResource::CacheDrive &);
        virtual void OnError(BSResource::CacheDrive &);
        const BSResource::CacheDrive::Op & operator=(const BSResource::CacheDrive::Op &);
        unsigned __int64 uiFileSize;  // 0x10
        BSFixedString Path;  // 0x18
        BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncSource;  // 0x20
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spSource;  // 0x28
        BSResource::Location * pSourceLocation;  // 0x30
        BSResource::LooseFileLocation * pDestLocation;  // 0x38
        unsigned int uiPriority;  // 0x40
    };
    class Task : public BSIntrusiveRefCounted {
    public:
        struct OpSortFunctor {
            int operator()(const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> & arspOp0, const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> & arspOp1) const;
        };
        typedef BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> OpContainer;
        typedef BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> > OpIterator;
        virtual ~Task();
        virtual void OnBeginInitial(unsigned int, volatile unsigned int *);
    private:
        virtual void OnAccumulateTotalsComplete();
        virtual void OnValidateFilesComplete(unsigned __int64);
        virtual void OnValidateSpaceComplete();
        virtual void OnUpdateTotalProcessed(unsigned __int64);
        virtual void OnBeginCaching();
        virtual void OnInitialCachingComplete();
    public:
        Task(const char * apCleanFilesList);
        void AccumulateTotals(unsigned __int64 & arRunningTotal);
        void CleanFilesFromDrive(BSResource::CacheDrive::ValidateContext & arCtx);
        bool ValidateFiles(BSResource::CacheDrive::ValidateContext & arCtx);
        bool ValidateSpace(BSResource::CacheDrive::ValidateContext & arCtx);
        void Cache(BSResource::CacheDrive::CacheContext & arCtx);
        void AddOp(const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> & arspOp, unsigned int auiPriority);
        bool QCancelled() const;
        unsigned int QMaxPacketAlign() const;
        unsigned int QMaxBufferSize() const;
        void Cancel();
        void InitialCachingComplete();
    private:
        void BeginCaching();
        void UpdateTotalProcessed(unsigned __int64 auiAmountCached);
        static bool InfoEqual(const BSResource::Info & arLhs, const BSResource::Info & arRhs);
        static void OnValid(const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> & arspOp, BSResource::CacheDrive & arCacheDrive);
        BSResource::ErrorCode CopyStreamASync(BSResource::CacheDrive::CacheContext & arCtx, const BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> & arspDest, const BSResource::AsyncFunctor & arFunctor, const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> & arspOp);
        void SortOps();
        static BSResource::ErrorCode SetDestStreamSize(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arStream, unsigned __int64 auiSize);
        BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Ops;  // 0x10
        const char * pCleanFilesList;  // 0x28
        unsigned int uiMaximumPacketAlign;  // 0x30
        unsigned int uiMaximumBufferSize;  // 0x34
        bool bCancel;  // 0x38
        bool bInitialCachingCompleted;  // 0x39
    };
    struct CacheContext {
    private:
        CacheContext(const BSResource::CacheDrive::CacheContext &);
        CacheContext();
    public:
        CacheContext(BSResource::CacheDrive & arCacheDrive, volatile unsigned int & arPauseFlags, const BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> & arspTask, unsigned int auiInitialTargetPriority, unsigned int & aruiCurrentPriority);
        ~CacheContext();
        void SetCurrentPriority(unsigned int auiPriority);
        void TestProgress();
    private:
        const BSResource::CacheDrive::CacheContext & operator=(const BSResource::CacheDrive::CacheContext &);
    public:
        BSResource::CacheDrive & rCacheDrive;  // 0x0
        ScrapHeap * pScrapHeap;  // 0x8
        void * pBuffer;  // 0x10
        unsigned int uiBufferSize;  // 0x18
        BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> spTask;  // 0x20
        unsigned int uiInitialTargetPriority;  // 0x28
        unsigned int & ruiCurrentPriority;  // 0x30
        BSResource::CachePauseEvent PauseEvent;  // 0x38
        BSResource::PauseBlockMutex BlockingMutex;  // 0x40
        volatile unsigned int & ruiPauseFlags;  // 0x48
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
        Impl(BSResource::CacheDrive & arOwner, const BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> & arspTask, unsigned int auiInitialTargetPriority);
        virtual ~Impl();
        void Begin();
        void Pause(bool abBlocking);
        void Resume();
        void Exit();
        virtual unsigned int ThreadProc();
        bool QExited() const;
        void WaitExit();
    private:
        BSResource::CacheDrive & rOwner;  // 0x58
        BSSemaphore ExitSema;  // 0x60
        BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> spTask;  // 0x68
        volatile unsigned int uiState;  // 0x70
        unsigned int uiInitialTargetPriority;  // 0x74
        unsigned int uiCurrentPriority;  // 0x78
        BSResource::CachePauseEvent PauseEvent;  // 0x80
        BSResource::PauseBlockMutex BlockingMutex;  // 0x88
        volatile unsigned int uiPauseFlags;  // 0x90
        bool bBlocked;  // 0x94
    };
    typedef BSTSmartPointer<BSResource::CacheDrive::Impl, BSTSmartPointerIntrusiveRefCount> ImplSmartPtr;
    typedef BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> OpSmartPtr;
    typedef BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> TaskSmartPtr;
    static void Message(const char * apLogMessage);
    static void VMessage(const char * apLogMessage, ...);
    CacheDrive(unsigned int auiMinimumAsyncPacketSize, bool abAsyncSupported, bool abClearOnStartup);
    CacheDrive(bool abClearOnStartup);
    virtual ~CacheDrive();
    bool RegisterTask(const BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> & arspTask, unsigned int auiPriority);
    void Pause(bool abBlocking);
    void Resume();
    void Exit();
    void FlushCache();
    bool QAvailable() const;
    unsigned int GetPartitionInfo(BSResource::LooseFileLocation ** apPartitionDestA, unsigned int auiMaxPartitions);
    unsigned int QNumPartitions() const;
    BSResource::LooseFileLocation * QPartition(unsigned int auiPartition) const;
    bool GetIsLocationCacheDrivePartition(const BSResource::Location * apLocation) const;
private:
    virtual BSResource::ErrorCode DoCreateStream(const char * apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspResult, BSResource::Location *& arpLocation, bool abWritable, BSResource::LocationTraverser * apTraverser);
    virtual BSResource::ErrorCode DoCreateAsyncStream(const char * apPath, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> & arspResult, BSResource::Location *& arpLocation, bool abWritable, BSResource::LocationTraverser * apTraverser);
    virtual BSResource::ErrorCode DoTraversePrefix(const char * apPrefix, BSResource::LocationTraverser & arTraverser);
    virtual BSResource::ErrorCode DoGetInfo(const char * apPath, BSResource::Info & arResult, BSResource::Location *& apTraverser);
    virtual BSResource::ErrorCode DoGetInfo(const char * apPath, BSResource::Info & arResult, BSResource::LocationTraverser * apTraverser);
    virtual BSResource::ErrorCode DoDelete(const char * apPath);
    virtual unsigned int DoGetMinimumAsyncPacketSize() const;
    BSResource::ErrorCode CreateStreamInternal(const char * apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspResult, BSResource::LooseFileLocation *& arpLocation);
    static bool SetupDrive(bool);
    bool GetShouldValidate(unsigned __int64);
    void PostValidate(unsigned __int64);
public:
    static const unsigned int PRIORITY_LOWEST;
private:
    BSTSmartPointer<BSResource::CacheDrive::Impl, BSTSmartPointerIntrusiveRefCount> spImpl;  // 0x10
    unsigned int uiMinimumAsyncPacketSize;  // 0x18
    BSResource::LooseFileLocation * pPartitions;  // 0x20
    unsigned int uiNumPartitions;  // 0x28
    bool bAsyncSupported;  // 0x2c
    bool bAvailable;  // 0x2d
};

}  // namespace BSResource
