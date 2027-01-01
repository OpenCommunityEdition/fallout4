#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>

// @f4 0x1402231d0
// BSTScrapSet<TESObjectREFR *>::ForEach<<lambda_e48c2df348cb971fca616d8d5367bfb4> >   bstscrapset.h:82
namespace f4m_1402231e0 {
// Walks the node's slot table: each slot's object is offered to the first callee, then the paired
// leading slot is offered to the second callee, and the walk stops at the first refusal. The slot
// after the table is offered to the first callee once more.

struct SlotNode {
    void* leadingSlot;                  // 0x00: first of the paired leading slots
    unsigned char field_0x08[0x28];
    void* firstSlot;                    // 0x30: first of the slot table
    unsigned char field_0x38[0x30];
    unsigned int count;                 // 0x68
};

struct SlotOwner {
    unsigned char field_0x00[0x10];
    SlotNode* node;                     // 0x10
};

int BSTBTreePolicy_IterateNode(void* object, void** value);
int lambda_e48c2df3_op_call(void* value, void* object);

void BSTScrapSet_ForEach(SlotOwner* owner, void* initialValue)
{
    void* value = initialValue;
    SlotNode* node = owner->node;
    if (node != nullptr) {
        unsigned int remaining = node->count;
        if (remaining != 0) {
            void** slot = &node->firstSlot;
            void** leading = &node->leadingSlot;
            do {
                if (*slot != nullptr) {
                    if (BSTBTreePolicy_IterateNode(*slot, &value) != 1) {
                        return;
                    }
                }
                if (lambda_e48c2df3_op_call(value, *leading) != 1) {
                    return;
                }
                ++slot;
                ++leading;
            } while (--remaining != 0);
            if (*slot != nullptr) {
                BSTBTreePolicy_IterateNode(*slot, &value);
            }
        }
    }
}
}   // namespace f4m_1402231e0
