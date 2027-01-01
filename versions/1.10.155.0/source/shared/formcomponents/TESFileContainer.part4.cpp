#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140151580
// BSStaticArray<TESFile *>::BSStaticArray<TESFile *>   bsstaticarray.h:129
namespace f4m_140151590 {
extern "C" {
    void BSStaticArray_AllocateElements(void* param1, uint32_t param2);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

TargetObject* BSStaticArray_ctor(TargetObject* self, uint32_t unk_arg1) {
    self->unk_field_0 = 0;
    self->unk_field_1 = unk_arg1;
    BSStaticArray_AllocateElements(self, unk_arg1);
    return self;
}
}   // namespace f4m_140151590

// @f4 0x140151620
// BSStaticArray<TESFile *>::~BSStaticArray<TESFile *>   bsstaticarray.h:136
namespace f4m_140151630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSStaticArray_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140151630

// @f4 0x1401518c0
// BSStaticArray<TESFile *>::AllocateElements   bsstaticarray.h:78
namespace f4m_1401518d0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1401518d0_Struct
{
    void* data;
    uint32_t count;
};

extern "C" void BSStaticArray_AllocateElements(FUN_1401518d0_Struct* self)
{
    uint32_t count = self->count;
    if (count != 0) {
        uint64_t size = static_cast<uint64_t>(count) << 3;
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        self->data = MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    } else {
        self->data = nullptr;
    }
}
}   // namespace f4m_1401518d0

// @f4 0x140151970
// BSStaticArray<TESFile *>::DeallocateElements   bsstaticarray.h:95
namespace f4m_140151980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSStaticArray_DeallocateElements(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140151980

// @f4 0x1401519f0
// BSStaticArray<TESFile *>::QBase   bsstaticarray.h:41
namespace f4m_140151a00 {
// Returns the pointer stored at the start of the object.
void* BSStaticArray_QBase(void** object)
{
    return *object;
}
}   // namespace f4m_140151a00

// @f4 0x140151a00
// BSStaticArray<TESFile *>::SetSize   bsstaticarray.h:142
namespace f4m_140151a10 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Buffer_140151a10
{
    void* data;     // 0x00
    int size;       // 0x08

    void BSStaticArray_AllocateElements();
    void BSStaticArray_SetSize(int newSize);
};

void Buffer_140151a10::BSStaticArray_SetSize(int newSize)
{
    if (newSize != size)
    {
        void* old = data;
        if (old)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, old, false);
            data = 0;
        }
        size = newSize;
        BSStaticArray_AllocateElements();
    }
}
}   // namespace f4m_140151a10
