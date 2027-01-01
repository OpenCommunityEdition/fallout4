#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <windows.h>

// @f4 0x141b8da90
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSTSmartPointer<BSResource::MemoryFileBuffer,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy   bstscattertable.h:1058
namespace f4m_141b8daa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void BSCRC32_GenerateCRC(void*, void*, int, int);
unsigned char BSTScatterTableKernel_SetAt(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(void*);

void BSTScatterTableBase_SetAtImpl(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    int tmp;
    BSCRC32_GenerateCRC(&tmp, apArg2, 0 + 0xc, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt(apArg1, apArg1->m20, tmp, apArg2, apArg3, apArg4)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash(apArg1);
        } while ((BSTScatterTableKernel_SetAt(apArg1, apArg1->m20, value, apArg2, apArg3, apArg4)) == 0);
    }
}
}   // namespace f4m_141b8daa0
