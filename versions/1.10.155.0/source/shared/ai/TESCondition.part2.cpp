#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x14072a920
// ConditionCheckParams::AddExtraForm   tescondition.cpp:175
namespace f4m_14072a930 {
struct FUN_14072a930_Struct {
    uint64_t unk00[7];
    void* items[5];
    uint32_t count;
};

extern "C" void ConditionCheckParams_AddExtraForm(FUN_14072a930_Struct* self, void* value)
{
    if (value == nullptr) {
        return;
    }
    uint32_t count = self->count;
    if (count >= 5) {
        return;
    }
    uint8_t found = 0;
    uint32_t i = 0;
    if (count != 0) {
        do {
            if (found != 0) {
                return;
            }
            found = (self->items[i] == value) ? 1 : 0;
            ++i;
        } while (i < count);
        if (found != 0) {
            return;
        }
    }
    self->items[count] = value;
    ++self->count;
}
}   // namespace f4m_14072a930

// @f4 0x14072ad80
// TESCondition::RemoveConditionItem   tescondition.cpp:455
namespace f4m_14072ad90 {
struct OwnedObject;

struct ListNode_14072ad90
{
    ListNode_14072ad90* next;   
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void TESConditionItem_dtor(ListNode_14072ad90* node);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void TESCondition_RemoveConditionItem(ListNode_14072ad90* head, ListNode_14072ad90* target)
{
    ListNode_14072ad90* node = head->next;
    if (node == nullptr)
        return;

    ListNode_14072ad90* previous = head;
    do
    {
        if (node == target)
        {
            previous->next = node->next;
            TESConditionItem_dtor(node);

            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

            MemoryManager_Deallocate((uint64_t*)&DAT_1438cc980, (OwnedObject*)node, false);
            return;
        }
        previous = node;
        node = node->next;
    } while (node != nullptr);
}
}   // namespace f4m_14072ad90

// @f4 0x14072aeb0
// TESCondition::ClearAllConditionItems   tescondition.cpp:560
namespace f4m_14072aec0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Node_14072aec0
{
    Node_14072aec0* next;
};

void TESConditionItem_dtor(Node_14072aec0* node) throw();

struct List_14072aec0
{
    void TESCondition_ClearAllConditionItems();

    Node_14072aec0* head;
};

void List_14072aec0::TESCondition_ClearAllConditionItems()
{
    Node_14072aec0* node = head;
    if (node)
    {
        do
        {
            Node_14072aec0* current = node;
            node = node->next;
            TESConditionItem_dtor(current);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(current, false);
        } while (node);
        head = node;
    }
    else
    {
        head = 0;
    }
}
}   // namespace f4m_14072aec0

// @f4 0x14072b0e0
// TESCondition::RemoveConditionItem   tescondition.cpp:479
namespace f4m_14072b0f0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct ListEntry {
    ListEntry* next;
};

void TESConditionItem_dtor(ListEntry* entry);

struct EntryList {
    void TESCondition_RemoveConditionItem_2(int32_t index);

    ListEntry* head;
};

// Removes and frees the entry at index.
void EntryList::TESCondition_RemoveConditionItem_2(int32_t index) {
    ListEntry* previous = reinterpret_cast<ListEntry*>(this);
    int32_t i = 0;
    for (ListEntry* entry = head; entry; entry = entry->next, ++i) {
        if (i == index) {
            previous->next = entry->next;
            TESConditionItem_dtor(entry);
            GetMemoryManager()->Deallocate(entry, false);
            return;
        }
        if (i >= index) {
            return;
        }
        previous = entry;
    }
}
}   // namespace f4m_14072b0f0

// @f4 0x14072b990
// TESConditionItem::`scalar deleting destructor'
namespace f4m_14072b9a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TESConditionItem_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESConditionItem_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TESConditionItem_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14072b9a0
