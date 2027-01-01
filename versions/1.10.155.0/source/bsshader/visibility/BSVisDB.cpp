#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <type_traits>
#include "BSFixedString.h"
#include <stddef.h>

// @f4 0x1427b64e0
// BSPrecomputedVisibility::BSVisDB::NameContext::NameContext   bsvisdb.cpp:67
namespace f4m_1427b64f0 {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BSVisDB_NameContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "vis\\");
	return apThis;
}
}   // namespace f4m_1427b64f0

// @f4 0x1427b6530
// BSPrecomputedVisibility::BSVisDB::DBTraits::Create   bsvisdb.cpp:29
namespace f4m_1427b6540 {
// BSPrecomputedVisibility::BSVisDB::DBTraits::Create  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern "C" __declspec(thread) int etMemContextS;

extern void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool aligned) throw(); // MemoryManager::Allocate
extern void MemoryManager_Deallocate(void* cbuffer, void* p, bool freeMem) throw(); // MemoryManager::Deallocate
extern void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence) throw(); // MemoryManager::UpdateInitState
extern unsigned int BSIOStreamTraits_Read(void* traits, void* buffer, unsigned int size) throw(); // BSIOStreamTraits::Read
extern void BSIStream_ctor(void* instream, void* arspStream, bool a3) throw(); // BSIStream::BSIStream
extern void BSIStream_dtor(void* instream) throw(); // BSIStream::~BSIStream
extern void* BSPrecomputedVisibility_CellVisibilityData_ctor(void* self) throw(); // BSPrecomputedVisibility::CellVisibilityData::CellVisibilityData
extern void BSPrecomputedVisibility_CellVisibilityData_SetUmbraTome(void* self, void* tome) throw(); // BSPrecomputedVisibility::CellVisibilityData::SetUmbraTome
extern void BSTSmartPointer_op_assign(void* arpResult, void* cellVisData) throw(); // BSTSmartPointer::operator=

namespace BSResource {
    struct Stream {
        void* vtable;
        unsigned int uiTotalSize;
    };
}

struct BSIStream {
    void* vtable;
    BSResource::Stream* spStream;
    bool bValid;
};

struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) {
        saved = etMemContextS;
        etMemContextS = aTag;
    }
};

void BSVisDB_DBTraits_Create(
    BSResource::Stream** arspStream,
    const char* formal,
    const void* a3,
    void** arpResult)
{
    AllocationTagScope scope(39);

    if ((*arspStream)->uiTotalSize != 0) {
        BSIStream instream;
        BSIStream_ctor(&instream, arspStream, true);
        if (instream.bValid) {
            void* cellVisData = nullptr;
            unsigned int uiTotalSize = instream.spStream != nullptr ? instream.spStream->uiTotalSize : 0;

            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }

            void* tome = MemoryManager_Allocate(DAT_1438cc980, uiTotalSize, 0x10, true);

            if (BSIOStreamTraits_Read(&instream.spStream, tome, uiTotalSize) == uiTotalSize) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }

                void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x10, 0, false);
                cellVisData = mem != nullptr ? BSPrecomputedVisibility_CellVisibilityData_ctor(mem) : nullptr;
                BSTSmartPointer_op_assign(arpResult, cellVisData);
                BSPrecomputedVisibility_CellVisibilityData_SetUmbraTome(*arpResult, tome);
            } else {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, tome, true);
            }
        }
        BSIStream_dtor(&instream);
    }

    etMemContextS = scope.saved;
}
}   // namespace f4m_1427b6540

// @f4 0x1427b66b0
// BSPrecomputedVisibility::BSVisDB::DBTraits::Destroy   bsvisdb.cpp:53
namespace f4m_1427b66c0 {
extern "C" void BSPrecomputedVisibility_CellVisibilityData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14066b650 {
    volatile long refCount;
};

extern "C" void BSVisDB_DBTraits_Destroy(RefCounted_14066b650** self)
{
    RefCounted_14066b650* obj = *self;
    if (obj == nullptr) {
        return;
    }
    *self = nullptr;
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    BSPrecomputedVisibility_CellVisibilityData_dtor(obj);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_1427b66c0

// @f4 0x1427b6720
// BSPrecomputedVisibility::BSVisDB::DBTraits::IsReleasable   bsvisdb.cpp:59
namespace f4m_1427b6730 {
// True when there is no object, or its first field is 1.
bool BSVisDB_DBTraits_IsReleasable(void* context, const uint32_t* const* holder)
{
    const uint32_t* object = *holder;
    if (!object || *object == 1) {
        return true;
    }
    return false;
}
}   // namespace f4m_1427b6730

// @f4 0x1427b67e0
// BSPrecomputedVisibility::BSVisDB::KillSDM   bsvisdb.cpp:87
namespace f4m_1427b67f0 {
struct TaskQueue;

struct TaskOwner {
    TaskQueue* GetQueue() { return reinterpret_cast<TaskQueue*>(reinterpret_cast<uint8_t*>(this) + 0x2600); }
};

// Hands each drained task back to its owner.
struct DrainFunctor {
    TaskOwner* owner;
};

struct TaskQueue {
    void BSResource_EntryBucketQueue_Process(DrainFunctor& functor);
};

class TaskManager {
public:
    virtual ~TaskManager();
    virtual void Slot01();

    TaskOwner* GetOwner() { return reinterpret_cast<TaskOwner*>(reinterpret_cast<uint8_t*>(this) + 0x100); }
};

extern TaskManager* DAT_145975e20;
extern uint32_t DAT_14671ed74;

bool BSResource_UnregisterDBExtension(uint32_t key, void*& value);

// Shuts the task manager down: drains all 32 queues, unregisters it and destroys the singleton.
void BSPrecomputedVisibility_BSVisDB_KillSDM()
{
    DAT_145975e20->Slot01();
    DrainFunctor functor = { DAT_145975e20->GetOwner() };
    TaskQueue* queue = functor.owner->GetQueue();
    for (int i = 0; i < 32; ++i) {
        queue->BSResource_EntryBucketQueue_Process(functor);
    }
    void* removed;
    BSResource_UnregisterDBExtension(DAT_14671ed74, removed);
    if (DAT_145975e20) {
        DAT_145975e20->~TaskManager();
        DAT_145975e20 = 0;
    }
}
}   // namespace f4m_1427b67f0

// @f4 0x1427b6870
// BSPrecomputedVisibility::BSVisDB::Request   bsvisdb.cpp:100
namespace f4m_1427b6880 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

extern void* BSResource_DAP_Allocate(unsigned int aSize);
extern void BSResource_DAP_Deallocate(void* apPtr);

template <class T>
struct BSTAtomicValue
{
    typedef volatile long AtomicLong;
    T value;

    unsigned int compareExchange(T aExpected, T aDesired)
    {
        return _InterlockedCompareExchange(reinterpret_cast<AtomicLong*>(&value), aDesired, aExpected);
    }

    void releaseWriter(T aDesired)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<AtomicLong*>(&value), aDesired);
    }

    void decrement()
    {
        _InterlockedDecrement(reinterpret_cast<AtomicLong*>(&value));
    }

    void increment()
    {
        _InterlockedIncrement(reinterpret_cast<AtomicLong*>(&value));
    }
};

struct BSSafeSleep
{
    unsigned int uiAttempts;

    BSSafeSleep()
        : uiAttempts(0)
    {
    }

    void wait()
    {
        if (uiAttempts < 10000)
        {
            ++uiAttempts;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer()
        : pPtr(0)
    {
    }

    T* pPtr;
};

namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1,
        kBusy = 6
    };

    struct FileID;
}

extern void BSResource_FileID_ctor(BSResource::FileID* self, unsigned int aFile, unsigned int aExt);

namespace BSResource
{
    struct FileID
    {
        FileID()
        {
        }

        FileID(unsigned int aFile, unsigned int aExt)
        {
            BSResource_FileID_ctor(this, aFile, aExt);
        }

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        ID()
        {
        }

        ID(unsigned int aFile, unsigned int aExt, unsigned int aDir)
            : FileID(aFile, aExt),
              uiDir(aDir)
        {
        }

        unsigned int uiDir;
    };

    class Stream;
}

template <>
class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSResource::Stream* pPtr;
};

namespace BSResource
{

    namespace SDirectory2
    {
        class Cursor;

        struct HandlePolicy
        {
            static void ReleaseReader(Cursor* apPtr) throw();
        };

        struct ReaderHandlePolicy : public HandlePolicy
        {
        };

        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader() throw();
        bool Exists(Cursor& arCursor, const ID& arID) throw();
        bool BSResource_SDirectory2_Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& arStream);
    }

    struct EntryBase;
    void BSResource_EntryBase_ctor(EntryBase* self, const ID& arID);

    struct EntryBase
    {
        explicit EntryBase(const ID& arID) throw()
        {
            BSResource_EntryBase_ctor(this, arID);
        }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        BSTSmartPointer<Stream> spStream;
    };

    template <class Storage, class Args>
    class Entry : public EntryBase
    {
    public:
        Entry(const ID& arID) throw()
            : EntryBase(arID),
              pNext(0),
              Data(),
              uiUserFlags(0)
        {
        }

        static void* operator new(size_t aSize) throw()
        {
            return MemoryManager::Instance().Allocate(aSize, 0, false);
        }

        Entry* pNext;
        Storage Data;
        unsigned int uiUserFlags;
    };

    struct DAP
    {
    };

    template <class T>
    class EntryDB;

    template <class D, class T>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class S, class A, class Policy, int Count>
    struct EntryCacheTraits
    {
        typedef Entry<S, A> EntryType;
    };

    template <class Traits>
    class REntryCache
    {
    public:
        typedef typename Traits::EntryType EntryType;

        EntryType* AcquireIfExist(const ID& arID);

        void AcquireReadCtrl(BSSafeSleep& arSleeper)
        {
            unsigned int uiPrior = Ctrl.value;
            for (;;)
            {
                uiPrior &= 0x7fffffffu;
                const unsigned int uiExpected = uiPrior;
                const unsigned int uiDesired = uiPrior + 1;
                const unsigned int uiObserved = Ctrl.compareExchange(uiExpected, uiDesired);
                if (uiObserved == uiExpected)
                    break;
                if (uiObserved & 0x80000000u)
                {
                    arSleeper.wait();
                    uiPrior = Ctrl.value;
                    continue;
                }
                uiPrior = uiObserved;
            }
        }

        bool TryAcquireWriteOrResetCtrl(BSSafeSleep& arSleeper)
        {
            bool bAcquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
            if (!bAcquired)
            {
                Ctrl.decrement();
                arSleeper.wait();
            }
            else
            {
                _mm_mfence();
            }
            return bAcquired;
        }

        static void insert(EntryType** appSlots, unsigned int aCount, EntryType* apEntry)
        {
            unsigned int uiMask = aCount - 1;
            unsigned int uiIndex = uiMask & apEntry->NameID.uiFile;
            unsigned int uiLeft = uiMask;
            do
            {
                if (!appSlots[uiIndex])
                {
                    appSlots[uiIndex] = apEntry;
                    uiLeft = 1;
                }
                else
                {
                    uiIndex = (uiIndex * 5 + 1) & uiMask;
                }
            } while (--uiLeft);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        EntryType** ppTable;
        unsigned int uiTableSize;
        unsigned int uiTombstoneCount;
        unsigned int uiActive;
        unsigned int uiMaxActive;
        unsigned int uiMisses;
    };
}

