#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include <new>

// @f4 0x142116440
// Scaleform::MemoryFile::MemoryFile   sf_file.h:522
namespace f4m_142116450 {
// Scaleform_MemoryFile_ctor: 132 bytes.
// Real name (PC_PDB_2019): Scaleform::MemoryFile::MemoryFile
// Declaration: Scaleform::MemoryFile::MemoryFile(char const* pfileName, unsigned char const* pBuffer, int buffSize)
// Decorated: ??0MemoryFile@Scaleform@@QEAA@PEBDPEBEH@Z
// Original source file: BSMenu/BSScaleformFileOpener.cpp
// Tag it: // src: PC_PDB_2019 0x142116450   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x142116450` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace Scaleform
{
    // src: Scaleform (String, reduced)
    class String
    {
    public:
        String(const char* pdata);

        void* pData;
    };

    // src: Scaleform (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;  // 08
    };

    // src: Scaleform (RefCountImpl)
    class __declspec(novtable) RefCountImpl : public RefCountImplCore
    {
    };

    // src: Scaleform (File)
    class __declspec(novtable) File : public RefCountImpl
    {
    };

    // src: PC_PDB_2019 0x142116450
    class MemoryFile : public File
    {
    public:
        MemoryFile(const char* pfileName, const unsigned char* pBuffer, int buffSize);
        virtual ~MemoryFile();

        String FilePath;                  // 10
        const unsigned char* pFileData;   // 18
        int FileSize;                     // 20
        int FileIndex;                    // 24
        bool Valid;                       // 28
    };

    MemoryFile::MemoryFile(const char* pfileName, const unsigned char* pBuffer, int buffSize)
        : FilePath(pfileName)
    {
        pFileData = pBuffer;
        FileSize = buffSize;
        FileIndex = 0;
        Valid = (pfileName && pBuffer && buffSize > 0) ? true : false;
    }
}
}   // namespace f4m_142116450

// @f4 0x142117900
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSReso   bsresourcestreamer.h:380
namespace f4m_142117910 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_142117910 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_142117910 {
    uint8_t pad00[0x18];
    StreamRequest_142117910* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_142117910** ppSlot;
    Entry_142117910* pEntry;
};

struct LightLock_142117910 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_142117910 {
    LightLock_142117910* pLock;
    explicit AutoLightLock_142117910(LightLock_142117910& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_142117910() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_142117910* BSTLocklessQueue_PtrMultiProdCons_Next(void* queue);
extern void BSResource_Streamer_ScheduleRequest(void* streamer, BSResource::StreamRequest_142117910* req);

namespace BSResource {

struct Streamer_142117910 {
    StreamRequest_142117910* aTable[0x4];
    uint8_t padTable[0xe0];
    uint8_t kQueue[0x580];
    LightLock_142117910 kLock;
    uint8_t padLock[0x94];
    StreamRequest_142117910* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_142117910** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x142117910
bool Streamer_142117910::ConsumeToSchedule(StreamRequest_142117910** appDeadHead) {
    AutoLightLock_142117910 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_142117910* pReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue)) {
        _mm_mfence();
        Entry_142117910* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3);
                uint32_t slot = 0x4;
                uint32_t probes = 0x4;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_142117910* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3;
                    --probes;
                } while (slot == 0x4);
                bScheduled = true;
                StreamRequest_142117910** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace f4m_142117910

// @f4 0x142117b00
// ScaleformFile::DBTraits::Create   bsscaleformfileopener.cpp:84
namespace f4m_142117b10 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);

    const char* pData;
};

extern char DAT_1438cc980[];        // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;  // its init fence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSResource
{
    class Info;

    enum ErrorCode
    {
        kErrorNone = 0
    };

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual void UnknownVirtual18();   // slot not used here
        virtual ErrorCode DoGetInfo(Info& arInfo);

        ErrorCode Open()
        {
            long iOld;
            do {
                iOld = iFlags;
            } while (_InterlockedCompareExchange(&iFlags, iOld | 8, iOld) != iOld);
            return DoOpen();
        }

        void Close()
        {
            long iOld;
            do {
                iOld = iFlags;
            } while (_InterlockedCompareExchange(&iFlags, iOld & ~14L, iOld) != iOld);
            DoClose();
        }

        unsigned int uiTotalSize;   // reasoned name: stream size in bytes
        long iFlags;                // reasoned name: state flags
    };

    class Stream : public StreamBase
    {
    public:
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspClone) const = 0;
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& aruiRead) const = 0;

        // Reasoned form: a stream with flag bit 1 set is not read.
        ErrorCode Read(void* apBuffer, uint64_t auiBytes, uint64_t& aruiRead) const
        {
            if (iFlags & 1)
                return kErrorNone;
            return DoRead(apBuffer, auiBytes, aruiRead);
        }
    };
}

namespace ScaleformFile
{
    struct FileData
    {
        FileData(unsigned int auiFileSize, const BSFixedString& arTextName)
            : uiFileSize(auiFileSize), TextName(arTextName) {}

