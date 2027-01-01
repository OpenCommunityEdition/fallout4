#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include <atomic>
#include <new>
#include <cstdint>
#include "BSScrapArray.h"

// @f4 0x1403800c0
// BGSLocation::OutputSpecialRefData   bgslocation.cpp:1522
namespace f4m_1403800d0 {
// Formats the object into the supplied result record.
void BGSLocation_ForEachSpecialRef_3(void* object, void* result);

// A single boolean result slot, zero-initialized before the formatter runs.
struct ResultRecord {
    bool ready;
};

class SomeClass {
public:
    void BGSLocation_OutputSpecialRefData();
};

void SomeClass::BGSLocation_OutputSpecialRefData() {
    ResultRecord result = {};
    BGSLocation_ForEachSpecialRef_3(this, &result);
}
}   // namespace f4m_1403800d0

// @f4 0x1403848e0
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_04c0e35ea47cff76dd84e247abd5ae5c> >   bstarray.h:712
namespace f4m_1403848f0 {
struct Entry {
    void* node;
    uint32_t count;
};

struct Cursor {
    void* node;
    uint32_t count;
};

struct Visitor;

int lambda_b6e3d904_op_call(Visitor* visitor, Cursor* cursor);

struct VisitClosure {
    Cursor* cursor;
    int* result;
    Visitor* visitor;

    int operator()(Entry& entry) const
    {
        cursor->node = entry.node;
        cursor->count = entry.count;
        *result = lambda_b6e3d904_op_call(visitor, cursor);
        return *result;
    }
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    Entry* begin() { Entry* first = 0; if (size) first = static_cast<Entry*>(data); return first; }
    Entry* end() { Entry* last = 0; if (size) last = static_cast<Entry*>(data) + size; return last; }

    int BSTArray_ForEach(VisitClosure& closure);
};

// Visits every entry through the closure until the visitor stops.
int EntryArray::BSTArray_ForEach(VisitClosure& closure)
{
    int result = 1;
    for (Entry& entry : *this) {
        result = closure(entry);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1403848f0

// @f4 0x140385780
// BGSLocation::ForEachSpecialRef<<lambda_b6e3d9044e7c990fec09445e9887acf9> >   bgslocation.h:394
namespace f4m_140385790 {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct Container
{
    uint8_t gap0[0x80];
    ItemList items;
    uint8_t gap1[0x38];
    PairList pairs;
};

extern int lambda_b6e3d904_op_call(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int BGSLocation_ForEachSpecialRef_3(Container* container, void* context)
{
    int result = 1;
    uint32_t count = container->items.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->items.allocator.data);
        result = lambda_b6e3d904_op_call(context, entries + index);
    }
    if (result == 1) {
        Item item = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->pairs.begin(), *end = container->pairs.end(); pair != end; ++pair) {
            item.first = pair->first;
            item.second = pair->second;
            result = lambda_b6e3d904_op_call(context, &item);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace f4m_140385790
