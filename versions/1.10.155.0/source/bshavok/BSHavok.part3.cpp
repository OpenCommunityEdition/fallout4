#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141dbace0
// BSHavok::InitSDM   bshavok.cpp:110
namespace f4m_141dbacf0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (anonymous-namespace vtable name); event sink that sets up Havok memory for new threads.
struct HavokThreadMemorySink;

// The sink singleton and its static storage.
extern HavokThreadMemorySink* DAT_1465442f0;
extern char DAT_146544300[];

// Havok base system start-up (runs in its own memory context).
void bhkWorld_InitSystem() throw();
// HavokThreadMemorySink constructor (also records itself as the singleton); returns the object.
HavokThreadMemorySink* HavokThreadMemorySink_ctor(void* where) throw();

// src: reasoned name; starts the Havok base system, then creates the thread memory sink once.
void InitializeHavokSystem()
{
    MemoryContextScope scope(0x32);
    bhkWorld_InitSystem();
    if (!DAT_1465442f0)
        DAT_1465442f0 = HavokThreadMemorySink_ctor(DAT_146544300);
}
}   // namespace f4m_141dbacf0

// @f4 0x141dbad50
// BSHavok::KillSDM   bshavok.cpp:118
namespace f4m_141dbad60 {
struct Instance_141dbad60 {
    virtual void Destroy(uint32_t flags);
};

extern Instance_141dbad60* DAT_1465442f0;  // the current instance

void bhkWorld_QuitSystem();

// Destroys the current instance DAT_1465442f0 (its first virtual function, flags 0) and clears it, then runs
// bhkWorld_QuitSystem.
void BSHavok_KillSDM()
{
    if (DAT_1465442f0) {
        DAT_1465442f0->Destroy(0);
        DAT_1465442f0 = 0;
    }
    bhkWorld_QuitSystem();
}
}   // namespace f4m_141dbad60

// @f4 0x141dbb060
// BSTScatterTableKernel<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:606
namespace f4m_141dbb070 {
class BSThread;
class bhkThreadMemoryRouter
{
public:
    ~bhkThreadMemoryRouter();
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    volatile long lRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPointer;
        if (p && !_InterlockedDecrement(&p->lRefCount))
            delete p;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* pPointer;
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple& operator=(const BSTTuple& arRHS)
    {
        if (&arRHS != this) {
            First = arRHS.First;
            Second = arRHS.Second;
        }
        return *this;
    }
    T1 First;
    T2 Second;
};

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry() { pNext = 0; }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    K Key;                          // +0x00
    V Value;                        // +0x08
    BSTScatterTableEntry* pNext;    // +0x18
};

template <class K, class V, unsigned int N, template <class> class HashPolicy>
struct BSTStaticHashMapBase
{
    template <class E>
    struct Allocator;
};

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor
    {
        bool operator()(value_type& arValue)
        {
            rValue = arValue;
            return true;
        }
        value_type& rValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor);

    unsigned int uiPad00;
    unsigned int uiCapacity;    // +0x04
    unsigned int uiFree;        // +0x08
    unsigned int uiLastFree;    // +0x0c
    entry_type* pSentinel;      // +0x10
};

typedef BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount>, unsigned int> RouterTuple;
typedef BSTScatterTableEntry<const BSThread*, RouterTuple, BSTScatterTableDefaultKVStorage> RouterEntry;
typedef BSTScatterTableTraits<const BSThread*, RouterTuple, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const BSThread*>,
    BSTStaticHashMapBase<const BSThread*, RouterTuple, 96, BSTScatterTableDefaultHashPolicy>::Allocator<RouterEntry>,
    128> RouterTraits;
typedef BSTScatterTableKernel<RouterTraits> RouterKernel;

// src: PC_PDB_2019 0x141dbb070
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (pEntry->pNext) {
            entry_type* pPrev = 0;
            do {
                if (pEntry->Key == arKey && arFunctor(pEntry->Value)) {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pSentinel) {
                        if (pPrev)
                            pPrev->pNext = pSentinel;
                        pEntry->~entry_type();
                    } else {
                        pEntry->~entry_type();
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pSentinel);
        }
    }
    return bRemoved;
}

