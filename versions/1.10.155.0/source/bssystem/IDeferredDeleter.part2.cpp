#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>

// @f4 0x141b66d30
// IDDQueueCollection::RegisterQueue   ideferreddeleter.cpp:19
namespace f4m_141b66d40 {
struct IGCQueue; // src: PDB 1.10.155

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase // src: PDB 1.10.155
{
    void Add(T aValue)
    {
        uint32_t allocSize = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = BSTArrayBase::AddUninitialized(functor, allocSize, sizeof(T));
        T* slot = (T*)((char*)this->data + (uint64_t)index * sizeof(T));
        if (slot != nullptr)
        {
            *slot = aValue;
        }
    }
};

struct IDDQueueCollection // src: PDB 1.10.155
{
    void* vftable;
    BSTArray<IGCQueue*> QueuesToPumpA;

    void IDDQueueCollection_RegisterQueue(IGCQueue* arQueueToAdd); // src: PDB 1.10.155
};

// IDDQueueCollection::RegisterQueue  // src: PDB 1.10.155
void IDDQueueCollection::IDDQueueCollection_RegisterQueue(IGCQueue* arQueueToAdd)
{
    this->QueuesToPumpA.Add(arQueueToAdd);
}
}   // namespace f4m_141b66d40

// @f4 0x141b66d90
// IDDQueueCollection::UnregisterQueue   ideferreddeleter.cpp:26
namespace f4m_141b66da0 {
struct Table {};

struct Owner {
    char prefix[8];
    Table table;
};

void* RemoveFirstEqualFast_f(Table* table, void* const* key);

void* IDDQueueCollection_UnregisterQueue(Owner* owner, void* key)
{
    return RemoveFirstEqualFast_f(&owner->table, &key);
}
}   // namespace f4m_141b66da0
