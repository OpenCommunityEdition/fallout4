#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// @f4 0x1414ad000
// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<BSAnimationDBData>,32,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_1414ad010 {
// src: PC_PDB_2019 0x1414ad010
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSAnimationDBData>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSAnimationDBData;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143827bd8;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143827bd8), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAnimationDBData>, 32, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145adfb28;
extern uint32_t DAT_145adfe58;
extern FactoryInstance DAT_145adfb30;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145adfb28;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145adfb28, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145adfb28;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145adfe58 & 1))
    {
        DAT_145adfe58 |= 1;
        new (&DAT_145adfb30) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145adfb28 = 2;
    }
    return DAT_145adfb30;
}
}   // namespace f4m_1414ad010

// @f4 0x1414ad2f0
// BSTFactoryManager<BSFixedString,IBSTCreator<BSAnimationDBData>,32,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_1414ad300 {
void BSTScatterTableBase_SetAtImpl(uint64_t* next, uint64_t value, uint64_t* count);

bool BSTFactoryManager_RegisterFactory(uint64_t* object, uint64_t source, uint64_t count)
{
    BSTScatterTableBase_SetAtImpl(object + 1, source, &count);
    return true;
}
}   // namespace f4m_1414ad300

// @f4 0x1414ad310
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAnimationDBData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFi   bstscattertable.h:916
namespace f4m_1414ad320 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint64_t unk10;
    HashEntry buffer[32];
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, HashEntry* entry);

void BSTScatterTableBase_Rehash(HashTable* table)
{
    uint32_t oldCapacity = table->capacity;
    HashEntry* oldEntries = table->entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 32;
    HashEntry* entries = table->buffer;
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;
    if (entries && newCapacity) {
        for (uint32_t i = newCapacity; i; --i) {
            entries->next = 0;
            ++entries;
        }
    }
    if (oldEntries) {
        HashEntry* entry = oldEntries;
        uint32_t i = oldCapacity;
        while (i) {
            --i;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt(table, table->entries, hash, entry);
            }
            ++entry;
        }
    }
}
}   // namespace f4m_1414ad320

// @f4 0x1414ad450
// BSTObjectArena<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1414ad460 {
struct Node_1414ad460
{
    char pad000[0x400];
    Node_1414ad460* next;               // 0x400
};

struct List_1414ad460
{
    void BSTObjectArena_RemoveHeadPage(bool release);

    char pad00[8];
    Node_1414ad460* head;               // 0x08
    Node_1414ad460** headSlot;          // 0x10
    Node_1414ad460* tail;               // 0x18
    Node_1414ad460* freeList;           // 0x20
    Node_1414ad460* pad28;              // 0x28
    Node_1414ad460* cursor;             // 0x30
};

void BSTObjectArenaScrapAlloc_Deallocate(List_1414ad460* self, Node_1414ad460* node);

void List_1414ad460::BSTObjectArena_RemoveHeadPage(bool release)
{
    Node_1414ad460* node = head;
    Node_1414ad460* next = node->next;
    if (node == tail)
    {
        headSlot = &head;
        pad28 = 0;
        cursor = 0;
        tail = 0;
    }
    else
    {
        cursor = next;
    }
    if (release)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, node);
        head = next;
    }
    else
    {
        node->next = freeList;
        Node_1414ad460* old = head;
        head = next;
        freeList = old;
    }
}
}   // namespace f4m_1414ad460

// @f4 0x1414ad4d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Remove   bsresourceentrycache.h:881
namespace f4m_1414ad4e0 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1436cb10c;

struct _1414ad4e0_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1414ad4e0 {
    uint64_t f00;
    _1414ad4e0_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1414ad4e0_Page {
    _1414ad4e0_Entry* items[128];
    _1414ad4e0_Page* next;
};

struct _1414ad4e0_Iter {
    _1414ad4e0_Entry** cur;
    _1414ad4e0_Page* page;