template bool RouterKernel::ConditionalRemoveAt<RouterKernel::AlwaysMatchExtractValueFunctor>(RouterEntry*, unsigned int, const BSThread* const&, RouterKernel::AlwaysMatchExtractValueFunctor&);
}   // namespace f4m_141dbb070

// @f4 0x141dbb310
// BSTScatterTableKernel<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:438
namespace f4m_141dbb320 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSThread;
struct RouterObject {
    volatile long refCount;
};
struct RouterPtr {
    RouterObject* pPtr;
    RouterPtr(const RouterPtr& arOther) : pPtr(arOther.pPtr) {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->refCount);
    }
    RouterPtr& BSTSmartPointer_op_assign(const RouterPtr& arOther);
};
struct RouterValue {
    RouterPtr router;
    unsigned int uiCount;
    RouterValue(const RouterValue& arOther) : router(arOther.router), uiCount(arOther.uiCount) {}
    RouterValue& operator=(const RouterValue& arOther) {
        if (&arOther != this) {
            router.BSTSmartPointer_op_assign(arOther.router);
            uiCount = arOther.uiCount;
        }
        return *this;
    }
};
struct HandlePair {
    BSThread const* key;
    RouterValue value;
    HandlePair(BSThread const* const& aKey, const RouterValue& aValue) : key(aKey), value(aValue) {}
};
struct HandleEntry {
    HandlePair pair;
    HandleEntry* next;
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt(HandleEntry* apTable, unsigned int auiHashValue, BSThread const* const& aKey, const RouterValue& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x141dbb320
bool HandleKernel::BSTScatterTableKernel_SetAt(HandleEntry* apTable, unsigned int auiHashValue, BSThread const* const& aKey, const RouterValue& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            new (&pEntry->pair) HandlePair(aKey, aValue);
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->pair.key == aKey) {
                    pIter->pair.value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->pair.key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        new (&pFree->pair) HandlePair(aKey, aValue);
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        new (&pEntry->pair) HandlePair(aKey, aValue);
                                    pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_141dbb320

// @f4 0x141dbb4c0
// BSTScatterTableBase<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:1058
namespace f4m_141dbb4d0 {
extern "C" {
void BSCRC32_GenerateCRC(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash(void* self);
}

struct EntryOwner_141dbb4d0
{
    char pad_0[0x1018];
    void* entryList_1018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_141dbb4d0(EntryOwner_141dbb4d0* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt(self, self->entryList_1018, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAt(self, self->entryList_1018, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_141dbb4d0

// @f4 0x141dbb980
// BSTSingletonSDM<`anonymous namespace'::HavokThreadMemorySink,BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<`anonymous namespace'::HavokThreadMemorySink,BSTSingletonSDMOpStaticBuffer>   bstsingleton.h:179
namespace f4m_141dbb990 {
extern void* DAT_1465442f0;

void BSTSingletonSDM_dtor()
{
    DAT_1465442f0 = 0;
}
}   // namespace f4m_141dbb990

// @f4 0x141dbb990
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::HavokThreadMemorySink,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::HavokThreadMemorySink> > >::~BSTSingletonSDMBase<BSTSDMTraits<`anonym   bstsingleton.h:92
namespace f4m_141dbb9a0 {
extern void* DAT_1465442f0;

void BSTSingletonSDMBase_dtor()
{
    DAT_1465442f0 = 0;
}
}   // namespace f4m_141dbb9a0

// @f4 0x141dbb9a0
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::HavokThreadMemorySink>::~BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::HavokThreadMemorySink>   bstsingleton.h:210
namespace f4m_141dbb9b0 {
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_dtor()
{
}
}   // namespace f4m_141dbb9b0

// @f4 0x141dbbaa0
// `anonymous namespace'::HavokThreadMemorySink::~HavokThreadMemorySink   bshavok.cpp:91
namespace f4m_141dbbab0 {
extern unsigned char DAT_142e43738[];  // HavokThreadMemorySink vftable
extern unsigned char DAT_142e137f0[];  // BSTEventSink<BSThreadEvent::ThreadEvent> vftable
extern unsigned char DAT_1438cc980[];  // MemoryManager buffer
extern unsigned DAT_1438cce00;         // MemoryManager init fence
extern unsigned DAT_143853c8c;         // thread-memory map size
extern unsigned DAT_143853c90;         // thread-memory map free count
extern unsigned DAT_143853c94;         // thread-memory map last free count
extern void* DAT_143854ca0;            // thread-memory map table
extern void* DAT_1465442f0;            // singleton instance pointer

// Thread-local allocation tag at .tls + 0x9c0.
extern "C" __declspec(thread) int etMemContextS;

extern void BSThreadEvent_UnregisterSink(void* apSink);                        // BSThreadEvent::UnregisterSink
extern void BSTScatterTableKernel_NoOpFunctor(void* apKey, void* apValue);          // map slot functor
extern void bhkThreadMemoryRouter_dtor(void* apRouter);                      // bhkThreadMemoryRouter::~bhkThreadMemoryRouter
extern void MemoryManager_UpdateInitState(void* apBuffer, void* apFence);       // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(void* apBuffer, void* apObject, bool abZero); // MemoryManager::Deallocate

// One slot of the thread-memory router map.  src: PDB 1.10.155
struct RouterTableEntry
{
    const void* pKey;              // 0x00  BSThread const*
    void* pRouter;                 // 0x08  BSTSmartPointer<bhkThreadMemoryRouter>
    unsigned int uiHash;           // 0x10
    char pad[4];                   // 0x14
    RouterTableEntry* pNext;       // 0x18
};

// Saves the thread-local allocation tag on construction.
struct ThreadMemorySinkTagGuard
{
    int saved;
    ThreadMemorySinkTagGuard() : saved(etMemContextS) { etMemContextS = 50; }
};

struct HavokThreadMemorySink
{
    void* __vftable;  // 0x00
};

// ~HavokThreadMemorySink  // src: PC_PDB_2019 0x141dbbab0
void HavokThreadMemorySink_dtor(HavokThreadMemorySink* self)
{
    self->__vftable = (void*)DAT_142e43738;
    ThreadMemorySinkTagGuard guard;

    BSThreadEvent_UnregisterSink(DAT_1465442f0);

    RouterTableEntry* pTable = (RouterTableEntry*)DAT_143854ca0;
    unsigned int uiSize;
    if (pTable != nullptr)
    {
        uiSize = DAT_143853c8c;
        if (uiSize != 0)
        {
            do
            {
                --uiSize;
                if (pTable->pNext != nullptr)
                {
                    BSTScatterTableKernel_NoOpFunctor(&pTable->pKey, &pTable->pRouter);
                    void* pRouter = pTable->pRouter;
                    pTable->pNext = nullptr;
                    if (pRouter != nullptr &&
                        _InterlockedDecrement((long*)pRouter) == 0)
                    {
                        bhkThreadMemoryRouter_dtor(pRouter);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(DAT_1438cc980, pRouter, false);
                    }
                }
                ++pTable;
            } while (uiSize != 0);
            uiSize = DAT_143853c8c;
        }
    }
    else
    {
        uiSize = 0;
        DAT_143853c8c = 0;
    }

    DAT_143853c90 = uiSize;
    DAT_143853c94 = uiSize;
    etMemContextS = guard.saved;
    DAT_1465442f0 = nullptr;
    self->__vftable = (void*)DAT_142e137f0;
}
}   // namespace f4m_141dbbab0

// @f4 0x141dbbe10
// `anonymous namespace'::HavokThreadMemorySink::`scalar deleting destructor'
namespace f4m_141dbbe20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void HavokThreadMemorySink_dtor(void*, int);

void* HavokThreadMemorySink_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HavokThreadMemorySink_dtor(apArg1, apArg2);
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
}   // namespace f4m_141dbbe20

// @f4 0x141dbc160
// BSTSingletonSDM<`anonymous namespace'::HavokThreadMemorySink,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141dbc170 {
extern unsigned char DAT_146544300[];
extern void* DAT_1465442f0;
void* HavokThreadMemorySink_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1465442f0 == 0)
    {
        DAT_1465442f0 = HavokThreadMemorySink_ctor(DAT_146544300);
    }
}
}   // namespace f4m_141dbc170

// @f4 0x141dbc190
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::HavokThreadMemorySink,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::HavokThreadMemorySink> > >::InitSDM   bstsingleton.h:101
namespace f4m_141dbc1a0 {
extern unsigned char DAT_146544300[];
extern void* DAT_1465442f0;
void* HavokThreadMemorySink_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1465442f0 == 0)
    {
        DAT_1465442f0 = HavokThreadMemorySink_ctor(DAT_146544300);
    }
}
}   // namespace f4m_141dbc1a0

// @f4 0x141dbc1e0
// BSTSingletonSDM<`anonymous namespace'::HavokThreadMemorySink,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141dbc1f0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_1465442f0;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_1465442f0) {
        DAT_1465442f0->Destroy(false);
        DAT_1465442f0 = nullptr;
    }
}
}   // namespace f4m_141dbc1f0

