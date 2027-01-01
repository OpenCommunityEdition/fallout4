#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "TESForm.h"
#include "BSSimpleList.h"
#include <stddef.h>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <type_traits>
#include <atomic>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "BSPointerHandle.h"
#include <stdlib.h>
#include <emmintrin.h>
#include "NiPointer.h"

// @f4 0x1405ebcc0
// IsInArray<TESGlobal *,ArrayEqualFunctor<TESGlobal *,TESGlobal *>,BSTArrayHeapAllocator,TESGlobal *>   bstarrayalg.h:305
namespace f4m_1405ebcd0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_5(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebcd0

// @f4 0x1405ebd80
// IsInArray<TESQuestTarget *,ArrayEqualFunctor<TESQuestTarget *,TESQuestTarget *>,BSScrapArrayAllocator,TESQuestTarget *>   bstarrayalg.h:305
namespace f4m_1405ebd90 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_1405ebd90 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_7(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_1405ebd90::IsInArray_7(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebd90

// @f4 0x1405ebde0
// IsInArray<TESQuestTarget *,ArrayEqualFunctor<TESQuestTarget *,TESQuestTarget *>,BSTArrayHeapAllocator,TESQuestTarget *>   bstarrayalg.h:305
namespace f4m_1405ebdf0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_8(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebdf0

// @f4 0x1405ebe40
// IsInArray<TESQuestTarget *,BSScrapArrayAllocator,TESQuestTarget *>   bstarrayalg.h:310
namespace f4m_1405ebe50 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_1405ebe50 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_9(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_1405ebe50::IsInArray_9(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebe50

// @f4 0x1405ebea0
// IsInArray<TESQuestTarget *,BSTArrayHeapAllocator,TESQuestTarget *>   bstarrayalg.h:310
namespace f4m_1405ebeb0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_10(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebeb0

// @f4 0x1405f1a50
// BSSimpleList<TESQuestStageItem *>::AddHead   bssimplelist.inl:93
namespace f4m_1405f1a60 {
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
}   // namespace f4m_1405f1a60

// @f4 0x1405f1c90
// BSSimpleList<TESQuestStageItem *>::AddTail   bssimplelist.inl:237
namespace f4m_1405f1ca0 {
struct ListItem;
struct NodeFactoryContext;
struct MemoryManager;

struct ListNode
{
    ListItem* item;
    ListNode* next;

    explicit ListNode(ListItem* const& value) : item(value), next(0)
    {
    }
};

typedef ListNode* (*CreateNode)(ListItem* item, NodeFactoryContext* context);

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void BSSimpleList_AddTail(ListNode* node, ListItem* const& value, CreateNode create,
                   NodeFactoryContext* context)
{
    ListItem* item = value;
    if (item)
    {
        while (node->next)
            node = node->next;

        if (node->item)
        {
            if (create)
            {
                node->next = create(item, context);
            }
            else
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ListNode), 0, false);
                node->next = memory ? new (memory) ListNode(value) : 0;
            }
        }
        else
        {
            node->item = item;
        }
    }
}
}   // namespace f4m_1405f1ca0
