#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <string.h>
#include <new>
#include <memory>
#include <utility>
#include "BSFixedString.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <cstdint>

// @f4 0x1412fc880
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1058
namespace f4m_1412fc890 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1412fc890
