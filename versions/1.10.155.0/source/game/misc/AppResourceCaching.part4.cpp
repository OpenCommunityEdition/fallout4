#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include "BSTEventSink.h"
#include <ctype.h>
#include <windows.h>
#include "BSSpinLock.h"

// @f4 0x140d0d8c0
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResour   bstscattertable.h:1058
namespace f4m_140d0d8d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char BSTScatterTableKernel_SetAt_3(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_3(void*);
void BSCRC32_GenerateCRC(void*, void*, int, int);

void BSTScatterTableBase_SetAtImpl_3(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    int tmp;
    BSCRC32_GenerateCRC(&tmp, apArg2, 0 + 0xc, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_3(apArg1, apArg1->m20, tmp, apArg2, apArg3, apArg4)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_3(apArg1);
        } while ((BSTScatterTableKernel_SetAt_3(apArg1, apArg1->m20, value, apArg2, apArg3, apArg4)) == 0);
    }
}
}   // namespace f4m_140d0d8d0
