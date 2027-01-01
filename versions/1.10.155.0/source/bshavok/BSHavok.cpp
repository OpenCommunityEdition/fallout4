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

// @f4 0x141dbb020
// BSCRC32::CRC<BSThread const *>   bscrc32.h:107
namespace f4m_141dbb030 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141dbb030

// @f4 0x141dbb040
// BSCRC32::CRC<BSThread const *>   bscrc32.h:96
namespace f4m_141dbb050 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_141dbb050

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

// @f4 0x141dbb180
// BSTScatterTableKernel<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:342
namespace f4m_141dbb190 {
void BSTSmartPointer_op_assign(void* dest, void* src);

struct HashNode_141dbb190 {
    uint64_t key;       
    uint64_t unk08;     
    uint64_t unk10;     
    HashNode_141dbb190* next; 
};

struct HashTable_141dbb190 {
    uint32_t unk00;     
    uint32_t mask;      
    uint64_t unk08;     
    HashNode_141dbb190* end; 
};

struct ValueSlot_141dbb190 {
    uint64_t unk00;     
    uint32_t unk08;     
};

bool BSTScatterTableKernel_GetAt(HashTable_141dbb190* table, HashNode_141dbb190* buckets, uint32_t hash, uint64_t* key, ValueSlot_141dbb190* out)
{
    HashNode_141dbb190* found = 0;

    if (buckets) {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        HashNode_141dbb190* node = (HashNode_141dbb190*)((char*)buckets + index * 32);
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
                if (!node)
                    break;
            } while (node != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        ValueSlot_141dbb190* slot = (ValueSlot_141dbb190*)&found->unk08;
        if (slot != (ValueSlot_141dbb190*)((char*)out + 0)) {
            BSTSmartPointer_op_assign(out, slot);
            out->unk08 = slot->unk08;
        }
    }

    return result;
}
}   // namespace f4m_141dbb190

// @f4 0x141dbb220
// BSTScatterTableBase<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:962
namespace f4m_141dbb230 {
struct RefCountedBlock;
void bhkThreadMemoryRouter_dtor(RefCountedBlock*);
void MemoryManager_Deallocate(void*,void*,bool);
void MemoryManager_UpdateInitState(void*,int*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct Object_141dbb230 {
    void* key;
    void* value;
    uint64_t unk10;
    void* unk18;
};

struct Table_141dbb230 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t pad[0x1008];
    Object_141dbb230* entries;
};

typedef void (*Callback_141dbb230)(Object_141dbb230*, void** value);

void BSTScatterTableBase_KillTable(Table_141dbb230* table, Callback_141dbb230 callback, bool freeEntries)
{
    Object_141dbb230* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        while (remaining--)
        {
            if (entry->unk18 != 0)
            {
                callback(entry, &entry->value);
                void* object = entry->value;
                entry->unk18 = 0;
                if (object != nullptr && _InterlockedDecrement((long*)object) == 0)
                {
                    bhkThreadMemoryRouter_dtor((RefCountedBlock*)object);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState((void*)&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate((void*)&DAT_1438cc980, object, 0);
                }
            }
            ++entry;
        }
        if (freeEntries)
        {
            table->count = 0;
            table->entries = nullptr;
        }
    }
    else
    {
        table->count = 0;
    }
    table->unk08 = table->count;
    table->unk0c = table->count;
}
}   // namespace f4m_141dbb230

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