template <>
class BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>
{
public:
    ~BSTSmartPointer() throw()
    {
        BSResource::SDirectory2::HandlePolicy::ReleaseReader(pPtr);
    }

    BSResource::SDirectory2::Cursor* pPtr;
};

namespace BSPrecomputedVisibility
{
    class CellVisibilityData;

    namespace BSVisDB
    {
        struct DBTraits
        {
            struct ArgsType
            {
            };
        };
    }
}

namespace BSResource
{
    template <>
    struct EntryDBTraits<
        BSPrecomputedVisibility::BSVisDB::DBTraits,
        EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >
    {
        typedef BSPrecomputedVisibility::BSVisDB::DBTraits DBTraitsType;
        typedef BSPrecomputedVisibility::BSVisDB::DBTraits::ArgsType ArgsType;
        typedef BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> DataType;
        struct CArgs;
    };
}

typedef BSResource::EntryCacheTraits<
    BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
    BSResource::EntryDBTraits<
        BSPrecomputedVisibility::BSVisDB::DBTraits,
        BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> VisCacheTraits;
typedef VisCacheTraits::EntryType VisEntry;
typedef BSResource::REntryCache<VisCacheTraits> VisCache;

struct VisAcquireFunc
{
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& spReader;

    explicit VisAcquireFunc(
        BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& arReader)
        : spReader(arReader)
    {
    }

    void operator()(VisEntry& arEntry) const
    {
        BSResource::SDirectory2::BSResource_SDirectory2_Retrieve(*spReader.pPtr, arEntry.spStream);
    }
};

extern VisEntry DAT_1436cb108;
extern VisEntry** BSResource_REntryCache_Search(VisCache* self, const BSResource::ID& arID, VisEntry* apTombstone);
extern VisEntry* BSResource_REntryCache_Create(VisCache* self, const BSResource::ID& arID);
extern void BSResource_REntryCache_RemoveTombstones(VisCache* self);

// Same-TU REntryCache::Acquire<lambda> instantiation (0x1427b6f50): written as a file-scope free function with explicit
// self pointer because the game instantiates it on Request's local lambda closure (no stable decorated name), and the
// compiler needs its body in-unit to prove the closure at [rsp+0x70] does not escape so DBTraits::ArgsType shares [rsp+0x70].
// @f4-second-body 0x1427b6f50
VisEntry* BSResource_REntryCache_Acquire(VisCache* self, const BSResource::ID& arID, const VisAcquireFunc& arFunctor) throw()
{
    VisEntry* pResult = 0;
    BSSafeSleep kSpins;
    do
    {
        self->AcquireReadCtrl(kSpins);
        VisEntry** ppSlot = BSResource_REntryCache_Search(self, arID, &DAT_1436cb108);
        VisEntry* pOld = 0;
        unsigned int uiReused = 0;
        if (ppSlot)
        {
            pOld = *ppSlot;
            uiReused = pOld == &DAT_1436cb108;
        }
        if (!uiReused && pOld)
        {
            pOld->Ctrl.increment();
            pResult = pOld;
            _mm_mfence();
            self->Ctrl.decrement();
        }
        else if (ppSlot && self->uiActive + 1 < self->uiMaxActive)
        {
            if (!self->TryAcquireWriteOrResetCtrl(kSpins))
                continue;
            pResult = BSResource_REntryCache_Create(self, arID);
            arFunctor(*pResult);
            if (self->uiTableSize > 32 && self->uiTombstoneCount > self->uiTableSize / 2)
            {
                BSResource_REntryCache_RemoveTombstones(self);
                VisCache::insert(self->ppTable, self->uiTableSize, pResult);
            }
            else
            {
                *ppSlot = pResult;
                self->uiTombstoneCount -= uiReused;
            }
            ++self->uiActive;
            ++self->uiMisses;
            self->Ctrl.releaseWriter(0);
        }
        else
        {
            if (!self->TryAcquireWriteOrResetCtrl(kSpins))
                continue;
            const unsigned int uiOldSize = self->uiTableSize;
            const unsigned int uiCount = uiOldSize << 1;
            VisEntry** ppSlots = static_cast<VisEntry**>(
                BSResource_DAP_Allocate(uiCount * static_cast<unsigned int>(sizeof(VisEntry*))));
            memset(ppSlots, 0, static_cast<size_t>(uiCount) * sizeof(*ppSlots));
            for (unsigned int i = 0; i < self->uiTableSize; ++i)
            {
                VisEntry* const& pCur = self->ppTable[i];
                if (pCur && pCur != &DAT_1436cb108)
                    VisCache::insert(ppSlots, uiCount, pCur);
            }
            pResult = new VisEntry(arID);
            arFunctor(*pResult);
            VisCache::insert(ppSlots, uiCount, pResult);
            BSResource_DAP_Deallocate(self->ppTable);
            self->uiTableSize = uiCount;
            self->ppTable = ppSlots;
            self->uiTombstoneCount = 0;
            unsigned int uiLimit = uiCount * 2 / 3;
            self->uiMaxActive = uiLimit < 16 ? 16 : uiLimit;
            ++self->uiActive;
            ++self->uiMisses;
            self->Ctrl.releaseWriter(0);
        }
    } while (!pResult);
    return pResult;
}

extern void (*DAT_1436d8c38)();

namespace BSResource
{
    template <class E, class DB>
    class RHandleType
    {
    public:
        RHandleType& operator=(E* apRhs);
        E* pEntry;
    };

    class EntryDBBaseUtil
    {
    public:
        enum RequestAction
        {
            kActionNone = 0,
            kActionLoad = 1
        };

        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& arResult, unsigned int aPriority) const;
    };

    template <class Traits>
    class EntryDBBase : public EntryDBBaseUtil
    {
    public:
        typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;
        typedef RHandleType<EntryType, EntryDB<typename Traits::DBTraitsType> > HandleType;

        ErrorCode QueueToStreamer(const char* apNameText,
                                  EntryType* apEntry,
                                  unsigned int aPriority,
                                  const typename Traits::ArgsType& arUserArgs);

        ErrorCode RequestEntry(const char* apNameText,
                               EntryType* apEntry,
                               const typename Traits::ArgsType& arArgs,
                               HandleType& arResult,
                               unsigned int aPriority)
        {
            RequestAction eAction = kActionNone;
            ErrorCode eError = RequestEntryAction(apEntry, eAction, aPriority);
            arResult = apEntry;
            if (eAction == kActionLoad)
                eError = QueueToStreamer(apNameText, apEntry, aPriority, arArgs);
            return eError;
        }

        unsigned char baseData[0x80];
        REntryCache<EntryCacheTraits<
            typename Traits::DataType,
            typename Traits::CArgs,
            DAP,
            64> > ECache;
    };

    template <>
    class EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>
    {
    public:
        typedef EntryDBTraits<
            BSPrecomputedVisibility::BSVisDB::DBTraits,
            EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > TraitsType;
        typedef Entry<TraitsType::DataType, TraitsType::CArgs> EntryType;

        unsigned char dbHeader[0x100];
        EntryDBBase<TraitsType> kBase;
    };
}

typedef BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> VisEntryDB;
typedef BSResource::RHandleType<VisEntry, VisEntryDB> VisHandle;

extern unsigned int DAT_14671ed74;
extern VisEntryDB* DAT_145975e20;

namespace BSPrecomputedVisibility
{
    namespace BSVisDB
    {
        // src: PC_PDB_2019 0x1427b6880
        BSResource::ErrorCode Request(const BSResource::ID& arNameID,
                                      VisHandle& arResult,
                                      unsigned int aPriority)
        {
            BSResource::ID lvID(arNameID.uiFile, DAT_14671ed74, arNameID.uiDir);
            BSResource::ErrorCode eResult = BSResource::kNotExist;
            VisEntryDB* pDB = DAT_145975e20;
            VisEntry* pEntry = pDB->kBase.ECache.AcquireIfExist(lvID);
            if (!pEntry)
            {
                BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> spReader =
                    BSResource::SDirectory2::GetReader();
                if (BSResource::SDirectory2::Exists(*spReader.pPtr, lvID))
                    pEntry = BSResource_REntryCache_Acquire(&pDB->kBase.ECache, lvID, VisAcquireFunc(spReader));
            }
            if (pEntry)
            {
                if (arResult.pEntry == pEntry)
                    arResult = 0;
                DBTraits::ArgsType kArgs;
                eResult = pDB->kBase.RequestEntry(0, pEntry, kArgs, arResult, aPriority);
                if (eResult == BSResource::kBusy)
                    DAT_1436d8c38();
            }
            return eResult;
        }
    }
}
}   // namespace f4m_1427b6880