        void* GetBuffer() { return uiFileSize ? this + 1 : nullptr; }

        static FileData* QEmptyFileData();

        unsigned int uiFileSize;
        const BSFixedString TextName;
    };

    struct DBTraits
    {
        struct ArgsType
        {
            BSFixedString RealPath;
        };

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, char const*, const ArgsType& aArgs, FileData*& arspResult);
    };

    // src: PC_PDB_2019 0x142117b10
    void DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, char const*, const ArgsType& aArgs, FileData*& arspResult)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x43), false, 0, 0);
        FileData* pResult = FileData::QEmptyFileData();
        if (arspStream->Open() == BSResource::kErrorNone)
        {
            uint64_t ulread = 0;
            unsigned int uiSize = arspStream->uiTotalSize;
            void* pMemory = MemoryManager::GetSingleton().Allocate(uiSize + sizeof(FileData), 0, false);
            pResult = new (pMemory) FileData(uiSize, aArgs.RealPath);
            arspStream->Read(pResult->GetBuffer(), uiSize, ulread);
            arspStream->Close();
            pResult->uiFileSize = (unsigned int)ulread;
        }
        arspResult = pResult;
    }
}
}   // namespace f4m_142117b10

// @f4 0x142117fb0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> > >::EmptyLoadQueue   bsresourceentrydb.h:976
namespace f4m_142117fc0 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

