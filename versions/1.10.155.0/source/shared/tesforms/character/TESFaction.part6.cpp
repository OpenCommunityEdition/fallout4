#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <string.h>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <float.h>
#include <new>
#include "TESForm.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405a7700
// BSSimpleList<RANK_DATA *>::AddHead   bssimplelist.inl:93
namespace f4m_1405a7710 {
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
}   // namespace f4m_1405a7710

// @f4 0x1405a77a0
// BSSimpleList<RANK_DATA *>::AddTail   bssimplelist.inl:237
namespace f4m_1405a77b0 {
struct MemoryManager;
struct ListNode;

typedef ListNode* (*NodeFactory)(void* item, void* context);

// A singly linked list whose first node is the list object itself.
struct ListNode
{
    void* item;
    ListNode* next;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateNode(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

inline ListNode* ConstructNode(void* memory, void* item)
{
    ListNode* node = static_cast<ListNode*>(memory);
    node->next = 0;
    node->item = item;
    return node;
}

// Appends the item to the end of the list; an empty first node is filled instead of linking a new one.
void BSSimpleList_AddTail(ListNode* list, void** itemSlot, NodeFactory factory, void* context)
{
    if (!*itemSlot)
    {
        return;
    }
    ListNode* last = list;
    while (last->next)
    {
        last = last->next;
    }
    if (last->item)
    {
        if (factory)
        {
            last->next = factory(*itemSlot, context);
        }
        else
        {
            void* memory = AllocateNode(sizeof(ListNode));
            last->next = memory ? ConstructNode(memory, *itemSlot) : 0;
        }
    }
    else
    {
        last->item = *itemSlot;
    }
}
}   // namespace f4m_1405a77b0