// @f4 0x1427b69b0
// BSPrecomputedVisibility::BSVisDB::Request   bsvisdb.cpp:110
namespace f4m_1427b69c0 {
struct Localm118;
struct Localm128;

struct Localm118
{
	char pad00[0x108];
	unsigned __int64 u108;
};

struct Localm128
{
	char pad00[0x10];
};

extern char DAT_142d023b0[];
unsigned __int64 BSResource_PrepareName(void*, unsigned int, unsigned __int64, void*);
void BSResource_ID_ctor(void*, unsigned __int64);
void BSPrecomputedVisibility_BSVisDB_Request(void*, unsigned __int64, unsigned int);

void BSPrecomputedVisibility_BSVisDB_Request_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm128 kLocalm128;
	Localm118 kLocalm118;
	unsigned __int64 r0 = BSResource_PrepareName(&kLocalm118, 0x104, auiArg0, DAT_142d023b0);
	kLocalm118.u108 = r0;
	BSResource_ID_ctor(&kLocalm128, r0);
	BSPrecomputedVisibility_BSVisDB_Request(&kLocalm128, auiArg1, (unsigned int)auiArg2);
}
}   // namespace f4m_1427b69c0

// @f4 0x1427b6a20
// BSPrecomputedVisibility::BSVisDB::Demand   bsvisdb.cpp:122
namespace f4m_1427b6a30 {
struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
enum ErrorCode
{
    E_NONE = 0,
    E_NOT_EXIST = 1
};

struct FileID
{
    uint32_t uiFile;
    uint32_t uiExt;

    FileID(uint32_t auiFile, uint32_t auiExt) throw();
};

struct ID : public FileID
{
    uint32_t uiDir;

    ID(uint32_t auiDir, uint32_t auiFile, uint32_t auiExt)
        : FileID(auiFile, auiExt), uiDir(auiDir)
    {
    }
};

struct DAP;
class Stream;

template <typename T>
class EntryDB;

template <typename Traits, typename DB>
struct EntryDBTraits
{
    typedef Traits DBTraitsType;
    struct CArgs;
};

template <typename Data, typename Args>
class Entry
{
public:
    uint64_t unk00;
    uint64_t unk08;
    void* pStream;
};

template <typename EntryType, typename DBType>
class RHandleType
{
public:
    EntryType* pEntry;

    RHandleType& operator=(EntryType* apEntry) throw();
};

namespace SDirectory2
{
class Cursor;
struct HandlePolicy
{
    static void ReleaseReader(Cursor* apCursor) throw();
};
struct ReaderHandlePolicy
{
    static void Release(Cursor* apCursor) throw() { HandlePolicy::ReleaseReader(apCursor); }
};
bool Exists(Cursor& arCursor, const ID& arID) throw();
} // namespace SDirectory2
} // namespace BSResource

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefCountPolicy::Release(pObject); }
    T& operator*() const { return *pObject; }
    T* pObject;
};

namespace BSResource
{
namespace SDirectory2
{
BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader() throw();
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream) throw();
} // namespace SDirectory2
} // namespace BSResource

namespace BSPrecomputedVisibility
{
class CellVisibilityData;

namespace BSVisDB
{
struct DBTraits
{
    typedef BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount> DataType;
    struct ArgsType
    {
        // Q14: empty user constructor prevents zero-initialization of the empty ArgsType temporary.
        ArgsType() {}
    };
};

typedef BSResource::Entry<
    BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
    BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>
    VisEntry;

typedef BSResource::RHandleType<VisEntry, BSResource::EntryDB<DBTraits> > VisHandle;

BSResource::ErrorCode Demand(const BSResource::ID& arNameID, VisHandle& arResult);
} // namespace BSVisDB
} // namespace BSPrecomputedVisibility

class lambda_fdd9da55a7f0aab0873dd2156f6b52fd
{
public:
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& spReader;

    lambda_fdd9da55a7f0aab0873dd2156f6b52fd(
        BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& arReader)
        : spReader(arReader)
    {
    }

    template <typename EntryType>
    void operator()(const EntryType& arEntry) const
    {
        BSResource::SDirectory2::Retrieve(
            *spReader,
            *reinterpret_cast<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>*>(
                const_cast<void**>(&arEntry.pStream)));
    }
};

namespace BSResource
{
template <typename Data, typename Args, typename AllocPolicy, unsigned int Size>
struct EntryCacheTraits;

template <typename CacheTraits>
class REntryCache;

template <typename Data, typename Args, typename AllocPolicy, unsigned int Size>
class REntryCache<EntryCacheTraits<Data, Args, AllocPolicy, Size> >
{
public:
    typedef Entry<Data, Args> EntryType;

    EntryType* AcquireIfExist(const ID& arID) throw();
    EntryType* Create(const ID& arID) throw();

    // Q14: header template definition visible in the TU (as in REntryCache.h) so interprocedural alias analysis
    // proves arFunctor does not escape and coalesces the closure with ArgsType in the rcx home slot.
    template <typename Functor>
    EntryType* Acquire(const ID& arID, const Functor& arFunctor) throw()
    {
        while ((uiCtrl & 0x80000000u) != 0)
        {
            EntryType** ppEarly = Search(arID, 0);
            if (ppEarly && *ppEarly)
            {
                return *ppEarly;
            }
        }
        EntryType** ppSlot = Search(arID, 0);
        if (ppSlot && *ppSlot)
        {
            return *ppSlot;
        }
        if (uiCount + 1 >= uiCapacity)
        {
            EntryType* pFallback = Create(arID);
            if (pFallback)
            {
                arFunctor(*pFallback);
                return pFallback;
            }
        }
        EntryType* pEntry = Create(arID);
        if (pEntry)
        {
            arFunctor(*pEntry);
            return pEntry;
        }
        ppSlot = Search(arID, 0);
        if (ppSlot && *ppSlot)
        {
            arFunctor(**ppSlot);
            return *ppSlot;
        }
        return 0;
    }

    uint32_t uiCtrl;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t uiCount;
    uint32_t uiCapacity;

private:
    EntryType** Search(const ID& arID, const EntryType* const apSentinel) const throw();
};

template <typename DBTraitsType>
class EntryDBBase
{
public:
    typedef typename DBTraitsType::DBTraitsType Traits;
    typedef typename Traits::DataType DataType;
    typedef typename Traits::ArgsType ArgsType;
    typedef Entry<DataType, typename DBTraitsType::CArgs> EntryType;
    typedef RHandleType<EntryType, EntryDB<Traits> > HandleType;
    typedef REntryCache<EntryCacheTraits<DataType, typename DBTraitsType::CArgs, DAP, 64> > CacheType;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    CacheType cache;

protected:
    friend ErrorCode BSPrecomputedVisibility::BSVisDB::Demand(const ID& arNameID, BSPrecomputedVisibility::BSVisDB::VisHandle& arResult);

    ErrorCode DemandEntry(
        const char* apName,
        EntryType* apEntry,
        HandleType& arResult,
        const ArgsType& arArgs,
        bool abTryCreateOnFail) throw();
};

template <typename Traits>
class EntryDB
{
public:
    typedef EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > > BaseType;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    BaseType base;
};
} // namespace BSResource

extern "C" {
extern uint32_t DAT_14671ed74;
extern BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>* DAT_145975e20;
}

// src: PC_PDB_2019 0x1427b6a30
BSResource::ErrorCode BSPrecomputedVisibility::BSVisDB::Demand(
    const BSResource::ID& arNameID,
    BSResource::RHandleType<
        BSResource::Entry<
            BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
            BSResource::EntryDBTraits<
                BSPrecomputedVisibility::BSVisDB::DBTraits,
                BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >& arResult)
{
    // Q14: initializing eError before AcquireIfExist keeps E_NOT_EXIST live into the early return so the register
    // allocator selects rcx rather than rax for &spReader before Acquire.
    BSResource::ErrorCode eError = BSResource::E_NOT_EXIST;
    BSResource::ID lvID(arNameID.uiDir, arNameID.uiFile, DAT_14671ed74);
    BSResource::EntryDB<DBTraits>* pDB = DAT_145975e20;
    VisEntry* pEntry = pDB->base.cache.AcquireIfExist(lvID);
    if (!pEntry)
    {
        BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> spReader(
            BSResource::SDirectory2::GetReader());
        if (BSResource::SDirectory2::Exists(*spReader, lvID))
        {
            pEntry = pDB->base.cache.Acquire(lvID, lambda_fdd9da55a7f0aab0873dd2156f6b52fd(spReader));
        }
    }
    if (pEntry)
    {
        if (arResult.pEntry == pEntry)
        {
            arResult = 0;
        }
        eError = pDB->base.DemandEntry(0, pEntry, arResult, DBTraits::ArgsType(), false);
    }
    return eError;
}
}   // namespace f4m_1427b6a30

// @f4 0x1427b6b10
// BSPrecomputedVisibility::BSVisDB::Demand   bsvisdb.cpp:132
namespace f4m_1427b6b20 {
struct Localm118;
struct Localm128;

struct Localm118
{
	char pad00[0x108];
	unsigned __int64 u108;
};

struct Localm128
{
	char pad00[0x10];
};

extern char DAT_142d023b0[];
unsigned __int64 BSResource_PrepareName(void*, unsigned int, unsigned __int64, void*);
void BSResource_ID_ctor(void*, unsigned __int64);
void BSPrecomputedVisibility_BSVisDB_Demand(void*, unsigned __int64);

void BSPrecomputedVisibility_BSVisDB_Demand_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm128 kLocalm128;
	Localm118 kLocalm118;
	unsigned __int64 r0 = BSResource_PrepareName(&kLocalm118, 0x104, auiArg0, DAT_142d023b0);
	kLocalm118.u108 = r0;
	BSResource_ID_ctor(&kLocalm128, r0);
	BSPrecomputedVisibility_BSVisDB_Demand(&kLocalm128, auiArg1);
}
}   // namespace f4m_1427b6b20

