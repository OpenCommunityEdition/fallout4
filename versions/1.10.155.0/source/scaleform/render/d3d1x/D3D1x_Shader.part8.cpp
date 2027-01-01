#include "f4_common.h"
#include <new>
#include <string.h>
#include <d3d11.h>

// @f4 0x14233b0a0
// Scaleform::Render::PagedItemBuffer<Scaleform::Render::VertexElement,32>::AddItems   render_containers.h:699
namespace f4m_14233b0b0 {
// src: PC_PDB_2019 0x14233b0b0 (Scaleform::Render, PagedItemBuffer and VertexElement: names in the decorated names)
// src: PDB 1.10.155 (the layout of PagedItemBuffer and its Page)
namespace Scaleform
{
namespace Render
{

struct VertexElement
{
    uint8_t unknown000[0x8];
};

template <class T, unsigned int N>
class PagedItemBuffer
{
public:
    struct Page
    {
        uint8_t unknown000[0x8];
        unsigned int Count;
        T Items[N];
    };

    // src: PC_PDB_2019 0x14233b0b0
    T* AddItems(T* source, unsigned int count);

private:
    // src: PC_PDB_2019 0x14233c9c0
    void ensureCountAvailable(unsigned int count);

    uint8_t unknown000[0x8];
    Page* pLast;
};

template <>
VertexElement* PagedItemBuffer<VertexElement, 32>::AddItems(VertexElement* source, unsigned int count)
{
    ensureCountAvailable(count);
    VertexElement* start = pLast->Items + pLast->Count;
    if (count != 0)
    {
        VertexElement* dest = start;
        for (unsigned int i = 0; i < count; ++i)
        {
            new (dest) VertexElement(*source);
            ++dest;
            ++source;
        }
    }
    pLast->Count += count;
    return start;
}

}
}
}   // namespace f4m_14233b0b0

// @f4 0x14233b1b0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:414
namespace f4m_14233b1c0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity(object, context, capacity * 2 + 2);
}
}   // namespace f4m_14233b1c0

// @f4 0x14233b200
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:236
namespace f4m_14233b210 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x20];
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_14233b210

// @f4 0x14233b260
// Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement,Scaleform::Render::VertexFormat,32,8>::Clear   render_containers.h:1583
namespace f4m_14233b270 {
// The global memory manager singleton used to release list nodes.
extern void* Scaleform_Memory_pGlobalHeap;

// Clears the sub-object that follows the two list links.
extern void Render_PagedItemBuffer_freePages(void* subObject, uint32_t value);

// Virtual interface of the global memory manager; block release is the thirteenth slot.
struct MemoryManager {
    virtual void reserve00() = 0;
    virtual void reserve01() = 0;
    virtual void reserve02() = 0;
    virtual void reserve03() = 0;
    virtual void reserve04() = 0;
    virtual void reserve05() = 0;
    virtual void reserve06() = 0;
    virtual void reserve07() = 0;
    virtual void reserve08() = 0;
    virtual void reserve09() = 0;
    virtual void reserve10() = 0;
    virtual void reserve11() = 0;
    virtual void releaseBlock(void* block) = 0;
};

// A singly linked node: the next link is the first member.
struct ListNode {
    ListNode* next;
};

// A list holder: head and tail links followed by the sub-object to clear.
struct ListNodeHolder {
    ListNode* head;
    ListNode* tail;
    void* subObject;
};

// Render_MultiKeyCollection_Clear: releases every node of the linked list and clears the holder.
void Render_MultiKeyCollection_Clear(ListNodeHolder* self)
{
    ListNode* current = self->head;
    ListNode* previous = NULL;

    while (current != NULL) {
        if (previous != NULL) {
            ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->releaseBlock(previous);
        }
        previous = current;
        current = current->next;
    }
    if (previous != NULL) {
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->releaseBlock(previous);
        previous = NULL;
    }

    self->head = previous;
    self->tail = previous;
    Render_PagedItemBuffer_freePages(&self->subObject, 0);
}
}   // namespace f4m_14233b270
