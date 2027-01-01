#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "havok_base.h"
#include "MemoryManager.h"

// @f4 0x1414ab0e0
// BShkbHkxDB::ProjectDBData::`scalar deleting destructor'
namespace f4m_1414ab0f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int numBytes);
    virtual void BlockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

struct ProjectDBData {
    const void* const* vtable;
    uint16_t unk08;
    uint16_t memSize;

    void BShkbHkxDB_ProjectDBData_dtor();
    ProjectDBData* BShkbHkxDB_ProjectDBData_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the object and, when asked, returns its block to the thread's Havok heap.
ProjectDBData* ProjectDBData::BShkbHkxDB_ProjectDBData_scalar_deleting_destructor(uint32_t flags) {
    BShkbHkxDB_ProjectDBData_dtor();
    if (flags & 1) {
        int size = memSize == 0xffff ? 0x198 : memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->BlockFree(this, size);
    }
    return this;
}
}   // namespace f4m_1414ab0f0

// @f4 0x1414ab1f0
// BShkbHkxDB::StreamAdaptor::`scalar deleting destructor'
namespace f4m_1414ab200 {
// StreamAdaptor scalar deleting destructor (vtable slot 0): run the base-class
// destructor, then, when the delete flag is set, release the object through the
// per-thread memory manager with the size recorded in the object header.

class Manager;

class StreamAdaptor {
public:
    void* vftable;         // +0x00
    unsigned short unk08;  // +0x08
    unsigned short size;   // +0x0a
};

class Manager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void Free(void* block, unsigned int size);  // +0x10
};

struct ThreadContext {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Manager* manager;  // +0x58
};

void BShkbHkxDB_StreamAdaptor_dtor(StreamAdaptor* self);

extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

StreamAdaptor* BShkbHkxDB_StreamAdaptor_scalar_deleting_destructor(StreamAdaptor* self, int flags) {
    BShkbHkxDB_StreamAdaptor_dtor(self);
    if ((flags & 1) != 0) {
        unsigned int size = 0x20;
        unsigned short stored = self->size;
        if (stored != 0xffff) size = stored;
        ThreadContext* ctx = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        ctx->manager->Free(self, size);
    }
    return self;
}
}   // namespace f4m_1414ab200

// @f4 0x1414ab3e0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquir   bsresourceentrycache.h:296
namespace f4m_1414ab3f0 {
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

extern Entry DAT_1436cb10c;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1436cb10c);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436cb10c && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1414ab3f0

// @f4 0x1414abb50
// BSTObjectArena<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_1414abb60 {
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
}   // namespace f4m_1414abb60

// @f4 0x1414abcc0
// BSTDerivedCreator<BShkbHkxDB::hkxDBData,BSAnimationDBData>::Create   bstcreatefactory.h:110
namespace f4m_1414abcd0 {
class BSAnimationDBData
{
public:
    virtual ~BSAnimationDBData();
};

struct hkArrayVoid
{
    hkArrayVoid() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkLoader : public hkReferencedObject
{
public:
    hkLoader() {}
    virtual ~hkLoader();

    hkArrayVoid m_loaded;       // 10
};

namespace BShkbHkxDB
{
class hkxDBData : public hkLoader, public BSAnimationDBData
{
public:
    hkxDBData() : unk28(0) {}
    virtual ~hkxDBData();

    uint64_t unk28;
};
}

template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template <class T, class Base>
class BSTDerivedCreator : public IBSTCreator<Base>
{
public:
    virtual Base* Create() const { return new T; }
};

// src: PC_PDB_2019 0x1414abcd0
template class BSTDerivedCreator<BShkbHkxDB::hkxDBData, BSAnimationDBData>;
}   // namespace f4m_1414abcd0
