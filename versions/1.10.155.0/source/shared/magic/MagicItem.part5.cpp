#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <atomic>
#include <type_traits>
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>

// @f4 0x140079d10
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTrai   bstarray.inl:43
namespace f4m_140079d10 {
void BSTArrayBase_ctor(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x34];
    uint8_t unknown038;
};

Object* BSTArray_ctor_2(Object* object)
{
    object->unknown000 = 0x80000000;
    BSTArrayBase_ctor(&object->unknown038);
    return object;
}
}   // namespace f4m_140079d10

// @f4 0x140079d50
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::HandleEntry,2>::BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::HandleEntry,   bstsmallarray.inl:129
namespace f4m_140079d50 {
extern "C" void BSTArrayBase_ctor(void* p);

struct S { uint32_t f0; char pad[0x34]; };

S* BSTSmallArray_ctor(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x38);
    return self;
}
}   // namespace f4m_140079d50

// @f4 0x14007aa70
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::HandleEntry::`scalar deleting destructor'
namespace f4m_14007aa70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSQueuedResourceCollection_HandleEntry_dtor(void* object);

void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BSQueuedResourceCollection_HandleEntry_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007aa70
