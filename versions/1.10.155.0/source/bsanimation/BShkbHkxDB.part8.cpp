#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>

// @f4 0x1414ae0a0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:349
namespace f4m_1414ae0b0 {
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
}   // namespace f4m_1414ae0b0

// @f4 0x1414ae1d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Search   bsresourceentrycache.h:814
namespace f4m_1414ae1e0 {
struct HashKey_1414ae1e0
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1414ae1e0** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1414ae1e0* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1414ae1e0** BSResource_REntryCache_Search(HashTable* table, const HashKey_1414ae1e0* key, HashKey_1414ae1e0* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1414ae1e0** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1414ae1e0** slot = &table->entries[index];
        HashKey_1414ae1e0* entry = *slot;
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
}   // namespace f4m_1414ae1e0

// @f4 0x1414ae2a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAnimationDBData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BS   bstscattertable.h:370
namespace f4m_1414ae2b0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1414ae2b0

// @f4 0x1414ae3f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAnimationDBData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFi   bstscattertable.h:1077
namespace f4m_1414ae400 {
// Engine helpers, bound by address.
extern void BSCRC32_GenerateCRC(void* result, void* key, bool flag);
extern bool BSTScatterTableKernel_SetAt_2(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void BSTScatterTableBase_Rehash(void* self);

// The owning object: it keeps a list handle at 0x318.
struct Object {
    uint8_t unknown[0x318];
    void* list;
};

void BSTScatterTableBase_SetAtImpl(Object* self, void** arg2, void* arg3)
{
    uint32_t scratch;
    BSCRC32_GenerateCRC(&scratch, *arg2, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!BSTScatterTableKernel_SetAt_2(self, self->list, value, arg2, arg3, &out))
        BSTScatterTableBase_Rehash(self);
}
}   // namespace f4m_1414ae400

// @f4 0x1414ae4f0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs,BSResource::DAP,64> >::TryAcq   bsresourceentrycache.h:156
namespace f4m_1414ae500 {
// addr: 0x1414ae500
// src: reasoned

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSSafeSleep_1414ae500
{
    uint32_t retryCount;
};

struct CtrlValue_1414ae500
{
    volatile long raw;
};

struct REntryCache_1414ae500
{
    CtrlValue_1414ae500 ctrl;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl(REntryCache_1414ae500* cache, BSSafeSleep_1414ae500& sleep)
{
    CtrlValue_1414ae500 writeCtrl = { LONG_MIN };
    CtrlValue_1414ae500 soleReaderCtrl = { 1 };
    const bool acquired =
        _InterlockedCompareExchange(&cache->ctrl.raw, writeCtrl.raw, soleReaderCtrl.raw) == 1;
    if (!acquired)
    {
        _InterlockedDecrement(&cache->ctrl.raw);
        if (sleep.retryCount < 10000)
        {
            ++sleep.retryCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    else
    {
        _mm_mfence();
    }
    return acquired;
}
}   // namespace f4m_1414ae500

// @f4 0x1414ae5b0
// BSResource::EntryDB<BShkbHkxDB::DBTraits>::UserFlush   bsresourceentrydb.h:1377
namespace f4m_1414ae5c0 {
int BSResource_EntryDB_UserFlush()
{
    return 0;
}
}   // namespace f4m_1414ae5c0

// @f4 0x1414ae5c0
// hkArrayBase<hkResource *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414ae5d0 {
// Empties an hkArray of 8-byte elements and gives its buffer back to the given allocator, unless the array does
// not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_clearAndDeallocate(hkMemoryAllocator& allocator);

    uint64_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(uint64_t));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_1414ae5d0

// @f4 0x1414ae620
// hkArrayBase<hkResource *>::_pushBack   hkarray.inl:274
namespace f4m_1414ae630 {
// hkArrayBase_pushBack: appends an 8-byte element to an array, growing the buffer through the given allocator first when
// it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArrayBase_pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArrayBase<T>::hkArrayBase_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(alloc, this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArrayBase<uint64_t>::hkArrayBase_pushBack(hkMemoryAllocator& alloc, const uint64_t& t);
}   // namespace f4m_1414ae630

// @f4 0x1414ae680
// hkArray<hkResource *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414ae690 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate();
};

void BufferStub::hkArray_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414ae690

// @f4 0x1414ae6f0
// BShkbHkxDB::StreamAdaptor::isOk   bshkbhkxdb.cpp:179
namespace f4m_1414ae700 {
struct Obj {
    char m_pad_0x0[0x10];
    void* m_value;
};

bool* BShkbHkxDB_StreamAdaptor_isOk(Obj* self, bool* out) { out[0] = self->m_value != 0; return out; }
}   // namespace f4m_1414ae700

// @f4 0x1414ae700
// hkArray<hkResource *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1414ae710 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_1414ae710

// @f4 0x1414ae760
// BShkbHkxDB::StreamAdaptor::read   bshkbhkxdb.cpp:158
namespace f4m_1414ae770 {
class DispatchInterface1414ae770_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, int64_t, uint64_t) = 0;
};

uint64_t BShkbHkxDB_StreamAdaptor_read(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0xc);
    if (!((value2 & 1) != 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
        reinterpret_cast<DispatchInterface1414ae770_1e*>(value1)->Invoke(arg2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))), reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value5 = outputValue1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x18) + value5);
        return value5;
    }
    const uint64_t value3 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x18) + value3);
    return value3;
}
}   // namespace f4m_1414ae770

// @f4 0x1414ae790
// BShkbHkxDB::StreamAdaptor::seek   bshkbhkxdb.cpp:171
namespace f4m_1414ae7a0 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};



Arg1* BShkbHkxDB_StreamAdaptor_seek(void*, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apArg1;
}
}   // namespace f4m_1414ae7a0

// @f4 0x1414ae7a0
// BShkbHkxDB::StreamAdaptor::seekTellSupported   bshkbhkxdb.cpp:176
namespace f4m_1414ae7b0 {
unsigned char* BShkbHkxDB_StreamAdaptor_seekTellSupported(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_1414ae7b0

// @f4 0x1414ae7b0
// BShkbHkxDB::StreamAdaptor::sysGetFileSize   bshkbhkxdb.cpp:182
namespace f4m_1414ae7c0 {
// The record the adaptor points at; layout from this function's own accesses.
struct BShkbHkxDB_StreamAdaptorRecord
{
    int64_t unk00;
    int32_t unk08;
};

// The stream adaptor of BShkbHkxDB. src: RTTI (vtable)
class BShkbHkxDB
{
public:
    class StreamAdaptor
    {
    public:
        int64_t unk00;
        int64_t unk08;
        BShkbHkxDB_StreamAdaptorRecord *unk10;

        int32_t BShkbHkxDB_StreamAdaptor_sysGetFileSize();
    };
};

// Returns the record's 32-bit field.
int32_t BShkbHkxDB::StreamAdaptor::BShkbHkxDB_StreamAdaptor_sysGetFileSize()
{
    return unk10->unk08;
}
}   // namespace f4m_1414ae7c0

// @f4 0x1414ae7c0
// BShkbHkxDB::StreamAdaptor::tell   bshkbhkxdb.cpp:174
namespace f4m_1414ae7d0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int BShkbHkxDB_StreamAdaptor_tell(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace f4m_1414ae7d0