// @f4 0x141dbb8b0
// BSTScatterTableDefaultKVStorage<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int> >::~BSTScatterTableDefaultKVStorage<BSThread const *,BST
namespace f4m_141dbb8c0 {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct RefCountedData_140ed8d00_141dbb8c0 {
    volatile long refCount;
};

void bhkThreadMemoryRouter_dtor(RefCountedData_140ed8d00_141dbb8c0* data);

struct RefHolder_140ed8d00_141dbb8c0 {
    uint64_t unk00;
    RefCountedData_140ed8d00_141dbb8c0* data;
};

void BSTScatterTableDefaultKVStorage_dtor(RefHolder_140ed8d00_141dbb8c0* holder)
{
    RefCountedData_140ed8d00_141dbb8c0* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        bhkThreadMemoryRouter_dtor(data);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_141dbb8c0

// @f4 0x141dbb910
// BSTScatterTableEntry<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSThread co   bstscattertable.h:73
namespace f4m_141dbb920 {
// BSTScatterTableEntry_dtor: clears the cached pointer and drops the shared block's reference; the last
// reference tears down the block and returns the block to the small-block pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedBlock
{
    void bhkThreadMemoryRouter_dtor();

    long refCount;
};

struct SharedHandle
{
    void BSTScatterTableEntry_dtor();

    void* unk00;
    SharedBlock* block;
    void* unk10;
    void* cached;
};

void SharedHandle::BSTScatterTableEntry_dtor()
{
    SharedBlock* shared = block;
    cached = 0;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        shared->bhkThreadMemoryRouter_dtor();
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, shared, 0);
    }
}
}   // namespace f4m_141dbb920

// @f4 0x141dbb970
// BSTScatterTableKernel<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:753
namespace f4m_141dbb980 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor()
{
}
}   // namespace f4m_141dbb980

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

// @f4 0x141dbb9b0
// BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141dbb9c0 {
struct RefCountedBlock;

// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock_141dbb9c0
{
    volatile long refCount;
};
void bhkThreadMemoryRouter_dtor(RefCountedBlock*);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock_141dbb9c0** slot)
{
    RefCountedBlock_141dbb9c0* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    bhkThreadMemoryRouter_dtor((RefCountedBlock*)object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141dbb9c0

// @f4 0x141dbba30
// BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>::~BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>
namespace f4m_141dbba40 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void bhkThreadMemoryRouter_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTTuple_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    bhkThreadMemoryRouter_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141dbba40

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

// @f4 0x141dbbbe0
// BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141dbbbf0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void bhkThreadMemoryRouter_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            bhkThreadMemoryRouter_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_141dbbbf0

// @f4 0x141dbbc60
// BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141dbbc70 {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void bhkThreadMemoryRouter_dtor(RefCountedObject* a_object);

struct RefCountedPtr_141dbbc70
{
    RefCountedObject* ptr;
};

RefCountedPtr_141dbbc70* BSTSmartPointer_op_assign_2(RefCountedPtr_141dbbc70* a_this, RefCountedObject* a_rhs)
{
    RefCountedObject* old = a_this->ptr;
    if (a_rhs != old) {
        if (a_rhs) {
            _InterlockedIncrement(&a_rhs->refCount);
        }
        a_this->ptr = a_rhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            bhkThreadMemoryRouter_dtor(old);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace f4m_141dbbc70

// @f4 0x141dbbcd0
// BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>::operator=   bsttuple.h:46
namespace f4m_141dbbce0 {
void BSTSmartPointer_op_assign(void* target, const void* source);

// Assigns the source to the target: the common part with BSTSmartPointer_op_assign and the 32-bit value at +0x8, unless both are
// the same object; returns the target.
char* BSTTuple_op_assign(char* target, const char* source)
{
    if (source != target) {
        BSTSmartPointer_op_assign(target, source);
        *reinterpret_cast<uint32_t*>(target + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
    return target;
}
}   // namespace f4m_141dbbce0

// @f4 0x141dbbd20
// BSTScatterTableKernel<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:137
namespace f4m_141dbbd30 {
void BSTSmartPointer_op_assign(void* target, const void* source);

// Assigns the source to the object the holder points to (BSTSmartPointer_op_assign and the 32-bit value at +0x8), unless it is
// that object; answers true.
bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(char** holder, void* unused, const char* source)
{
    char* target = *holder;
    if (source != target) {
        BSTSmartPointer_op_assign(target, source);
        *reinterpret_cast<uint32_t*>(target + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
    return true;
}
}   // namespace f4m_141dbbd30

// @f4 0x141dbbd60
// BSTScatterTableEntry<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141dbbd70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* bhkThreadMemoryRouter_dtor(void*, int);

Object* BSTScatterTableEntry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m18 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            bhkThreadMemoryRouter_dtor(value, apArg2);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
    }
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
}   // namespace f4m_141dbbd70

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

// @f4 0x141dbbe70
// bhkThreadMemoryRouter::`scalar deleting destructor'
namespace f4m_141dbbe80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkThreadMemoryRouter_dtor(void*, int);

void* bhkThreadMemoryRouter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkThreadMemoryRouter_dtor(apArg1, apArg2);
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
}   // namespace f4m_141dbbe80

// @f4 0x141dbbf90
// BSTHashMapBase<BSTHashMapTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTStaticHashMapBase<BSThread const *,BSTTuple<BSTSmartP   bsthashmap.h:211
namespace f4m_141dbbfa0 {
struct Arg1;
struct Object;
struct Local8;

struct Arg1
{
	unsigned __int64 u0;
};

struct Member8_Object
{
	char data[0x1018];
	unsigned __int64 u1018;
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void BSCRC32_GenerateCRC(void*, unsigned __int64, unsigned int);
void BSTScatterTableKernel_GetAt(void*, unsigned __int64, unsigned int, Arg1*, unsigned __int64);

void BSTHashMapBase_GetAt(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Member8_Object* t = &apThis->k8;
	Local8 kLocal8;
	BSCRC32_GenerateCRC(&kLocal8, apArg1->u0, 0);
	BSTScatterTableKernel_GetAt(t, t->u1018, kLocal8.u0, apArg1, auiArg2);
}
}   // namespace f4m_141dbbfa0

// @f4 0x141dbc040
// BSTScatterTableBase<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:1133
namespace f4m_141dbc050 {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint64_t, uint32_t);
uint64_t BSTScatterTableKernel_GetAt(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t BSTScatterTableBase_GetAtImpl(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    BSCRC32_GenerateCRC(reinterpret_cast<uintptr_t>(&outputValue1), value1, 0);
    const uint32_t value3 = outputValue1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1018);
    const uint64_t callResult2 = BSTScatterTableKernel_GetAt(arg1, value4, value3, arg2, arg3);
    return callResult2;
}
}   // namespace f4m_141dbc050

// @f4 0x141dbc0a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:236
namespace f4m_141dbc0b0 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_141dbc0b0

// @f4 0x141dbc0f0
// BSTScatterTableDefaultHashPolicy<BSThread const *>::Hash   bstscattertable.h:1634
namespace f4m_141dbc100 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141dbc100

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

// @f4 0x141dbc240
// BSTScatterTableKernel<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:148
namespace f4m_141dbc250 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141dbc250

// @f4 0x141dbc640
// BSTScatterTableBase<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:916
namespace f4m_141dbc650 {
struct FUN_141dbc650_Bucket {
    void* key;
    void* unknown8;
    void* unknown10;
    void* used;
};

struct FUN_141dbc650_Table {
    uint32_t unknown0;
    uint32_t capacity;
    uint32_t unknown8;
    uint32_t unknownC;
    char unknown10[8];
    FUN_141dbc650_Bucket inlineBuckets[0x80];
    FUN_141dbc650_Bucket* buckets;

    void BSTScatterTableBase_Rehash();
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, int seed);
void BSTScatterTableKernel_SetAt_2(FUN_141dbc650_Table* table, FUN_141dbc650_Bucket* buckets, uint32_t hash, FUN_141dbc650_Bucket* source);

// Doubles the bucket count (starting at 128, in the inline storage) and reinserts every used entry of the old buckets.
void FUN_141dbc650_Table::BSTScatterTableBase_Rehash()
{
    uint32_t oldCount = capacity;
    FUN_141dbc650_Bucket* old = buckets;
    uint32_t newCount = oldCount ? oldCount * 2 : 0x80;
    FUN_141dbc650_Bucket* fresh = inlineBuckets;
    capacity = newCount;
    unknown8 = newCount;
    buckets = fresh;
    unknownC = newCount;
    if (fresh && newCount) {
        uint32_t remaining = newCount;
        do {
            fresh->used = 0;
            fresh++;
            remaining--;
        } while (remaining);
    }
    if (old && oldCount) {
        uint32_t remaining = oldCount;
        do {
            remaining--;
            if (old->used) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, old->key, 0);
                BSTScatterTableKernel_SetAt_2(this, buckets, hash, old);
            }
            old++;
        } while (remaining);
    }
}
}   // namespace f4m_141dbc650

// @f4 0x141dbc6f0
// BSTSmartPointerIntrusiveRefCount<bhkThreadMemoryRouter>::Release   bstsmartpointer.h:428
namespace f4m_141dbc700 {
class MemoryManager;

struct ReferencedResourceStorag141dbc700 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void bhkThreadMemoryRouter_dtor(ReferencedResourceStorag141dbc700* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_141dbc700(ReferencedResourceStorag141dbc700* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        bhkThreadMemoryRouter_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_141dbc700

// @f4 0x141dbc740
// BSTHashMapBase<BSTHashMapTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTStaticHashMapBase<BSThread const *,BSTTuple<BSTSmartP   bsthashmap.h:228
namespace f4m_141dbc750 {
struct Sub_141dbc750
{
    char pad00[0x1018];
    void* table;   // 0x1018
};

class Owner_141dbc750
{
public:
    void* BSTHashMapBase_RemoveAt(void** key, void* value);

    char pad00[8];
    Sub_141dbc750 sub;   // 0x08
};

void BSCRC32_GenerateCRC(uint32_t* result, void* key, int flag);
void* BSTScatterTableKernel_ConditionalRemoveAt(Sub_141dbc750* self, void* table, uint32_t hash, void** key, void** value);

void* Owner_141dbc750::BSTHashMapBase_RemoveAt(void** key, void* value)
{
    Sub_141dbc750* s = &sub;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    void* v = value;
    return BSTScatterTableKernel_ConditionalRemoveAt(s, s->table, hash, key, &v);
}
}   // namespace f4m_141dbc750

// @f4 0x141dbc7a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:681
namespace f4m_141dbc7b0 {
// src: PDB 1.10.155
struct AlwaysMatchExtractValueFunctor {
    void* value;
    AlwaysMatchExtractValueFunctor(void* v) : value(v) {}
};

__int64 BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* apTable, unsigned int auiHashValue, void* aKey, AlwaysMatchExtractValueFunctor& functor);

// BSTScatterTableKernel<...>::RemoveAt // src: PDB 1.10.155
__int64 BSTScatterTableKernel_RemoveAt(void* self, void* apTable, unsigned int auiHashValue, void* aKey, void* aValue)
{
    return BSTScatterTableKernel_ConditionalRemoveAt(self, apTable, auiHashValue, aKey, AlwaysMatchExtractValueFunctor(aValue));
}
}   // namespace f4m_141dbc7b0

// @f4 0x141dbc7d0
// BSTScatterTableBase<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:1150
namespace f4m_141dbc7e0 {
void BSCRC32_GenerateCRC(uint64_t, uint64_t, uint64_t);
void BSTScatterTableKernel_ConditionalRemoveAt(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_RemoveAtImpl(int64_t argument1,uint64_t *argument2,uint64_t argument3)



{

  uint32_t auStackX_8 [2];

  uint64_t uStackX_18;

  

  BSCRC32_GenerateCRC((uint64_t)(auStackX_8),(uint64_t)(*argument2),(uint64_t)(0));

  uStackX_18 = argument3;

  BSTScatterTableKernel_ConditionalRemoveAt((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x1018)),(uint64_t)(auStackX_8[0]),(uint64_t)(argument2),(uint64_t)(&uStackX_18));

  return;

}
}   // namespace f4m_141dbc7e0

// @f4 0x141dbc830
// BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>::Set   bsttuple.h:37
namespace f4m_141dbc840 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

void BSTSmartPointer_op_assign();

void BSTTuple_Set(Object* apThis, Arg1* apArg1)
{
	BSTSmartPointer_op_assign();
	unsigned int v0 = apArg1->u8;
	apThis->u8 = v0;
}
}   // namespace f4m_141dbc840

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

// @f4 0x141dbca10
// BSTScatterTableBase<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:1077
namespace f4m_141dbca20 {
struct BSThread;
struct bhkThreadMemoryRouter;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
struct BSTSmartPointer
{
    T* ptr;
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

struct BSTScatterTableDefaultKVStorage;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T, class V, class S> struct BSTScatterTableEntry;
template <class T, class V, int N, class H> struct BSTStaticHashMapBase;

struct NoOpPreviousValueFunctor
{
    char unused;
};

struct BSThreadValue
{
    BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount> router;
    uint32_t index;
};

struct ScatterTableTraits
{
    const BSThread* key;
    BSThreadValue value;
    BSTScatterTableDefaultKVStorage* storage;
    BSTScatterTableDefaultHashPolicy<const BSThread*>* hashPolicy;
};

struct ScatterTableAllocator
{
    BSTScatterTableEntry<const BSThread*, BSThreadValue, BSTScatterTableDefaultKVStorage>* entry;
};

struct ScatterTableKernel
{
    char pad00[0x1018];
    void* entries;
};

struct ScatterTableBase
{
    char pad00[0x1018];
    void* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt(ScatterTableKernel* table, void* entries, uint32_t hash,
                          const BSThread* const* key, const BSThreadValue* value,
                          NoOpPreviousValueFunctor* functor);
extern void BSTScatterTableBase_Rehash(ScatterTableBase* table);

template <class Traits, int Capacity>
struct BSTScatterTableBase
{
    bool SetAtImpl(const BSThread* const& aKey, const BSThreadValue& aValue);
};

// src: PC_PDB_2019 0x141dbca20
bool BSTScatterTableBase<ScatterTableTraits, 128>::SetAtImpl(const BSThread* const& aKey, const BSThreadValue& aValue)
{
    uint32_t hashOut;
    BSCRC32_GenerateCRC(&hashOut, aKey, 0);
    uint32_t hash = hashOut;
    NoOpPreviousValueFunctor functor;
    bool inserted = BSTScatterTableKernel_SetAt(reinterpret_cast<ScatterTableKernel*>(this),
                                  reinterpret_cast<ScatterTableKernel*>(this)->entries,
                                  hash, &aKey, &aValue, &functor);
    while (!inserted) {
        BSTScatterTableBase_Rehash(reinterpret_cast<ScatterTableBase*>(this));
        inserted = BSTScatterTableKernel_SetAt(reinterpret_cast<ScatterTableKernel*>(this),
                                 reinterpret_cast<ScatterTableKernel*>(this)->entries,
                                 hash, &aKey, &aValue, &functor);
    }
    return inserted;
}
}   // namespace f4m_141dbca20

// @f4 0x141dbcab0
// BSTScatterTableDefaultKVStorage<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int> >::SetValue   bstscattertable.h:1617
namespace f4m_141dbcac0 {
void BSTSmartPointer_op_assign(void* target, const void* source);

// Assigns the source to the object's member at +0x8 (BSTSmartPointer_op_assign plus its 32-bit value at +0x8), unless it is that
// member already.
void BSTScatterTableDefaultKVStorage_SetValue(char* object, const char* source)
{
    char* member = object + 8;
    if (source != member) {
        BSTSmartPointer_op_assign(member, source);
        *reinterpret_cast<uint32_t*>(member + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
}
}   // namespace f4m_141dbcac0

// @f4 0x141dbcae0
// BSTScatterTableEntry<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_141dbcaf0 {
void BSTSmartPointer_op_assign(void* target, const void* source);

// Copies the source into the object's member at +0x8 (BSTSmartPointer_op_assign and the 32-bit value at +0x8), unless it is that
// member already.
void BSTScatterTableEntry_SetValue(char* object, const char* source)
{
    char* member = object + 8;
    if (source != member) {
        BSTSmartPointer_op_assign(member, source);
        *reinterpret_cast<uint32_t*>(member + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
}
}   // namespace f4m_141dbcaf0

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
