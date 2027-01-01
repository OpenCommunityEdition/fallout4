#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>


// 1.10.163: 0x140223000
namespace f4m_140223000 {
extern "C" unsigned __int64 DAT_1458e0b00;

extern "C" bool FUN_1401fec90(const void* text, const void* name);
extern "C" bool FUN_1401fc4e0(const void* connectPoint);

// BSContainer::ForEachResult  // src: RTTI
enum ForEachResult
{
    kAbort = 0,
    kContinue = 1
};

struct BSFixedString
{
    const char* pData;
};

struct ConnectPointParent
{
    void* unk00;
    BSFixedString ParentName;
    BSFixedString Name;
};

struct ConnectPointHandle
{
    ConnectPointParent* pPtr;
};

struct SnapPointVisitor
{
    bool& bresult;

    ForEachResult operator()(const ConnectPointHandle& handle) const
    {
        bresult = FUN_1401fc4e0(&handle);
        return !bresult ? kContinue : kAbort;
    }
};

struct ForEachParentFilterFunctor
{
    BSFixedString*& apParentNameFilter;
    SnapPointVisitor& arVisitor;

    ForEachResult operator()(const ConnectPointHandle& handle) const
    {
        ForEachResult result = kContinue;
        if ((apParentNameFilter != nullptr
             && handle.pPtr->ParentName.pData == (const char*)DAT_1458e0b00
             && FUN_1401fec90(apParentNameFilter, &handle.pPtr->Name))
            || apParentNameFilter == nullptr)
        {
            result = arVisitor(handle);
        }
        return result;
    }
};

struct ConnectPointArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    const ConnectPointHandle* begin() const
    {
        return size == 0 ? nullptr : (const ConnectPointHandle*)data;
    }

    const ConnectPointHandle* end() const
    {
        return size == 0 ? nullptr : (const ConnectPointHandle*)data + size;
    }

    ForEachResult ForEachParent(const ForEachParentFilterFunctor& functor) const;
};

