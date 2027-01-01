#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <intrin.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x1427089e0
// BSScript::UnlinkedTypes::Function::~Function
namespace f4m_1427089f0 {
struct Array
{
    void* pad;
    void* data;
    uint64_t capacity;
    uint32_t size;
};

struct Function
{
    void* m0;
    unsigned char m8[0x18];
    Array arr20;
    Array arr40;
    Array arr60;
    Array arr80;
    unsigned char ma0;
};

void BSFixedString_dtor(void* object);
void BSScrapArrayAllocator_Deallocate(void* object);
void BSTArrayBase_dtor(void* object);
void UnlinkedTypes_InstructionStream_dtor(void* object);

static inline void ClearArray(Array* arr)
{
    void** p = (void**)arr->data;
    if (p != 0)
    {
        if (arr->size != 0)
        {
            uint64_t count = arr->size;
            do
            {
                BSFixedString_dtor(p);
                p = p + 1;
            } while (--count != 0);
        }
        BSScrapArrayAllocator_Deallocate(arr);
        (&arr->size)[0] = 0;
    }
    BSTArrayBase_dtor(&arr->size);
}

void UnlinkedTypes_Function_dtor(Function* a)
{
    UnlinkedTypes_InstructionStream_dtor((uint8_t*)a + 0xa0);
    ClearArray(&a->arr80);
    ClearArray(&a->arr60);
    ClearArray(&a->arr40);
    ClearArray(&a->arr20);
    BSFixedString_dtor((uint8_t*)a + 8);
    BSFixedString_dtor(a);
}
}   // namespace f4m_1427089f0
