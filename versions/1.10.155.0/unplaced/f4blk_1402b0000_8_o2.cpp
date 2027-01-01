#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "NiPoint3.h"


// 1.10.163: 0x1402b87a0
namespace f4m_1402b87a0 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(uint32_t value);
};

struct Node
{
    Element* elements[0x10];
    Node* next;
};

struct Container
{
    Node* node;
    uint8_t unknown008[0x20];
    Element** element;
    uint32_t count;
};

uint32_t FUN_1402b87a0(Container* container)
{
    Node* node = container->node;
    uint32_t count = container->count;
    Element** element = container->element;
    Element** end = node->elements + 0x10;

    while (count != 0)
    {
        Element* current = *element;
        --count;
        current->unknown168(0);
        ++element;
        if (element >= end)
        {
            node = node->next;
            if (node != 0)
            {
                element = node->elements;
                end = node->elements + 0x10;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402b87a0

// 1.10.163: 0x1402b8820
namespace f4m_1402b8820 {
struct BSFixedString_1402b8820
{
    void* m_data;
};

struct Secondary_1402b8820
{
    uint8_t  unk00[0x128];
    void**   targets;   // +0x128
    uint16_t unk130;    // +0x130
    uint16_t count;     // +0x132
};

struct Visual_1402b8820;

struct Obj_1402b8820
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Secondary_1402b8820* GetSecondary();  // +0x20
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Visual_1402b8820* GetVisual();        // +0x40
};

struct Entry_1402b8820
{
    Obj_1402b8820* object;  // +0x00
    bool           flag;    // +0x08
    uint8_t        pad[7];
};

struct Node_1402b8820
{
    Entry_1402b8820 entries[16];
    Node_1402b8820* next;   // +0x100
};

struct List_1402b8820
{
    Node_1402b8820*  head;       // +0x00
    uint8_t          unk08[0x20];
    Entry_1402b8820* current;    // +0x28
    uint32_t         remaining;  // +0x30
};

struct Handle_1402b8820
{
    uint32_t value;
};

struct TaskQueue_1402b8820;

extern BSFixedString_1402b8820 DAT_1458e29e8;
extern TaskQueue_1402b8820* DAT_145ac64f0;

extern "C" void* FUN_141b97a10(Visual_1402b8820* object, const BSFixedString_1402b8820& name);
extern "C" void  FUN_1402ad560(void* data, uint32_t limb);
extern "C" uint32_t FUN_1402bae30(void* target, bool* detachFlag);
extern "C" void  FUN_140d58c80(TaskQueue_1402b8820* queue, Handle_1402b8820* handle,
                               Obj_1402b8820* object, bool flag);

// src: PC_PDB_2019 0x1402b8820
int FUN_1402b8820(List_1402b8820* list, uint32_t** source)
{
    Node_1402b8820* node = list->head;
    uint32_t remaining = list->remaining;
    Entry_1402b8820* entry = list->current;
    Entry_1402b8820* end = node->entries + 16;

    while (remaining != 0)
    {
        Obj_1402b8820* object = entry->object;
        bool detach = false;
        memset(&detach, 0, 1);
        --remaining;
        uint32_t limb = 0;

        if (object != 0)
        {
            Visual_1402b8820* visual = object->GetVisual();
            if (visual != 0)
            {
                void* data = FUN_141b97a10(visual, DAT_1458e29e8);
                if (data != 0)
                {
                    do
                    {
                        FUN_1402ad560(data, limb);
                        ++limb;
                    } while (limb < 16);
                }
            }
            else
            {
                Secondary_1402b8820* secondary = object->GetSecondary();
                if (secondary != 0)
                {
                    uint32_t count = secondary->count;
                    uint32_t index = 0;
                    if (count != 0)
                    {
                        uintptr_t offset = 0;
                        do
                        {
                            if (limb == 1)
                                break;
                            void** base = secondary->targets;
                            void* target = *(void**)((char*)base + offset);
                            limb = FUN_1402bae30(target, &detach);
                            ++index;
                            offset += sizeof(void*);
                        } while (index < count);
                    }
                }
            }
        }

        {
            Handle_1402b8820 handle;
            handle.value = source[0][0];
            FUN_140d58c80(DAT_145ac64f0, &handle, entry->object, entry->flag);
        }
        ++entry;
        if (entry >= end)
        {
            node = node->next;
            if (node != 0)
            {
                entry = node->entries;
                end = node->entries + 16;
            }
        }
    }

    return 1;
}
}   // namespace f4m_1402b8820

// 1.10.163: 0x1402b89a0
namespace f4m_1402b89a0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1402b1da0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1402b89a0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1402b1da0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402b89a0

// 1.10.163: 0x1402b8a10
namespace f4m_1402b8a10 {
struct SceneEntry;
struct SceneVisitor;

enum VisitResult { Stop, Continue };

struct SceneEntries
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    SceneEntry* const* GetIterator(uint32_t index) const
    {
        SceneEntry* const* iterator = nullptr;
        if (size != 0)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

VisitResult FUN_1402b7290(SceneVisitor* visitor, SceneEntry* const* entry);

VisitResult FUN_1402b8a10(const SceneEntries* collection, SceneVisitor* visitor)
{
    VisitResult result = Continue;
    SceneEntry* const* begin = collection->GetIterator(0);
    SceneEntry* const* end = collection->GetIterator(collection->size);
    for (SceneEntry* const* entry = begin; entry != end; ++entry)
    {
        result = FUN_1402b7290(visitor, entry);
        if (result != Continue)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1402b8a10

// 1.10.163: 0x1402b8a80
namespace f4m_1402b8a80 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1402b3580(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1402b8a80(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1402b3580(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402b8a80

// 1.10.163: 0x1402b8b60
namespace f4m_1402b8b60 {
// BSTArray<BSDismember::DismemberCSData*,BSTArrayHeapAllocator>::ForEach<<lambda_c90618e4b80914671ef5f5fa35f54d2d> >
// src: PC_PDB_2019 0x1402b8b60
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace BSGraphics {
class StructuredBuffer;
class Renderer
{
public:
    bool IsBufferWritePending(StructuredBuffer& arBuffer);
};
}
extern BSGraphics::Renderer DAT_1461e0900; // BSGraphics::Renderer instance

namespace BSDismember {
struct DismemberCSData
{
    char pad[0x100];
    BSGraphics::StructuredBuffer* pBuffer; // +0x100
};
}

// lambda: [&iPending](BSDismember::DismemberCSData* apData)
struct Lambda_1402b8b60
{
    int& riPending;
    BSContainer::ForEachResult operator()(BSDismember::DismemberCSData* apData) const
    {
        riPending = DAT_1461e0900.IsBufferWritePending(*apData->pBuffer);
        return (BSContainer::ForEachResult)(riPending == 0);
    }
};

struct DataArray_1402b8b60
{
    BSDismember::DismemberCSData** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    BSDismember::DismemberCSData* const* begin() const { return uiSize == 0 ? NULL : pData; }
    BSDismember::DismemberCSData* const* end() const { return uiSize == 0 ? NULL : pData + uiSize; }

    BSContainer::ForEachResult FUN_1402b8b60(const Lambda_1402b8b60& functor) const;
};

BSContainer::ForEachResult DataArray_1402b8b60::FUN_1402b8b60(const Lambda_1402b8b60& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BSDismember::DismemberCSData* const* it = begin(), *const* last = end(); it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1402b8b60

// 1.10.163: 0x1402b8c70
namespace f4m_1402b8c70 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1402b36f0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1402b8c70(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1402b36f0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402b8c70

// 1.10.163: 0x1402b8ce0
namespace f4m_1402b8ce0 {
struct Item;
struct Context;

uint32_t FUN_1402b4b90(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1402b8ce0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1402b4b90(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1402b8ce0
