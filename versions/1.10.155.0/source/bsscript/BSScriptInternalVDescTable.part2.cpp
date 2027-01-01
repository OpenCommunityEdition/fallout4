#include "f4_common.h"


// @f4 0x142793fa0
// BSScript::Internal::VDescTable::VDescTable   bsscriptinternalvdesctable.cpp:46
namespace f4m_142793fb0 {
// Sets up a table: remembers two counts and allocates the combined number of entries,
// each entry starting with an empty cached string.

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

static inline void* HeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct CachedString {
    void* text;
};
void BSFixedString_ctor(CachedString* s);

struct Entry {
    CachedString name;
    union {
        uint64_t value;
        uint32_t low;
    };
    Entry()
    {
        BSFixedString_ctor(&name);
        value = 0;
        low = 0;
    }
    ~Entry() {}
    static void* operator new[](size_t size) { return HeapAllocate(size); }
};

struct EntryTable {
    Entry* entries;
    uint16_t head;
    uint16_t total;
    EntryTable(uint16_t a, uint16_t b);
};

// src: reasoned name (sizes and call pattern)
EntryTable::EntryTable(uint16_t a, uint16_t b)
{
    entries = 0;
    b += a;
    total = b;
    head = a;
    if (b)
        entries = new Entry[b];
}
}   // namespace f4m_142793fb0
