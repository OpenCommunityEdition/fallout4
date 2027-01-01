#include "f4_common.h"
#include <vector>
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdexcept>
#include <stdint.h>


// 1.10.163: 0x14269c0f0
namespace f4m_14269c0f0 {
extern void (*DAT_1465a34c0)(void* memory);

// The game's std::vector layout (VS2012).
struct VectorStorage {
    void* first;
    void* last;
    void* end;
};

struct TrackedEntry {
    uint8_t unk00[0x10];
    VectorStorage samples;
    uint8_t unk28[0x48];
};

struct TrackedEntryVector {
    void FUN_14269c0f0();

    TrackedEntry* first;
    TrackedEntry* last;
    TrackedEntry* end;
};

// Frees every entry's samples and then the entries themselves.
void TrackedEntryVector::FUN_14269c0f0() {
    if (first) {
        TrackedEntry* stop = last;
        for (TrackedEntry* entry = first; entry != stop; ++entry) {
            if (entry && entry->samples.first) {
                DAT_1465a34c0(entry->samples.first);
                entry->samples.first = 0;
                entry->samples.last = 0;
                entry->samples.end = 0;
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_14269c0f0

// 1.10.163: 0x14269c4b0
namespace f4m_14269c4b0 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator FUN_14269c4b0(Iterator from, Iterator to);
};

Entry* FUN_142699f00(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_14269be40(EntryArray* array, Entry* from, Entry* to);
void FUN_14269c350(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_14269c4b0(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_14269c350(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_142699f00(to.position, last, from.position, from);
        FUN_14269be40(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_14269c4b0
