#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>
#include <stdlib.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSFixedString.h"
#include <atomic>
#include <windows.h>
#include "BSTEventSink.h"
#include <Windows.h>
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "NiPointer_NiTexture.h"
#include <memory>
#include <math.h>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141cb1c90
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResour   bstscattertable.h:1098
namespace f4m_141cb1ca0 {
struct Table_141cb1ca0
{
    char pad[0x20];
    void* entries;          // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed, uint32_t size);
void BSTScatterTableBase_Rehash(Table_141cb1ca0* self);
int BSTScatterTableKernel_SetAtIfNotPresent(Table_141cb1ca0* self, void* entries, uint32_t hash, const void* key, void* a, void* b);

bool BSTScatterTableBase_SetAtIfNotPresentImpl(Table_141cb1ca0* self, const void* key, void* a, void* b)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 12, 0);
    uint32_t h = hash;
    int result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->entries, h, key, a, b);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->entries, h, key, a, b);
    }
    return result == 1;
}
}   // namespace f4m_141cb1ca0