    _1414ad4e0_Iter(_1414ad4e0_Entry** c, _1414ad4e0_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1414ad4e0_Iter& o) const { return cur != o.cur; }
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

struct _1414ad4e0_Alloc {
    uint64_t unk00;
    _1414ad4e0_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _1414ad4e0_ChunkQueue {
    _1414ad4e0_Alloc alloc;
    _1414ad4e0_Page* head;
    _1414ad4e0_Page** tailNext;
    _1414ad4e0_Page* tail;
    _1414ad4e0_Page* freeList;
    _1414ad4e0_Entry** tailEnd;
    _1414ad4e0_Entry** headPtr;
    uint32_t count;

    _1414ad4e0_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1414ad4e0_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _1414ad4e0_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1414ad4e0_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1414ad4e0_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_1414ad4e0_Page));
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
                headPtr = (_1414ad4e0_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1414ad4e0_Entry** EndPtr() const {
        _1414ad4e0_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1414ad4e0_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1414ad4e0_Iter(EndPtr(), NULL)
            : _1414ad4e0_Iter(head ? headPtr : NULL, head);
    }

    _1414ad4e0_Iter End() const {
        return _1414ad4e0_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1414ad4e0::RehashClearTombstones() {
    if (count != 0) {
        _1414ad4e0_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1414ad4e0_Entry* const* slot = &buckets[i];
            _1414ad4e0_Entry* e = *slot;
            if (e && e != (_1414ad4e0_Entry*)&DAT_1436cb10c) {
                _1414ad4e0_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1414ad4e0_Iter it = queue.Begin();
        _1414ad4e0_Iter end = queue.End();
        while (it != end) {
            _1414ad4e0_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1414ad4e0_Entry** b = buckets;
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
}   // namespace f4m_1414ad4e0

// @f4 0x1414ad750
// BSResource::EntryDB<BShkbHkxDB::DBTraits>::Request   bsresourceentrydb.h:1429
namespace f4m_1414ad760 {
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
}   // namespace f4m_1414ad760

// @f4 0x1414ad7a0
// BSResource::EntryDB<BShkbHkxDB::DBTraits>::Request   bsresourceentrydb.h:1457
namespace f4m_1414ad7b0 {
extern unsigned __int64 DAT_1436d8c38;

// BSResource::ID: file + extension + directory identifiers. // src: PDB 1.10.155
struct BSResourceID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// BSResource::ID::ID(ID* id, const char* name) returns `id`. // src: PDB 1.10.155
BSResourceID* BSResource_ID_ctor(BSResourceID* id, const char* name);

struct EntryDBBase
{
};

struct EntryDB
{
    char pad[0x100];
    EntryDBBase base;
};

// BSResource::EntryDBBase<...>::Request // src: PDB 1.10.155
int BSResource_EntryDBBase_Request(EntryDBBase* self, const char* name, BSResourceID* id,
                  void* result, bool createIfNotExist, unsigned int priority,
                  const void* args);

// BSResource::EntryDB<BShkbHkxDB::DBTraits>::Request // src: PDB 1.10.155
int BSResource_EntryDB_Request_2(EntryDB* self, const char* name, void* result,
                  bool createIfNotExist, unsigned int priority,
                  const void* args)
{
    BSResourceID id;
    int code = BSResource_EntryDBBase_Request(&self->base, name, BSResource_ID_ctor(&id, name),
                             result, createIfNotExist, priority, args);
    if (code == 6) // EC_BUSY // src: PDB 1.10.155
        ((void (*)())DAT_1436d8c38)();
    return code;
}
}   // namespace f4m_1414ad7b0

// @f4 0x1414ad830
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_1414ad840 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_2(void* table, void* key, void*** ref);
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
        item = BSResource_REntryCache_Acquire(container->sub_80, key, &BSResource_REntryCache_NoOpFunctor);
    } else {
        item = BSResource_REntryCache_AcquireIfExist(container->sub_80, key);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_2(container->sub_80, key, &handleRef);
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
}   // namespace f4m_1414ad840

// @f4 0x1414ad930
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::Request   bsresourceentrydb.h:1001
namespace f4m_1414ad940 {
void BSResource_EntryDBBase_Request(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void BSResource_EntryDBBase_Request_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	BSResource_EntryDBBase_Request(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, (unsigned int)auiArg4, auiArg5);
}
}   // namespace f4m_1414ad940

// @f4 0x1414ad960
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::Request   bsresourceentrydb.h:1020
namespace f4m_1414ad970 {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* BSResource_ID_ctor(Local* local);

void BSResource_EntryDBBase_Request(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void BSResource_EntryDBBase_Request_3(Object* object, void* source, void* context, bool flag, uint32_t value, uint64_t extra)
{
    Local local;
    BSResource_EntryDBBase_Request(object, source, BSResource_ID_ctor(&local), context, flag, value, extra);
}
}   // namespace f4m_1414ad970

// @f4 0x1414adad0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_1414adae0 {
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
}   // namespace f4m_1414adae0

// @f4 0x1414adb60
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:478
namespace f4m_1414adb70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BttStreaming {

enum { RequestCapacity = 1024, TableCapacity = 2 * RequestCapacity };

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
    unsigned char arguments[RequestCapacity][24];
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

// src: RTTI and modding community. The BGSBttDB entry database forwards its load-priority merge to
// this streamer.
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

} // namespace BttStreaming
}   // namespace f4m_1414adb70

// @f4 0x1414adf50
// BSTObjectArena<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Reserve   bstobjectarena.h:72
namespace f4m_1414adf60 {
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
}   // namespace f4m_1414adf60

// @f4 0x1414adfe0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:311
namespace f4m_1414adff0 {
struct TreeNode_1414adff0 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_1414adff0* next;
};

struct NodePtr_1414adff0 {
    TreeNode_1414adff0* p;
    NodePtr_1414adff0(TreeNode_1414adff0* x) : p(x) {}
    NodePtr_1414adff0(const NodePtr_1414adff0& o) : p(o.p) {}
};

extern TreeNode_1414adff0 BSResource_StreamerTraits_MaxKeyValue;
extern "C" void BSTIntrusiveRBTree_Insert(void* tree, TreeNode_1414adff0* node, TreeNode_1414adff0** outInserted);

struct Owner_1414adff0 {
    uint8_t headerBlock[0x22488];
    void* treeRoot;
    TreeNode_1414adff0* minNode;
};

static inline bool KeyLess_1414adff0(const TreeNode_1414adff0* a, const TreeNode_1414adff0* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x2488)
void SpliceListToTree_1414adff0(Owner_1414adff0* owner, TreeNode_1414adff0** listHead) {
    TreeNode_1414adff0* node = *listHead;
    while (node != 0) {
        TreeNode_1414adff0* next = node->next;
        NodePtr_1414adff0 curMin = owner->minNode ? NodePtr_1414adff0(owner->minNode) : NodePtr_1414adff0(&BSResource_StreamerTraits_MaxKeyValue);
        if (KeyLess_1414adff0(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_1414adff0* inserted;
        BSTIntrusiveRBTree_Insert(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_1414adff0
