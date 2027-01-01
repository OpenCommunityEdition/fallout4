// @f4 0x1406fc1f0
// BSTPriorityQueue<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTDefaultBinaryHeap>::BSTPriorityQueue<BSTTuple<unsigned int,float>,TupleUtils::SecondObj   bstpriorityqueue.h:91
#include "f4_common.h"
#include "BSTArray.h"
struct BSTArrayBase;

// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_1406fc200
{
    void* value;
};

// BSTArray<PointerEntry_1406fc200, BSTArrayHeapAllocator>
struct PointerEntryArray_1406fc200 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_1406fc200* BSTPriorityQueue_ctor(PointerEntryArray_1406fc200* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry_1406fc200));
    return array;
}