// Iterates connect point parents matching the optional filter until the visitor aborts.  // src: reasoned
ForEachResult ConnectPointArray::ForEachParent(const ForEachParentFilterFunctor& functor) const
{
    const ConnectPointHandle* it = begin();
    const ConnectPointHandle* endIt = end();
    ForEachResult result = kContinue;
    for (; it != endIt; ++it)
    {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140223000

// 1.10.163: 0x1402231b0
namespace f4m_1402231b0 {
extern "C" {
    void FUN_1402297d0(void* param_rcx, void* param_rdx);
}

void FUN_1402231b0(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        FUN_1402297d0(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace f4m_1402231b0

// 1.10.163: 0x1402232a0
namespace f4m_1402232a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// One slot of the lookup table.  src: reasoned name
struct Entry {
    uint32_t key;     // +0x00
    uint32_t value;   // +0x04
    void* next;       // +0x08
};

// The lookup table.  src: reasoned name
struct EntryTable {
    char pad00[0x0c];
    uint32_t count;   // +0x0c
    char pad10[0x18];
    Entry* data;      // +0x28
};

// The object whose key is looked up.  src: reasoned name
struct LookupKey {
    char pad00[0x14];
    uint32_t key;     // +0x14
};

// The search control block.  src: reasoned name
struct LookupContext {
    LookupKey* key;    // +0x00
    uint8_t* override; // +0x08
    uint8_t* found;    // +0x10
};

// Scans the table for the context's key and records a hit.  src: reasoned name
void FindEntry_1402232a0(EntryTable* self, LookupContext* ctx)
{
    Entry* p = NULL;
    Entry* end = NULL;
    if (self->data != NULL) {
        p = self->data;
        end = p + self->count;
        for (;;) {
            bool stop = p >= end || p->next != NULL;
            if (stop)
                break;
            ++p;
        }
    }

    Entry* limit = self->data != NULL ? self->data + self->count : NULL;

    int keepGoing = 1;
    while (p != limit && keepGoing == 1) {
        if (p->key == ctx->key->key) {
            if (*ctx->override != 0 || p->value != 0)
                *ctx->found = 1;
        }
        keepGoing = (*ctx->found == 0);

        do {
            ++p;
        } while (p < end && p->next == NULL);
    }
}
}   // namespace f4m_1402232a0

// 1.10.163: 0x140223340
namespace f4m_140223340 {
struct Item_140223340
{
    char pad00[0x10];
    void* type;                 // 0x10
};

extern void* DAT_1458d5470;

int FUN_1402142b0(void* context, Item_140223340** item);

struct TypeVisitor_140223340
{
    void* context;              // 0x00

    int operator()(Item_140223340** item)
    {
        int result = 1;
        if ((*item)->type == DAT_1458d5470)
            result = FUN_1402142b0(context, item);
        return result;
    }
};

struct ItemArray_140223340
{
    Item_140223340** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Item_140223340** begin() { return size == 0 ? 0 : data; }
    Item_140223340** end() { return size == 0 ? 0 : data + size; }

    int FUN_140223340(TypeVisitor_140223340& visit);
};

// Visits the items of type DAT_1458d5470 until the visitor returns something other than 1.
int ItemArray_140223340::FUN_140223340(TypeVisitor_140223340& visit)
{
    Item_140223340** it = begin();
    Item_140223340** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visit(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140223340

// 1.10.163: 0x1402233e0
namespace f4m_1402233e0 {
// FUN_1402233e0: hands each 16-byte entry of a small array to FUN_140214fa0 with the visitor, in order, and stops at
// the first answer other than 1 (go on), returning it; returns 1 when all are visited. The array keeps one entry in
// place (the local flag in the top bit of its capacity) and more on the heap. The array uses include/
// BSTArray.h for its size; the allocator follows CommonLibF4's BSTSmallArrayHeapAllocator (BSTArray.h) and is a private
// stand-in until include/ has it; the visitor is in own words.

class EntryVisitor;

struct SmallEntry
{
    uint8_t unknown000[0x10];
};

uint32_t FUN_140214fa0(EntryVisitor& visitor, SmallEntry& entry);

// src: CommonLibF4 BSTArray.h (BSTSmallArrayHeapAllocator)
class BSTSmallArrayHeapAllocator
{
public:
    void* data() { return _local ? _stack : _heap; }

    uint32_t _capacity : 31;
    uint32_t _local : 1;
    union
    {
        void* _heap;
        uint8_t _stack[0x10];
    };
};

struct SmallEntryArray
{
    uint32_t FUN_1402233e0(EntryVisitor& visitor);

    bool empty() const { return base.size == 0; }
    SmallEntry* begin() { return empty() ? 0 : static_cast<SmallEntry*>(allocator.data()); }
    SmallEntry* end() { return empty() ? 0 : static_cast<SmallEntry*>(allocator.data()) + base.size; }

    BSTSmallArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t SmallEntryArray::FUN_1402233e0(EntryVisitor& visitor)
{
    uint32_t result = 1;
    for (SmallEntry& entry : *this)
    {
        result = FUN_140214fa0(visitor, entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402233e0

// 1.10.163: 0x140223480
namespace f4m_140223480 {
struct Item_140223480
{
    char pad00[0x10];
    void* type;                 // 0x10
};

extern void* DAT_1458d5470;

int FUN_1401ff910(void* context, Item_140223480** item);

struct TypeVisitor_140223480
{
    void* context;              // 0x00

    int operator()(Item_140223480** item)
    {
        int result = 1;
        if ((*item)->type == DAT_1458d5470)
            result = FUN_1401ff910(context, item);
        return result;
    }
};

struct ItemArray_140223480
{
    Item_140223480** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Item_140223480** begin() { return size == 0 ? 0 : data; }
    Item_140223480** end() { return size == 0 ? 0 : data + size; }

    int FUN_140223480(TypeVisitor_140223480& visit);
};

// Visits the items of type DAT_1458d5470 until the visitor returns something other than 1.
int ItemArray_140223480::FUN_140223480(TypeVisitor_140223480& visit)
{
    Item_140223480** it = begin();
    Item_140223480** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visit(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140223480