namespace ScaleformFile { struct FileData; struct DBTraits {}; }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        BSFixedString name1;
        BSFixedString name2;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<ScaleformFile::FileData*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<ScaleformFile::DBTraits>>, 2> streamer;
    uint8_t unk101[2176 - 0x101];
    EntryBucketQueue<EntryT, 2> loadQueue;

    void EmptyLoadQueue_142117fc0();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits>>>::EmptyLoadQueue_142117fc0() {
    typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace f4m_142117fc0

// @f4 0x142118570
// BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> > >::LoadEntryFromQueue   bsresourceentrydb.h:653
namespace f4m_142118580 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

namespace ScaleformFile {
struct FileData;
struct DBTraits {
    typedef FileData* DataType;
    struct ArgsType {
        BSFixedString RealPath;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace ScaleformFile

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[240];
    EntryBucketQueue<EntryType, 2> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x142118580
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        ScaleformFile::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_142118580

// @f4 0x142118890
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSReso   bsresourcestreamer.h:598
namespace f4m_1421188a0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1421188a0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1421188a0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1421188a0* pLeft;
    StreamRequest_1421188a0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1421188a0** ppSlot;
    Entry_1421188a0* pEntry;
};

struct LightLock_1421188a0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1421188a0 {
    LightLock_1421188a0* pLock;
    explicit AutoLightLock_1421188a0(LightLock_1421188a0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1421188a0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1421188a0 {
    const char* pData;
    BSFixedString_1421188a0& operator=(const BSFixedString_1421188a0& rhs);
};

struct CArgs_1421188a0 {
    BSFixedString_1421188a0 str0;
    BSFixedString_1421188a0 str1;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_1421188a0** appDeadHead);
extern BSResource::StreamRequest_1421188a0* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_1421188a0** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_1421188a0* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_1421188a0*& arpDeadHead);

inline BSResource::BSFixedString_1421188a0& BSResource::BSFixedString_1421188a0::operator=(const BSResource::BSFixedString_1421188a0& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1421188a0 {
    uint8_t pad00[0x80];
    StreamRequest_1421188a0 aRequests[1];
    uint8_t padMid[0x540];
    CArgs_1421188a0 aArgs[8];
    LightLock_1421188a0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1421188a0* pBestNode;
    StreamRequest_1421188a0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1421188a0* PopBestRequest(CArgs_1421188a0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1421188a0
Entry_1421188a0* Streamer_1421188a0::PopBestRequest(CArgs_1421188a0* apArgs) {
    Entry_1421188a0* pResult = 0;
    StreamRequest_1421188a0* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_1421188a0 guard(kLock);
            StreamRequest_1421188a0* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1421188a0* right = pReq->pRight;
                    StreamRequest_1421188a0* cur = pReq;
                    StreamRequest_1421188a0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1421188a0* parent = (StreamRequest_1421188a0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1421188a0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_1421188a0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1421188a0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1421188a0

// @f4 0x142118a50
// BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> > >::PopIfSameOrBetter   bsresourceentrydb.h:947
namespace f4m_142118a60 {
// src: PC_PDB_2019 0x142118a60
// Pops queued Scaleform file requests at or above the given priority and loads them, stopping at the first one
// that is not loaded yet (or when the queue runs dry); returns whether anything was popped.

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

namespace ScaleformFile
{
struct FileData;

struct DBTraits
{
};
}

namespace BSResource
{
template <class Traits>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits
{
    struct CArgs
    {
        BSFixedString Name;
        BSFixedString Path;
    };
};

template <class T, class Args>
class Entry
{
public:
    typedef Args ArgsType;
};

template <class E, class DB>
class RHandleType
{
public:
    typedef E EntryType;
};

template <class H, int N>
class Streamer
{
public:
    typename H::EntryType* PopRequestIfSameOrBetter(unsigned int aPriority,
                                                    typename H::EntryType::ArgsType& arArgs);
};

typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> > ScaleformDBTraits;
typedef Entry<ScaleformFile::FileData*, ScaleformDBTraits::CArgs> ScaleformEntry;
typedef Streamer<RHandleType<ScaleformEntry, EntryDB<ScaleformFile::DBTraits> >, 2> ScaleformStreamer;

template <class Traits>
struct EntryDBBase
{
protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy);

private:
    bool LoadEntryFromQueue(ScaleformEntry* apEntry, const ScaleformDBTraits::CArgs& arArgs, bool abSkipIfBusy);

    uint8_t unk000[0x100];
    ScaleformStreamer EStreamer;
};

template <>
bool EntryDBBase<ScaleformDBTraits>::PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy)
{
    ScaleformDBTraits::CArgs cargs;
    ScaleformEntry* pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool bResult = pEntry != 0;
    if (bResult && !LoadEntryFromQueue(pEntry, cargs, abSkipIfBusy))
    {
        for (pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs); pEntry;
             pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs))
        {
            if (LoadEntryFromQueue(pEntry, cargs, abSkipIfBusy))
                break;
        }
    }
    return bResult;
}
}
}   // namespace f4m_142118a60

// @f4 0x142118b50
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSReso   bsresourcestreamer.h:626
namespace f4m_142118b60 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_142118b60 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_142118b60 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_142118b60* pLeft;
    StreamRequest_142118b60* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_142118b60** ppSlot;
    Entry_142118b60* pEntry;
};

struct LightLock_142118b60 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_142118b60 {
    LightLock_142118b60* pLock;
    explicit AutoLightLock_142118b60(LightLock_142118b60& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_142118b60() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_142118b60 {
    const char* pData;
    BSFixedString_142118b60& operator=(const BSFixedString_142118b60& rhs);
};

struct CArgs_142118b60 {
    BSFixedString_142118b60 str0;
    BSFixedString_142118b60 str1;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_142118b60** appDeadHead);
extern BSResource::StreamRequest_142118b60* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_142118b60** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_142118b60* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_142118b60*& arpDeadHead);

inline BSResource::BSFixedString_142118b60& BSResource::BSFixedString_142118b60::operator=(const BSResource::BSFixedString_142118b60& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_142118b60 {
    uint8_t pad00[0x80];
    StreamRequest_142118b60 aRequests[1];
    uint8_t padMid[0x540];
    CArgs_142118b60 aArgs[8];
    LightLock_142118b60 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_142118b60* pBestNode;
    StreamRequest_142118b60* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_142118b60* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_142118b60* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x142118b60
Entry_142118b60* Streamer_142118b60::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_142118b60* apArgs) {
    Entry_142118b60* pResult = 0;
    StreamRequest_142118b60* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_142118b60 guard(kLock);
            StreamRequest_142118b60* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_142118b60* right = pReq->pRight;
                    StreamRequest_142118b60* cur = pReq;
                    StreamRequest_142118b60* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_142118b60* parent = (StreamRequest_142118b60*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_142118b60*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_142118b60** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_142118b60* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_142118b60

// @f4 0x142119470
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSReso   bsresourcestreamer.h:289
namespace f4m_142119480 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace ScaleformFile { struct DBTraits {}; struct FileData; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<ScaleformFile::DBTraits> > TargetHandle;
template <>
class EntryDB<ScaleformFile::DBTraits> {
public:
    uint8_t unk00[0x980];
    EntryBucketQueue<TargetEntry, 2> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x280];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<ScaleformFile::DBTraits>* DAT_146577f78;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_146577f78;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BSFixedString kArgsStr;
        BSFixedString NameText;
    };
    uint8_t unk00[0x80];
    ReqT aRequests[M];
    uint8_t unkGap1[0x280];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x142119480
template <>
void BSResource::Streamer<BSResource::TargetHandle, 2>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 2>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace f4m_142119480

// @f4 0x142119520
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSReso   bsresourcestreamer.h:298
namespace f4m_142119530 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace ScaleformFile { struct DBTraits {}; struct FileData; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<ScaleformFile::DBTraits> > TargetHandle;
template <>
class EntryDB<ScaleformFile::DBTraits> {
public:
    uint8_t unk00[0x980];
    EntryBucketQueue<TargetEntry, 2> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x280];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<ScaleformFile::DBTraits>* DAT_146577f78;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_146577f78;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BSFixedString kArgsStr;
        BSFixedString NameText;
    };
    uint8_t unk00[0x80];
    ReqT aRequests[M];
    uint8_t unkGap1[0x280];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x142119530
template <>
void BSResource::Streamer<BSResource::TargetHandle, 2>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 2>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 2>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_142119530