// @f4 0x141dbc210
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::HavokThreadMemorySink,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::HavokThreadMemorySink> > >::KillSDM   bstsingleton.h:128
namespace f4m_141dbc220 {
// `anonymous_namespace'::HavokThreadMemorySink: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_HavokThreadMemorySink {
public:
    virtual ~Anonymous_namespace_HavokThreadMemorySink();
};

extern Anonymous_namespace_HavokThreadMemorySink* g_1465442f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::HavokThreadMemorySink,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::HavokThreadMemorySink>>>
struct Anonymous_namespace_HavokThreadMemorySinkSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_HavokThreadMemorySinkSDMBase::KillSDM()
{
    if (g_1465442f0) {
        g_1465442f0->~Anonymous_namespace_HavokThreadMemorySink();
        g_1465442f0 = nullptr;
    }
}
}   // namespace f4m_141dbc220

// @f4 0x141dbc870
// BSTScatterTableKernel<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:370
namespace f4m_141dbc880 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141dbc880

// @f4 0x142af85d0
// `dynamic initializer for '`anonymous namespace'::HavokThreadMemorySink::HavokThreadMemoryMap''   bshavok.cpp:102
namespace f4m_142af85e0 {
void destroy_HavokThreadMemoryMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_HavokThreadMemoryMap()
{
    atexit_f(destroy_HavokThreadMemoryMap);
}
}   // namespace f4m_142af85e0

