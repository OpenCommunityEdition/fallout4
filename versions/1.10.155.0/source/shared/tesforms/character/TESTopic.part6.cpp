#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include <string.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14061c840
// ArrayBuildHeap<TESForm *,int __cdecl(TESForm *,TESForm *),BSTArrayHeapAllocator>   bstarrayalg.inl:118
namespace f4m_14061c850 {
// Orders two elements: negative when the first sorts before the second.
// src: reasoned name
typedef int (*ElementCompare)(void* left, void* right);

// Moves one element down a binary heap until both children are ordered before it.
// src: reasoned name
void SiftDown(BSTArrayHeapAllocator* allocator, uint32_t index, uint32_t count, ElementCompare compare)
{
    void* item = ((void**)allocator->data)[index];
    uint32_t parent = index;
    uint32_t child = index * 2 + 1;
    if (child < count)
    {
        do
        {
            uint32_t right = child + 1;
            if (right < count && compare(((void**)allocator->data)[child], ((void**)allocator->data)[right]) < 0)
                child = right;
            void** base = (void**)allocator->data;
            if (compare((base + child)[0], item) < 0)
                break;
            ((void**)allocator->data)[parent] = ((void**)allocator->data)[child];
            parent = child;
            child = child * 2 + 1;
        } while (child < count);
    }
    ((void**)allocator->data)[parent] = item;
}
}   // namespace f4m_14061c850

// @f4 0x14061cae0
// HeapSort<TESForm *,int __cdecl(TESForm *,TESForm *),BSTArrayHeapAllocator>   bstarrayalg.inl:148
namespace f4m_14061caf0 {
class TESForm;
class FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
void ArrayBuildHeap_f(FormArray& arArray, int iIndex, unsigned iSize, int (&arFunctor)(TESForm*, TESForm*));
// src: PC_PDB_2019 0x14061caf0
void HeapSort_f(FormArray& arArray, int (&arFunctor)(TESForm*, TESForm*))
{
    unsigned iSize = arArray.size;
    if (iSize > 1)
    {
        int i = (iSize >> 1) - 1;
        for (; i >= 0; --i)
            ArrayBuildHeap_f(arArray, i, arArray.size, arFunctor);
        int iLast = arArray.size - 1;
        __int64 iEnd = iLast;
        if (iLast > 0)
        {
            do
            {
                TESForm* pFirst = static_cast<TESForm**>(arArray.data)[0];
                TESForm** pBuffer = static_cast<TESForm**>(arArray.data);
                pBuffer[0] = pBuffer[iEnd];
                pBuffer[iEnd] = pFirst;
                ArrayBuildHeap_f(arArray, 0, iLast--, arFunctor);
                --iEnd;
            } while (iLast > 0);
        }
    }
}
}   // namespace f4m_14061caf0

// @f4 0x14061d8f0
// BSSimpleList<TESTopic *>::`scalar deleting destructor'
namespace f4m_14061d900 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSSimpleList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSSimpleList_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSSimpleList_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14061d900

// @f4 0x14061db50
// BSSimpleList<TESTopic *>::AddHead   bssimplelist.inl:93
namespace f4m_14061db60 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_14061db60

// @f4 0x14061dbf0
// BSSimpleList<TESTopic *>::AddTail   bssimplelist.inl:237
namespace f4m_14061dc00 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode14061dc00 {
    explicit ListNode14061dc00(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode14061dc00* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode14061dc00* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode14061dc00::BSSimpleList_AddTail(void* const& value, ListNode14061dc00* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode14061dc00* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode14061dc00), 0, false);
        node->next = memory ? new (memory) ListNode14061dc00(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_14061dc00

// @f4 0x14061e110
// BSTScatterTableBase<BSTScatterTableTraits<TESTopic *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopic *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopi   bstscattertable.h:1133
namespace f4m_14061e120 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_14061e120

// @f4 0x14061e910
// BSSimpleList<TESTopic *>::RemoveAll   bssimplelist.inl:19
namespace f4m_14061e920 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_scalar_deleting_destructor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_RemoveAll(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            BSSimpleList_scalar_deleting_destructor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_14061e920

// @f4 0x14061e9a0
// BSSimpleList<TESTopic *>::RemoveHead   bssimplelist.inl:190
namespace f4m_14061e9b0 {
extern "C" void BSSimpleList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Node_14028c3f0 {
    Node_14028c3f0* next;
    Node_14028c3f0* prev;
};

struct List_14028c3f0 {
    Node_14028c3f0* head;
    Node_14028c3f0* tail;
};

extern "C" void BSSimpleList_RemoveHead(List_14028c3f0* self, void (*callback)(void*, void*), void* arg)
{
    Node_14028c3f0* node = self->tail;
    if (node != nullptr) {
        self->tail = node->prev;
        self->head = node->next;
        node->prev = nullptr;
        if (callback != nullptr) {
            callback(node, arg);
            return;
        }
        BSSimpleList_dtor(node);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        return;
    }
    self->head = nullptr;
}
}   // namespace f4m_14061e9b0

// @f4 0x14061ecf0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopic *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopic *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopi   bstscattertable.h:1077
namespace f4m_14061ed00 {
struct HashMap_14061ed00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14061ed00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14061ed00* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14061ed00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14061ed00
