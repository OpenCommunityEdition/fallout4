#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <stdarg.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <type_traits>
#include "BSReadWriteLock.h"
#include "BSTEventSource.h"
#include <new>
#include <string.h>
#include "BSTArray_inst.h"
#include <memory>
#include "BSScrapArray.h"
#include <xmmintrin.h>

// @f4 0x142046c00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,UIMenuEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BS   bstscattertable.h:1058
namespace f4m_142046c10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_142046c10