// @f4 0x142af85e0
// `dynamic initializer for '`anonymous namespace'::HavokThreadMemorySink::MapLock''   bshavok.cpp:103
namespace f4m_142af85f0 {
void destroy_MapLock();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MapLock()
{
    atexit_f(destroy_MapLock);
}
}   // namespace f4m_142af85f0

// @f4 0x142af85f0
// `anonymous namespace'::`dynamic initializer for 'HavokStackThreadNameSC''   bshavok.cpp:24
namespace f4m_142af8600 {
class BSFixedString;

extern BSFixedString HavokStackThreadNameSC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HavokStackThreadNameSC();

// src: The initializer's string literal supplies the name.
void InitializeBSThreadFixedString()
{
    BSFixedString_ctor(&HavokStackThreadNameSC_f, "BSThread");
    atexit_f(destroy_HavokStackThreadNameSC);
}
}   // namespace f4m_142af8600

// @f4 0x142af8620
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af8630 {
extern float DAT_142c48d60;
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_142af8630

// @f4 0x142af8640
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af8650 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1465442e4;
extern float DAT_1465442e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1465442e4 = fBS2HkScaleSC_f;
	DAT_1465442e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af8650

// @f4 0x142c00420
// `dynamic atexit destructor for '`anonymous namespace'::HavokThreadMemorySink::HavokThreadMemoryMap''
namespace f4m_142c00430 {
extern unsigned char DAT_143853c88[];
void BSTScatterTableBase_KillTable(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor(void*);
void BSTScatterTableKernel_NoOpFunctor();

void destroy_HavokThreadMemoryMap()
{
    BSTScatterTableBase_KillTable(DAT_143853c88, BSTScatterTableKernel_NoOpFunctor, 1);
    BSTScatterTableKernel_dtor(DAT_143853c88);
}
}   // namespace f4m_142c00430

// @f4 0x142c00450
// `dynamic atexit destructor for '`anonymous namespace'::HavokThreadMemorySink::MapLock''
namespace f4m_142c00460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MapLock()
{
}
}   // namespace f4m_142c00460

// @f4 0x142c00460
// `anonymous namespace'::`dynamic atexit destructor for 'HavokStackThreadNameSC''
namespace f4m_142c00470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HavokStackThreadNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_HavokStackThreadNameSC() { BSFixedString_dtor(&HavokStackThreadNameSC_f); }
}   // namespace f4m_142c00470