// @f4 0x1427b6bb0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:415
namespace f4m_1427b6bc0 {
namespace BSResource {

struct FileID_1427b6bc0 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_1427b6bc0 : public FileID_1427b6bc0 {
    uint32_t uiDir;
};

struct Entry_1427b6bc0 {
    ID_1427b6bc0 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_1427b6bc0 {
    volatile long v;
    explicit VolInt_1427b6bc0(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436cb108;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_1427b6bc0* BSResource_REntryCache_Create(void* self, const BSResource::ID_1427b6bc0& arID);
extern void BSResource_REntryCache_RemoveTombstones(void* self);
extern BSResource::Entry_1427b6bc0** BSResource_REntryCache_Search(void* self, const BSResource::ID_1427b6bc0& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor(void* entry, const BSResource::ID_1427b6bc0& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache_1427b6bc0 {
    volatile long lock;
    uint32_t pad04;
    Entry_1427b6bc0** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_1427b6bc0 expected(cur);
        VolInt_1427b6bc0 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_1427b6bc0 exp2(cur);
            VolInt_1427b6bc0 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_1427b6bc0 desired((long)0x80000000);
        VolInt_1427b6bc0 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_1427b6bc0 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_1427b6bc0** table, uint32_t cap, Entry_1427b6bc0* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_1427b6bc0* Acquire(const ID_1427b6bc0& arID, void (&arFunctor)(const Entry_1427b6bc0&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1427b6bc0
Entry_1427b6bc0* REntryCache_1427b6bc0::Acquire(const ID_1427b6bc0& arID, void (&arFunctor)(const Entry_1427b6bc0&)) {
    Entry_1427b6bc0* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_1427b6bc0** ppSlot = BSResource_REntryCache_Search(this, arID, &DAT_1436cb108);
        if (ppSlot) {
            Entry_1427b6bc0* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_1427b6bc0*)&DAT_1436cb108);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_1427b6bc0** newTable = (Entry_1427b6bc0**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_1427b6bc0* e = pTable[i];
                if (e && e != (Entry_1427b6bc0*)&DAT_1436cb108) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_1427b6bc0* e = (Entry_1427b6bc0*)MemoryManager_Allocate(DAT_1438cc980, sizeof(Entry_1427b6bc0), 0, false);
            if (e) {
                BSResource_EntryBase_ctor(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_1427b6bc0

// @f4 0x1427b6f40
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:415
namespace f4m_1427b6f50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
};
namespace BSPrecomputedVisibility {
class CellVisibilityData;
namespace BSVisDB {
struct DBTraits;
}
} // namespace BSPrecomputedVisibility
namespace BSResource {
typedef EntryCacheTraits<
    BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData>,
    EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,
                  EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_fdd9da55a7f0aab0873dd2156f6b52fd {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::BSResource_SDirectory2_Retrieve(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry DAT_1436cb108;
ResourceEntry **BSResource_REntryCache_Search(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones(Cache *);

// src: PC_PDB_2019 0x1427b6f50
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_fdd9da55a7f0aab0873dd2156f6b52fd>(
    const ID &arID, const lambda_fdd9da55a7f0aab0873dd2156f6b52fd &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search(this, arID, &DAT_1436cb108);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436cb108;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436cb108)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_1427b6f50

// @f4 0x1427b7300
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryD   bstintrusiverbtree.h:45
namespace f4m_1427b7310 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28_1427b7310(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_1427b7310

// @f4 0x1427b7370
// BSResource::EntryBucketQueue<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB:   bsresourceentryqueue.h:275
namespace f4m_1427b7380 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry(sink->target, node, index);
    }
}
}   // namespace f4m_1427b7380

// @f4 0x1427b7460
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryD   bstintrusiverbtree.h:547
namespace f4m_1427b7470 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1427b7470

// @f4 0x1427b75a0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryD   bstintrusiverbtree.h:547
namespace f4m_1427b75b0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_2(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1427b75b0

// @f4 0x1427b76e0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryD   bstintrusiverbtree.h:491
namespace f4m_1427b76f0 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1427b76f0

// @f4 0x1427b7830
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryD   bstintrusiverbtree.h:491
namespace f4m_1427b7840 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1427b7840

// @f4 0x1427b7980
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryD   bstintrusiverbtree.h:436
namespace f4m_1427b7990 {
struct TaggedTreeNo1427b7990 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNo1427b7990* left;
    TaggedTreeNo1427b7990* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_1427b7990(TaggedTreeNo1427b7990*& root, TaggedTreeNo1427b7990* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNo1427b7990* pivot = node->right;
    TaggedTreeNo1427b7990* parent = reinterpret_cast<TaggedTreeNo1427b7990*>(node->parentAndColor & ~colorMask);
    TaggedTreeNo1427b7990* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace f4m_1427b7990

// @f4 0x1427b79f0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryD   bstintrusiverbtree.h:436
namespace f4m_1427b7a00 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28_1427b7a00(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}
}   // namespace f4m_1427b7a00

// @f4 0x1427b7a60
// BSResource::StreamRequestGetStreamKey<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility:   bsresourcestreamer.h:24
namespace f4m_1427b7a70 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void* Get() = 0;  // vtable +0x18
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* BSResource_StreamRequestGetStreamKey();
};

// The part's value, or null when there is no part.
void* Owner::BSResource_StreamRequestGetStreamKey()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1427b7a70

// @f4 0x1427b7a80
// std::move<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<B   type_traits:1790
namespace f4m_1427b7a90 {
void* std_move(void* self) {
    return self;
}
}   // namespace f4m_1427b7a90

// @f4 0x1427b7a90
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSRe   bstobjectarena.h:145
namespace f4m_1427b7aa0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1427b7aa0

// @f4 0x1427b7b40
// BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB   bsresourceentry.h:140
namespace f4m_1427b7b50 {
void BSResource_EntryBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor(void* apArg1)
{
    BSResource_EntryBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_1427b7b50

// @f4 0x1427b7ba0
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_1427b7bb0 {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor(void* p);
extern "C" uint8_t DAT_1430837b8[];

struct _1427b7bb0_Derived;
extern "C" _1427b7bb0_Derived* DAT_145975e20;

struct _1427b7bb0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1427b7bb0_Base0() { BSResource_IEntryDB_ctor(this); }
};

struct _1427b7bb0_Base1 {
    uint8_t pad[0x2980];
    _1427b7bb0_Base1() { BSResource_EntryDBBase_ctor(this); }
};

struct _1427b7bb0_Base2 {
    uint64_t val;
};

struct _1427b7bb0_Derived : public _1427b7bb0_Base0, public _1427b7bb0_Base1, public _1427b7bb0_Base2 {
    // src: reasoned name
    _1427b7bb0_Derived();
};

_1427b7bb0_Derived::_1427b7bb0_Derived() {
    _1427b7bb0_Base2* b = (_1427b7bb0_Base2*)((char*)this + 0x2a80);
    DAT_145975e20 = b ? (_1427b7bb0_Derived*)((char*)b - 0x2a80) : 0;
    vtbl = DAT_1430837b8;
}
}   // namespace f4m_1427b7bb0

// @f4 0x1427b7c10
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::EntryDBBase<BSResource::EntryDBTraits<   bsresourceentrydb.h:486
namespace f4m_1427b7c20 {
extern "C" {
void* BSResource_DAP_Allocate(uint64_t size);
void* memset_f(void* dst, int val, uint64_t size);
void BSResource_Streamer_ctor(void* streamer);
}

namespace BSResource {

struct VolInt_1427b7c20 {
    volatile uint32_t v;
    explicit VolInt_1427b7c20(uint32_t x) : v(x) {}
};

struct Queue_1427b7c20 {
    uint32_t uiLock;
    uint32_t pad04;
    void* pHead;
    void** ppTail;
    Queue_1427b7c20() : uiLock(0), pHead(0), ppTail(&pHead) {}
};

struct REntryCache_1427b7c20 {
    VolInt_1427b7c20 kLock;
    uint32_t pad04;
    void* ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiMinCap;
    uint32_t uiMaxLoad;

    REntryCache_1427b7c20() : kLock(VolInt_1427b7c20(0).v) {
        void* tbl = BSResource_DAP_Allocate(0x200);
        ppTable = tbl;
        uiCapacity = 0x40;
        uiTombstones = 0;
        uiCount = 0;
        uiMinCap = 0x10;
        uiMaxLoad = 0;
        memset_f(tbl, 0, 0x200);
    }
};

struct Streamer_1427b7c20 {
    uint8_t raw[0x2500];
    Streamer_1427b7c20() { BSResource_Streamer_ctor(this); }
};

struct EntryDBBase_1427b7c20 {
    void* p0;
    uint32_t ui8;
    uint8_t bC;
    uint8_t pad0d[0x73];
    REntryCache_1427b7c20 kCache;
    uint8_t padA8[0x58];
    Streamer_1427b7c20 kStreamer;
    Queue_1427b7c20 aQueues[32];
    uint32_t uiCur;

    EntryDBBase_1427b7c20();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x1427b7c20
EntryDBBase_1427b7c20::EntryDBBase_1427b7c20()
    : p0(0), ui8(8), bC(0), uiCur(0)
{
}

} // namespace BSResource
}   // namespace f4m_1427b7c20

// @f4 0x1427b7cf0
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BS
namespace f4m_1427b7d00 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1427b7d00

// @f4 0x1427b7d10
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSm   bstlocklessqueue.h:386
namespace f4m_1427b7d20 {
namespace VisibilityStreaming {

struct StreamRequest {
    unsigned __int64 keyHigh, keyLow;
    StreamRequest *left, *right, **root;
    unsigned __int64 parentAndBlack;
    StreamRequest** tableSlot;
    void* entry;
    StreamRequest() : keyHigh(-1), keyLow(-1), left(0), right(0), root(0),
        parentAndBlack(0), tableSlot(0), entry(0) {}
};

struct PointerQueue {
    StreamRequest* entries[128];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;

    PointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add(PointerQueue*, StreamRequest*);

struct VisibilityRequestQueue {
    StreamRequest storage[64];
    PointerQueue queued;
    PointerQueue free;

    VisibilityRequestQueue();
};

// src: INFERRED fixed storage and paired producer-consumer queues
VisibilityRequestQueue::VisibilityRequestQueue() {
    for (unsigned i = 0; i < 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add(&free, &storage[i]);
}

}
}   // namespace f4m_1427b7d20

// @f4 0x1427b7f20
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BS   bstlocklessqueue.h:193
namespace f4m_1427b7f30 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_1427b7f30

// @f4 0x1427b7f60
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:341
namespace f4m_1427b7f70 {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable1427b7f70 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable1427b7f70();
};

SlotTable1427b7f70::SlotTable1427b7f70()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace f4m_1427b7f70

// @f4 0x1427b7fd0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:441
namespace f4m_1427b7fe0 {
// One eight-byte slot of the element arrays.  src: reasoned name
struct Element {
    void* data; // +0x00
};

// An array entry: a key word and the element it owns.  src: reasoned name
struct Entry {
    uint64_t key;  // +0x00
    Element value; // +0x08
};

// A pair of handles, -1 while unset.  src: reasoned name
struct HandlePair {
    int64_t first;  // +0x00
    int64_t second; // +0x08
};

// The object being initialised.  src: reasoned name
struct BigObject {
    uint8_t buffer[0x400]; // +0x0000
    uint8_t sub[0x400];    // +0x0400
    uint8_t gap0800[0x2000 - 0x800];
    Entry entries[64];   // +0x2000
    uint32_t field2400;  // +0x2400
    uint8_t pad2404[0x2440 - 0x2404];
    HandlePair handles; // +0x2440
    void* list0;        // +0x2450
    void* list1;        // +0x2458
    void* list2;        // +0x2460
    void* list3;        // +0x2468
    void* list4;        // +0x2470
    void* list5;        // +0x2478
    uint32_t field2480; // +0x2480
    uint8_t pad2484[4];
    void* field2488;  // +0x2488
    void* field2490;  // +0x2490
    void* classDesc;  // +0x2498
    uint32_t field24a0; // +0x24a0
};

// Initialises the array member at +0x400.  src: reasoned name
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor(void* array);

// Initialises one element.  src: reasoned name
extern "C" void BSFixedString_ctor(void* element);

// The class descriptor recorded at +0x2498.  src: reasoned name
extern "C" uint8_t DAT_1438c4290[];

// Builds the object: the two element arrays, the bookkeeping fields, the class
// descriptor and finally the zeroed buffer.  src: reasoned name
BigObject* InitBigObject(BigObject* self)
{
    BSTLocklessQueue_ObjQueueBase_ctor(self->sub);

    Entry* entry = self->entries;
    int32_t i = 63;
    do {
        BSFixedString_ctor(&entry->value);
        ++entry;
    } while (--i >= 0);

    self->field2400 = 0;
    self->list0 = NULL;
    self->list1 = NULL;
    self->list2 = NULL;
    self->list3 = NULL;
    self->list4 = NULL;
    self->list5 = NULL;

    HandlePair* handles = &self->handles;
    handles->first = -1;
    handles->second = -1;

    self->classDesc = DAT_1438c4290;

    self->field2480 = 0;
    self->field2488 = NULL;
    self->field2490 = NULL;
    self->field24a0 = 0;

    self->handles.first = 0;
    self->handles.second = 0;

    memset(self->buffer, 0, sizeof(self->buffer));

    return self;
}
}   // namespace f4m_1427b7fe0

// @f4 0x1427b80d0
// BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:436
namespace f4m_1427b80e0 {
void BSFixedString_ctor_2(void*);

void* EntryDBTraits_CArgs_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_1427b80e0

// @f4 0x1427b80f0
// BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:440
namespace f4m_1427b8100 {
void BSFixedString_ctor_2(void*, void*);

void* EntryDBTraits_CArgs_ctor_2(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    BSFixedString_ctor_2(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_1427b8100

// @f4 0x1427b8110
// BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_1427b8120 {
void BSFixedString_ctor(void*);

void* EntryDBTraits_CArgs_ctor_3(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1427b8120

// @f4 0x1427b81a0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSRe   bstobjectarena.h:149
namespace f4m_1427b81b0 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace f4m_1427b81b0

// @f4 0x1427b8300
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::~EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_1427b8310 {
struct Object;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x2478];
    unsigned char m2508;
    uint8_t pad2509[0xf7];
    unsigned char m2600;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 DAT_145975e20;
extern unsigned char DAT_1430837b8[];
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);
void BSResource_EntryBucketQueue_Process(void*, void*);
void BSResource_REntryCache_Clear(void*);
void BSResource_EntryDBBase_EmptyLoadQueue(void*);

void BSResource_EntryDB_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_1430837b8;
    Object3* sub2 = (Object3*)&apArg1->m100;
    BSResource_EntryDBBase_EmptyLoadQueue(sub2);
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x20;
        do
        {
            BSResource_EntryBucketQueue_Process(&sub2->m2600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_145975e20 = cur;
    int cur3 = 0x3f;
    Object4* cur2 = (Object4*)&sub2->m2508;
    do
    {
        --cur2;
        BSFixedString_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace f4m_1427b8310

// @f4 0x1427b83c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits   bsresourceentrydb.h:488
namespace f4m_1427b83d0 {
struct Entry_1427b83d0 {
    char data[0x10];
};
struct Object_1427b83d0 {
    char pad00[0x80];
    char member[8];                 // 80
    void* child;                    // 88
    char pad90[0x2078];
    Entry_1427b83d0 entries[64];    // 2108
};
void BSFixedString_dtor(void* member);
void BSResource_REntryCache_Clear(void* member);
void BSResource_DAP_Deallocate(void* child);

// Releases the 64 entries at +0x2108 (last first), then the member at +0x80 and the child at +0x88.
void BSResource_EntryDBBase_dtor(Object_1427b83d0* object)
{
    int count = 63;
    Entry_1427b83d0* entry = object->entries + 64;
    do {
        --entry;
        BSFixedString_dtor(entry);
    } while (--count >= 0);
    BSResource_REntryCache_Clear(object->member);
    BSResource_DAP_Deallocate(object->child);
}
}   // namespace f4m_1427b83d0

// @f4 0x1427b8450
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:346
namespace f4m_1427b8460 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor(NiAVObject* object)
{
    BSResource_REntryCache_Clear(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_1427b8460

// @f4 0x1427b8470
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:449
namespace f4m_1427b8480 {
struct Entry_1427b8480 {
    char data[0x10];
};
struct Object_1427b8480 {
    char pad00[0x2008];
    Entry_1427b8480 entries[64];  // 2008
};
void BSFixedString_dtor(void* member);

// Releases the 64 entries at +0x2008, last first.
void BSResource_Streamer_dtor(Object_1427b8480* object)
{
    int count = 63;
    Entry_1427b8480* entry = object->entries + 64;
    do {
        --entry;
        BSFixedString_dtor(entry);
    } while (--count >= 0);
}
}   // namespace f4m_1427b8480

// @f4 0x1427b84c0
// BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1427b84d0 {
struct ShaderResource
{
    volatile long references;
};

struct ResourcePointer
{
    ShaderResource* resource;

    ResourcePointer& BSTSmartPointer_op_assign(ShaderResource* replacement);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSPrecomputedVisibility_CellVisibilityData_dtor(ShaderResource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t options);

ResourcePointer& ResourcePointer::BSTSmartPointer_op_assign(ShaderResource* replacement)
{
    ShaderResource* previous = resource;
    if (replacement != previous)
    {
        if (replacement)
        {
            _InterlockedIncrement(&replacement->references);
        }
        resource = replacement;

        if (previous && !_InterlockedDecrement(&previous->references))
        {
            BSPrecomputedVisibility_CellVisibilityData_dtor(previous);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return *this;
}
}   // namespace f4m_1427b84d0

// @f4 0x1427b8530
// BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_1427b8540 {
void BSFixedString_op_assign(void*, void*);

void* EntryDBTraits_CArgs_op_assign(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    BSFixedString_op_assign(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_1427b8540

// @f4 0x1427b86b0
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::`scalar deleting destructor'
namespace f4m_1427b86c0 {
// The engine heap manager (an incomplete type: only its address is taken).
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

struct PooledObject
{
    uint64_t unk00;

    void BSResource_EntryDB_dtor();
    PooledObject* BSResource_EntryDB_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: runs the destructor, then frees the block to the engine heap when flags has 0x1 set.
PooledObject* PooledObject::BSResource_EntryDB_scalar_deleting_destructor(uint32_t flags)
{
    BSResource_EntryDB_dtor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427b86c0

// @f4 0x1427b8710
// BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_1427b8720 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* EntryDBTraits_CArgs_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427b8720

// @f4 0x1427b8780
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:365
namespace f4m_1427b8790 {
struct Node
{
    uint8_t unknown000[0x38];
    void* target;
};

struct Entry
{
    uint8_t unknown000[0x10];
};

struct Storage
{
    uint8_t unknown000[0x2008];
    Entry entries[1];
};

struct Heap
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern "C" void* BSFixedString_op_assign(void* destination, void* source, Heap* heap);

void* BSResource_Streamer_AcquireEntry(uint8_t* begin, uint8_t* node, Heap* heap)
{
    void* target = ((Node*)node)->target;
    BSFixedString_op_assign(&heap->unknown008, &((Storage*)begin)->entries[(uint32_t)((node - begin - 0x400) >> 6)], heap);
    ((Node*)node)->target = nullptr;
    return target;
}
}   // namespace f4m_1427b8790

// @f4 0x1427b87d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:562
namespace f4m_1427b87e0 {
struct _1427b87e0_VolInt {
    volatile long v;
    _1427b87e0_VolInt() {}
    explicit _1427b87e0_VolInt(long x) : v(x) {}
};

static __forceinline long _1427b87e0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1427b87e0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl(_1427b87e0_Lock* self, void* arg);
}


struct _1427b87e0_Lock {
    _1427b87e0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1427b87e0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1427b87e0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1427b87e0(void* arg);
};


void _1427b87e0_Lock::WithReadLock_1427b87e0(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1427b87e0

// @f4 0x1427b8880
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:296
namespace f4m_1427b8890 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436cb108;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1436cb108);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436cb108 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1427b8890

// @f4 0x1427b8900
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:92
namespace f4m_1427b8910 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void BSResource_REntryCache_AcquireReadCtrl(volatile long* lock, uint32_t* spin)
{
    long cur = *lock;
    cur &= 0x7fffffff;
    for (;;)
    {
        long comparand = cur;
        long exchange = cur + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == cur)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = *spin;
            if (n < 10000)
            {
                *spin = n + 1;
                Sleep(0);
                cur = *lock;
            }
            else
            {
                Sleep(1);
                cur = *lock;
            }
        }
        else
        {
            cur = prev;
        }
        cur &= 0x7fffffff;
    }
}
}   // namespace f4m_1427b8910

// @f4 0x1427b8990
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:167
namespace f4m_1427b89a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_1427b89a0

// @f4 0x1427b8a10
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSRe   bstobjectarena.h:176
namespace f4m_1427b8a20 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1427b8a20

// @f4 0x1427b8a40
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BS   bstlocklessqueue.h:218
namespace f4m_1427b8a50 {
struct LockFreeQueue_1427b8a50 {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_1427b8a50::BSTLocklessQueue_PtrMultiProdCons_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_1427b8a50

// @f4 0x1427b8b50
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSRe   bstobjectarena.h:554
namespace f4m_1427b8b60 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1427b8b60

// @f4 0x1427b8bc0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::CallFactoryCreate   bsresourceentrydb.h:615
namespace f4m_1427b8bd0 {
// The record whose member at +0x20 is handed on.
struct Recordb8bd0
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Contextb8bd0
{
	void* m_value;  // 00

	~Contextb8bd0() {}
};

void BSVisDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate(Contextb8bd0 a_context, void* a_first, void* a_second, void* a_third, Recordb8bd0* a_record)
{
	BSVisDB_DBTraits_Create(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace f4m_1427b8bd0

// @f4 0x1427b8c00
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_1427b8c10 {
struct EntryNode_1427b8c10 {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode_1427b8c10* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1427b8c10* apEntry);

struct QueueSlot_1427b8c10 {
    EntryNode_1427b8c10* pHead;
    EntryNode_1427b8c10** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1427b8c10* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1427b8c10 {
    QueueSlot_1427b8c10 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1427b8c10* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1427b8c10 {
    uint64_t aHeader[1216];
    BucketQueue_1427b8c10 CancelQueue;

    void CancelEntry(EntryNode_1427b8c10* apEntry);
};

// src: PC_PDB_2019 0x1427b8c10
void EntryDBBase_1427b8c10::CancelEntry(EntryNode_1427b8c10* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_1427b8c10

// @f4 0x1427b8c50
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::CancelLoads   bsresourceentrydb.h:1688
namespace f4m_1427b8c60 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue(void*);

void BSResource_EntryDB_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue(&apArg1->m100);
}
}   // namespace f4m_1427b8c60

// @f4 0x1427b8c60
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSRe   bstobjectarena.h:367
namespace f4m_1427b8c70 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1427b8c70

// @f4 0x1427b8db0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BS   bstlocklessqueue.h:202
namespace f4m_1427b8dc0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_1427b8dc0

// @f4 0x1427b8df0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:756
namespace f4m_1427b8e00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_1427b8e00

// @f4 0x1427b8eb0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSRe   bstobjectarena.h:346
namespace f4m_1427b8ec0 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1427b8ec0

// @f4 0x1427b90d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:770
namespace f4m_1427b90e0 {
struct MemoryManager;
struct Triple
{
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

struct RecordHeader
{
    std::aligned_storage<0x18, 8>::type state;
};

struct Entry;
struct EntryStorage
{
    void* storageOwner;
    Entry* entries;
    uint32_t count;
};

struct ExtendedRecord
{
    RecordHeader header;
    EntryStorage entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
RecordHeader* BSResource_EntryBase_ctor(RecordHeader* header, const Triple& coordinates);

ExtendedRecord* BSResource_REntryCache_Create(const void*, const Triple& coordinates)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    ExtendedRecord* record = static_cast<ExtendedRecord*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(ExtendedRecord), 0, false));
    if (record)
    {
        BSResource_EntryBase_ctor(&record->header, coordinates);
        record->entries.storageOwner = 0;
        record->entries.entries = 0;
        record->entries.count = 0;
        return record;
    }
    return 0;
}
}   // namespace f4m_1427b90e0

// @f4 0x1427b9150
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::Demand   bsresourceentrydb.h:1604
namespace f4m_1427b9160 {
void BSResource_EntryDBBase_Demand(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDB_Demand(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	BSResource_EntryDBBase_Demand(auiArg0 + 0x100, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_1427b9160

// @f4 0x1427b9180
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::Demand   bsresourceentrydb.h:914
namespace f4m_1427b9190 {
struct FUN_1427b9190_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire_2(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
void* BSResource_REntryCache_Acquire(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_op_assign(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry(FUN_1427b9190_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand(FUN_1427b9190_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = BSResource_REntryCache_Acquire_2(&owner->table, key, (void*)&BSResource_REntryCache_NoOpFunctor);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, key))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire(&owner->table, key, &args);
        }
        SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_DemandEntry(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_1427b9190

// @f4 0x1427b9290
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::Demand   bsresourceentrydb.h:1078
namespace f4m_1427b92a0 {
void BSResource_EntryDBBase_Demand(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDBBase_Demand_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	BSResource_EntryDBBase_Demand(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_1427b92a0

// @f4 0x1427b92c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::DemandEntry   bsresourceentrydb.h:723
namespace f4m_1427b92d0 {
// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int BSResource_RHandleType_op_assign(void* owner, Context* second);
void BSFixedString_ctor(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void BSVisDB_DBTraits_Create(RefCountedObject** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, name, second, &found, &state, flag);
    BSResource_RHandleType_op_assign(owner, second);
    if (state == 1) {
        BSFixedString text;
        BSFixedString_ctor(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = BSFixedString_QString(&text);
            }
        }
        BSVisDB_DBTraits_Create(&found, name, extra, &second->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(second);
        BSFixedString_dtor(&text);
    }
    RefCountedObject* owned = found;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace f4m_1427b92d0

// @f4 0x1427b93e0
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::DoLoadIfSameOrBetter   bsresourceentrydb.h:1371
namespace f4m_1427b93f0 {
void BSResource_EntryDBBase_PopIfSameOrBetter(void *adjusted, void *value, bool flag);

void BSResource_EntryDB_DoLoadIfSameOrBetter(void *object, void *value) {
  BSResource_EntryDBBase_PopIfSameOrBetter(static_cast<char *>(object) + 0x100, value, true);
}
}   // namespace f4m_1427b93f0

// @f4 0x1427b93f0
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::DoMergeLoadsFromTo   bsresourceentrydb.h:1369
namespace f4m_1427b9400 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule(&apArg1->m200);
}
}   // namespace f4m_1427b9400

// @f4 0x1427b94f0
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_1427b9500 {
void BSResource_EntryBucketQueue_Process(void* arg0, void* arg1);

void BSResource_EntryDB_FlushReleases(void* base)
{
    char* p = (char*)base + 0x100;
    void* local = p;
    BSResource_EntryBucketQueue_Process((char*)p + 0x2600, &local);
}
}   // namespace f4m_1427b9500

// @f4 0x1427b9530
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_1427b9540 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_2(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor();
extern void* BSResource_REntryCache_AcquireIfExist(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire(char* table, void* key, Handle** handle);
extern void SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire_2(&owner->table, key, BSResource_REntryCache_NoOpFunctor);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, key)) {
                Handle* pointer = &handle;
                entry = BSResource_REntryCache_Acquire(&owner->table, key, &pointer);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_1427b9540

// @f4 0x1427b95f0
// BSTSingletonSDM<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1427b9600 {
extern unsigned char DAT_14671ed80[];
extern void* DAT_145975e20;
void* BSResource_EntryDB_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145975e20 == 0)
    {
        DAT_145975e20 = BSResource_EntryDB_ctor(DAT_14671ed80);
    }
}
}   // namespace f4m_1427b9600

// @f4 0x1427b9620
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > > >::In   bstsingleton.h:101
namespace f4m_1427b9630 {
extern unsigned char DAT_14671ed80[];
extern void* DAT_145975e20;
void* BSResource_EntryDB_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145975e20 == 0)
    {
        DAT_145975e20 = BSResource_EntryDB_ctor(DAT_14671ed80);
    }
}
}   // namespace f4m_1427b9630

// @f4 0x1427b9650
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryD   bstintrusiverbtree.h:94
namespace f4m_1427b9660 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class M> class BSTSmartPointer {};
namespace BSPrecomputedVisibility { class CellVisibilityData; namespace BSVisDB { struct DBTraits {}; } }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
            BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >,
    64> Traits_1427b9660;

extern "C" const Traits_1427b9660::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline Traits_1427b9660::StreamRequestKey Traits_1427b9660::RBTNodeAccess::GetKey(const Traits_1427b9660::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1427b9660
template <>
void BSTIntrusiveRBTree<
    Traits_1427b9660::StreamRequest,
    Traits_1427b9660::StreamRequestKey,
    Traits_1427b9660::RBTNodeAccess>::Insert(
    Traits_1427b9660::StreamRequest*& arpTreeRoot,
    Traits_1427b9660::StreamRequest* apInsertNode,
    Traits_1427b9660::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1427b9660::StreamRequest* pparent;
    Traits_1427b9660::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1427b9660::StreamRequestKey& insertKey = Traits_1427b9660::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1427b9660::StreamRequestKey& curKey = Traits_1427b9660::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1427b9660::StreamRequest* cur = apInsertNode;
        Traits_1427b9660::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1427b9660::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1427b9660::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1427b9660::StreamRequest* grandParent = Traits_1427b9660::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1427b9660

// @f4 0x1427b9860
// BSTSingletonSDM<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1427b9870 {
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits();
};

extern BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits* g_145975e20;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraitsSDM::KillSDM()
{
    if (g_145975e20) {
        g_145975e20->~BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits();
        g_145975e20 = nullptr;
    }
}
}   // namespace f4m_1427b9870

// @f4 0x1427b9890
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > > >::Ki   bstsingleton.h:128
namespace f4m_1427b98a0 {
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits();
};

extern BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits* g_145975e20;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>>>
struct BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraitsSDMBase::KillSDM()
{
    if (g_145975e20) {
        g_145975e20->~BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits();
        g_145975e20 = nullptr;
    }
}
}   // namespace f4m_1427b98a0

// @f4 0x1427b9a60
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BS   bstlocklessqueue.h:289
namespace f4m_1427b9a70 {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing1427b9a70 {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_1427b9a70(LockFreePointerRing1427b9a70* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_1427b9a70

// @f4 0x1427b9b10
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:69
namespace f4m_1427b9b20 {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor()
{
}
}   // namespace f4m_1427b9b20

// @f4 0x1427b9b20
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSRe   bstobjectarena.h:66
namespace f4m_1427b9b30 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1427b9b30

// @f4 0x1427b9b30
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSRe   bstobjectarena.h:68
namespace f4m_1427b9b40 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1427b9b40

// @f4 0x1427b9cf0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::PopIfSameOrBetter   bsresourceentrydb.h:947
namespace f4m_1427b9d00 {
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* data;
};

namespace BSPrecomputedVisibility
{
    class CellVisibilityData;
    namespace BSVisDB { struct DBTraits {}; }
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* ptr;
};

namespace BSResource
{

struct EntryBase
{
    char pad[0x40];
};

struct EntryDBBaseUtil
{
    char pad[0x80];
};

template <class DB>
class EntryDB;

template <class DB, class Database>
struct EntryDBTraits
{
    struct CArgs
    {
        CArgs() {}
        void* unknown;
        BSFixedString name;
    };
};

template <class T, class CArgs>
class Entry : public EntryBase
{
public:
    T data;
};

template <class E, class DB>
class RHandleType
{
public:
    typedef E EntryType;
    E* pEntry;
};

template <class Handle, int N>
class Streamer
{
public:
    typedef typename Handle::EntryType EntryType;
    EntryType* PopRequestIfSameOrBetter(unsigned int aPriority,
        EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,
        EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs& cargs) throw();
    char pad[0x2600];
};

typedef EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,
    EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > Traits_1427b9d00;

typedef Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,
    BSTSmartPointerIntrusiveRefCount>, Traits_1427b9d00::CArgs> VisEntry;

typedef RHandleType<VisEntry, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > VisHandle;

template <class Traits>
class EntryDBBase : public EntryDBBaseUtil
{
protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy) throw();

private:
    bool LoadEntryFromQueue(VisEntry* entry, const Traits_1427b9d00::CArgs& cargs, bool abSkipIfBusy) throw();

public:
    char ECache[0x80];
    Streamer<VisHandle, 64> EStreamer;
};

// src: PC_PDB_2019 0x1427b9d00
template <>
bool EntryDBBase<Traits_1427b9d00>::PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy) throw()
{
    Traits_1427b9d00::CArgs cargs;
    VisEntry* entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool result = entry != 0;
    if (result)
    {
        if (!LoadEntryFromQueue(entry, cargs, abSkipIfBusy))
        {
            entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
            while (entry != 0)
            {
                if (LoadEntryFromQueue(entry, cargs, abSkipIfBusy))
                    break;
                entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
            }
        }
    }
    return result;
}

}
}   // namespace f4m_1427b9d00

// @f4 0x1427b9fb0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:273
namespace f4m_1427b9fc0 {
struct TrackedTreeObj_1427b9fc0 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_1427b9fc0 {
    uint64_t fields0[2];
    TaggedRBNode_1427b9fc0* left;
    TaggedRBNode_1427b9fc0* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_1427b9fc0* obj;

    TaggedRBNode_1427b9fc0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1427b9fc0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_1427b9fc0 {
    uint8_t headerData[0x2490];
    TaggedRBNode_1427b9fc0* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove(TaggedRBNode_1427b9fc0* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_1427b9fc0* PruneExpiredTreeNodes_1427b9fc0(RBTreeOwner_1427b9fc0* owner, TaggedRBNode_1427b9fc0** freeList) {
    TaggedRBNode_1427b9fc0* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_1427b9fc0* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_1427b9fc0* child = cur;
        TaggedRBNode_1427b9fc0* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_1427b9fc0* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_1427b9fc0

// @f4 0x1427ba260
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_1427ba270 {
namespace BSResource {

struct Entry_1427ba270 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_1427ba270 {
    const char* pData;
};

struct CArgs_1427ba270 {
    uint64_t pad0;
    BSFixedString_1427ba270 str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_1427ba270* BSFixedString_ctor_3(BSResource::BSFixedString_1427ba270* dst, const char* src);
BSResource::BSFixedString_1427ba270* BSFixedString_ctor_2(BSResource::BSFixedString_1427ba270* dst, const BSResource::BSFixedString_1427ba270* src);
void BSFixedString_dtor(BSResource::BSFixedString_1427ba270* str);
bool BSResource_Streamer_Request(void* streamer, BSResource::Entry_1427ba270* entry, uint32_t prio, const BSResource::CArgs_1427ba270* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue(void* db, BSResource::Entry_1427ba270* entry, const BSResource::CArgs_1427ba270* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase_1427ba270 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_1427ba270* apEntry, uint32_t auiPriority, const CArgs_1427ba270& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x1427ba270
uint32_t EntryDBBase_1427ba270::QueueToStreamer(const char* apPath, Entry_1427ba270* apEntry, uint32_t auiPriority, const CArgs_1427ba270& arArgs) {
    BSFixedString_1427ba270 tmp;
    BSFixedString_1427ba270* pTmp = BSFixedString_ctor_3(&tmp, apPath);

    CArgs_1427ba270 local;

    BSFixedString_ctor_2(&local.str, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!BSResource_Streamer_Request(kStreamer, apEntry, auiPriority, &local)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter(this, minPrio, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&local.str);
    return res;
}

} // namespace BSResource
}   // namespace f4m_1427ba270

// @f4 0x1427ba500
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryD   bstintrusiverbtree.h:204
namespace f4m_1427ba510 {
struct TaggedRBNode_1427ba510 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1427ba510* left;
    TaggedRBNode_1427ba510* right;
    TaggedRBNode_1427ba510** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1427ba510* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1427ba510*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1427ba510* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove(TaggedRBNode_1427ba510** rootPtr, TaggedRBNode_1427ba510*& x, TaggedRBNode_1427ba510*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_1427ba510** rootPtr, TaggedRBNode_1427ba510*& x, TaggedRBNode_1427ba510*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1427ba510(TaggedRBNode_1427ba510* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1427ba510** rootPtr = node->rootPtr;
    TaggedRBNode_1427ba510* x;
    TaggedRBNode_1427ba510* xParent;
    TaggedRBNode_1427ba510* y = node;
    TaggedRBNode_1427ba510* cx;
    TaggedRBNode_1427ba510* cp;

    TaggedRBNode_1427ba510* left = node->left;
    TaggedRBNode_1427ba510* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_1427ba510* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_1427ba510

// @f4 0x1427ba6a0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSRe   bstobjectarena.h:105
namespace f4m_1427ba6b0 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_1427ba6b0

// @f4 0x1427ba720
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:881
namespace f4m_1427ba730 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1436cb108;

struct _1427ba730_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1427ba730 {
    uint64_t f00;
    _1427ba730_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1427ba730_Page {
    _1427ba730_Entry* items[128];
    _1427ba730_Page* next;
};

struct _1427ba730_Iter {
    _1427ba730_Entry** cur;
    _1427ba730_Page* page;

    _1427ba730_Iter(_1427ba730_Entry** c, _1427ba730_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1427ba730_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _1427ba730_Alloc {
    uint64_t unk00;
    _1427ba730_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _1427ba730_ChunkQueue {
    _1427ba730_Alloc alloc;
    _1427ba730_Page* head;
    _1427ba730_Page** tailNext;
    _1427ba730_Page* tail;
    _1427ba730_Page* freeList;
    _1427ba730_Entry** tailEnd;
    _1427ba730_Entry** headPtr;
    uint32_t count;

    _1427ba730_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1427ba730_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _1427ba730_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1427ba730_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1427ba730_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_1427ba730_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_1427ba730_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1427ba730_Entry** EndPtr() const {
        _1427ba730_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1427ba730_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1427ba730_Iter(EndPtr(), NULL)
            : _1427ba730_Iter(head ? headPtr : NULL, head);
    }

    _1427ba730_Iter End() const {
        return _1427ba730_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1427ba730::RehashClearTombstones() {
    if (count != 0) {
        _1427ba730_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1427ba730_Entry* const* slot = &buckets[i];
            _1427ba730_Entry* e = *slot;
            if (e && e != (_1427ba730_Entry*)&DAT_1436cb108) {
                _1427ba730_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1427ba730_Iter it = queue.Begin();
        _1427ba730_Iter end = queue.End();
        while (it != end) {
            _1427ba730_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1427ba730_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_1427ba730

// @f4 0x1427ba9a0
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::Request   bsresourceentrydb.h:1429
namespace f4m_1427ba9b0 {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

extern void (*DAT_1436d8c38)();

uint32_t BSResource_EntryDBBase_Request(uint8_t* object, int mode, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value);

uint32_t BSResource_EntryDB_Request(Object* object, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value)
{
    uint32_t result = BSResource_EntryDBBase_Request(&object->unknown100, 0, source, context, flags, count, value);
    if (result == 6)
    {
        DAT_1436d8c38();
    }
    return result;
}
}   // namespace f4m_1427ba9b0

// @f4 0x1427ba9f0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_1427baa00 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_2(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire(void* table, void* key, void*** ref);
void BSResource_RHandleType_op_assign(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = BSResource_REntryCache_Acquire_2(container->sub_80, key, &BSResource_REntryCache_NoOpFunctor);
    } else {
        item = BSResource_REntryCache_AcquireIfExist(container->sub_80, key);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire(container->sub_80, key, &handleRef);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_RequestEntry(container, arg, item, slot, number, extra);
}
}   // namespace f4m_1427baa00

// @f4 0x1427baaf0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::Request   bsresourceentrydb.h:1001
namespace f4m_1427bab00 {
void BSResource_EntryDBBase_Request(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void BSResource_EntryDBBase_Request_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	BSResource_EntryDBBase_Request(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, (unsigned int)auiArg4, auiArg5);
}
}   // namespace f4m_1427bab00

// @f4 0x1427bab20
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:460
namespace f4m_1427bab30 {
// Provider with a virtual query in slot 3.
struct Provider {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual uint64_t Query();
};

// Holder of an optional provider at +0x10.
struct Binding {
    uint64_t field_00;
    uint64_t field_08;
    Provider* provider;
};

struct NameSource {
    uint64_t field_00;
    BSFixedString name;
};

struct Element {
    uint64_t field_00;
    BSFixedString name;
};

struct Entry {
    uint64_t key;
    uint64_t value;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    Binding* binding;
};

struct Table {
    uint64_t field_00;
};

struct Registry {
    uint8_t pad_0000[0x400];
    Entry entries[0x40];
    Table table;
    uint8_t pad_1408[0x1a00 - 0x1408];
    void* pool;
    uint8_t pad_1a08[0x2000 - 0x1a08];
    Element elements[0x48];
    uint32_t counter;
};

Entry* BSTLocklessQueue_PtrMultiProdCons_Next(void* pool);
void BSTLocklessQueue_PtrMultiProdCons_Add(Table* table, Entry* entry);
void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

bool BSResource_Streamer_Request(Registry* registry, Binding* binding, uint32_t kind, NameSource* name)
{
    Entry* entry = BSTLocklessQueue_PtrMultiProdCons_Next(&registry->pool);
    if (entry == nullptr) {
        return false;
    }
    Element* element = &registry->elements[static_cast<uint32_t>(entry - registry->entries)];
    if (element != nullptr) {
        BSFixedString_ctor_2(&element->name, &name->name);
    }
    uint32_t serial = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&registry->counter), 1)) + 1;
    uint64_t result = binding->provider != nullptr ? binding->provider->Query() : 0;
    uint64_t key = (static_cast<uint64_t>(kind) << 32) | (result >> 32);
    uint64_t value = ((result & 0xffffffff) << 32) | serial;
    entry->binding = binding;
    entry->field_30 = 0;
    entry->key = key;
    entry->value = value;
    BSTLocklessQueue_PtrMultiProdCons_Add(&registry->table, entry);
    return true;
}
}   // namespace f4m_1427bab30

// @f4 0x1427bac10
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_1427bac20 {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_op_assign(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, key, &status, value);
    BSResource_RHandleType_op_assign(other, key);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_1427bac20

// @f4 0x1427baca0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:478
namespace f4m_1427bacb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace PrecomputedVisibilityStreaming {

enum { RequestCapacity = 64, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue;
extern StreamRequest* BSTIntrusiveRBTree_Search(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BSPrecomputedVisibility::BSVisDB entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList(queue, &discard.head);
}

} // namespace PrecomputedVisibilityStreaming
}   // namespace f4m_1427bacb0

// @f4 0x1427bb090
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSRe   bstobjectarena.h:72
namespace f4m_1427bb0a0 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1427bb0a0

// @f4 0x1427bb120
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:325
namespace f4m_1427bb130 {
struct TreeKey
{
	uint64_t high;
	uint64_t low;
};

struct TreeNode
{
	TreeKey key;
	TreeNode* left;
	TreeNode* right;
	TreeNode* parent;
	uint64_t color;
};

// Shared sentinel node that stands in for null children.
extern TreeNode BSResource_StreamerTraits_MaxKeyValue;

void BSTIntrusiveRBTree_Insert(TreeNode** root, TreeNode* node, TreeNode** inserted);

struct NodePtr
{
	TreeNode* node;

	NodePtr(TreeNode* n) : node(n) {}
};

inline bool KeyLess(const NodePtr& lhs, const NodePtr& rhs)
{
	bool sameHigh = lhs.node->key.high == rhs.node->key.high;
	bool lowLess = lhs.node->key.low < rhs.node->key.low;
	bool highLess = lhs.node->key.high < rhs.node->key.high;
	return (lowLess & sameHigh) | highLess;
}

inline NodePtr NilIfNull(TreeNode* n)
{
	return n ? NodePtr(n) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue);
}

// Inserts a node into the owner's tree and keeps the cached smallest node current.
void BSResource_Streamer_ScheduleRequest(char* owner, TreeNode* node)
{
	TreeNode** first = reinterpret_cast<TreeNode**>(owner + 0x2490);
	if (KeyLess(NilIfNull(node), NilIfNull(*first)))
		*first = node;
	TreeNode* inserted;
	BSTIntrusiveRBTree_Insert(reinterpret_cast<TreeNode**>(owner + 0x2488), node, &inserted);
}
}   // namespace f4m_1427bb130

// @f4 0x1427bb1b0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:311
namespace f4m_1427bb1c0 {
struct TreeNode_1427bb1c0 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_1427bb1c0* next;
};

struct NodePtr_1427bb1c0 {
    TreeNode_1427bb1c0* p;
    NodePtr_1427bb1c0(TreeNode_1427bb1c0* x) : p(x) {}
    NodePtr_1427bb1c0(const NodePtr_1427bb1c0& o) : p(o.p) {}
};

extern TreeNode_1427bb1c0 BSResource_StreamerTraits_MaxKeyValue;
extern "C" void BSTIntrusiveRBTree_Insert(void* tree, TreeNode_1427bb1c0* node, TreeNode_1427bb1c0** outInserted);

struct Owner_1427bb1c0 {
    uint8_t headerBlock[0x2488];
    void* treeRoot;
    TreeNode_1427bb1c0* minNode;
};

static inline bool KeyLess_1427bb1c0(const TreeNode_1427bb1c0* a, const TreeNode_1427bb1c0* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x2488)
void SpliceListToTree_1427bb1c0(Owner_1427bb1c0* owner, TreeNode_1427bb1c0** listHead) {
    TreeNode_1427bb1c0* node = *listHead;
    while (node != 0) {
        TreeNode_1427bb1c0* next = node->next;
        NodePtr_1427bb1c0 curMin = owner->minNode ? NodePtr_1427bb1c0(owner->minNode) : NodePtr_1427bb1c0(&BSResource_StreamerTraits_MaxKeyValue);
        if (KeyLess_1427bb1c0(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_1427bb1c0* inserted;
        BSTIntrusiveRBTree_Insert(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_1427bb1c0

// @f4 0x1427bb270
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryD   bstintrusiverbtree.h:349
namespace f4m_1427bb280 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_1427bb280

// @f4 0x1427bb3a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:814
namespace f4m_1427bb3b0 {
struct HashKey_1427bb3b0
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1427bb3b0** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1427bb3b0* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1427bb3b0** BSResource_REntryCache_Search(HashTable* table, const HashKey_1427bb3b0* key, HashKey_1427bb3b0* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1427bb3b0** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1427bb3b0** slot = &table->entries[index];
        HashKey_1427bb3b0* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_1427bb3b0

// @f4 0x1427bb600
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:156
namespace f4m_1427bb610 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_1427bb610 {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl(LockVal_1427bb610* lockVal, uint32_t* spinCount) {
    LockVal_1427bb610 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_1427bb610 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_1427bb610

// @f4 0x1427bb6c0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:352
namespace f4m_1427bb6d0 {
struct Object_1427bb6d0 {
    char pad00[0x2490];
    void* current;  // 2490
};
void* BSTIntrusiveRBTree_Iterate(void* item);
void BSTIntrusiveRBTree_Remove(void* item);

// Moves the current item on (BSTIntrusiveRBTree_Iterate) when it is item, then runs BSTIntrusiveRBTree_Remove on item.
void BSResource_Streamer_UnscheduleRequest(Object_1427bb6d0* object, void* item)
{
    if (item == object->current) {
        object->current = BSTIntrusiveRBTree_Iterate(item);
    }
    BSTIntrusiveRBTree_Remove(item);
}
}   // namespace f4m_1427bb6d0

// @f4 0x1427bb700
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::UserFlush   bsresourceentrydb.h:1377
namespace f4m_1427bb710 {
// Returns zero.
int BSResource_EntryDB_UserFlush() { return 0; }
}   // namespace f4m_1427bb710

// @f4 0x142b49b40
// BSPrecomputedVisibility::BSVisDB::`dynamic initializer for 'VisID''   bsvisdb.cpp:70
namespace f4m_142b49b50 {
// Tail-call stub: the shared symbol map has no name at 0x142b49b50.
// src: disassembled entry (no RTTI/string/mapping provenance available).
extern "C" char BSPrecomputedVisibility_BSVisDB_VisID[];
extern "C" void BSResource_ID_ctor(void* object, const char* kind);

void BSPrecomputedVisibility_BSVisDB_init_VisID()
{
    BSResource_ID_ctor(&BSPrecomputedVisibility_BSVisDB_VisID, ".uvd");
}
}   // namespace f4m_142b49b50
