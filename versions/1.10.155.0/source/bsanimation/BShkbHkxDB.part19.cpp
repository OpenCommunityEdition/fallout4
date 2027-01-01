#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <cstring>
#include <string.h>
#include <intrin.h>

// @f4 0x1414a93d0
// BSTSmallArray<LoadedBehavior,1>::BSTSmallArray<LoadedBehavior,1>   bstsmallarray.inl:129
namespace f4m_1414a93e0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_2(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1414a93e0

// @f4 0x1414a9d40
// BSTArray<LoadedBehavior,BSTSmallArrayHeapAllocator<8> >::~BSTArray<LoadedBehavior,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:155
namespace f4m_1414a9d50 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void BSTArray_Clear_2(Object* object, bool flag);
void BSTArrayBase_dtor(uint8_t* field);

void BSTArray_dtor_2(Object* object)
{
    BSTArray_Clear_2(object, true);
    BSTArrayBase_dtor(&object->unknown010);
}
}   // namespace f4m_1414a9d50

// @f4 0x1414a9f90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,hkbStateMachine *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1024
namespace f4m_1414a9fa0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1414a9fa0
