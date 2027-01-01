#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include "MemoryManager.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <stddef.h>
#include <atomic>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "ENUM_FORM_ID.h"
#include "CHUNK_ID.h"
#include "BSSimpleList.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include <string.h>
#include <pshpack1.h>
#include <poppack.h>
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "BSHandleRefObject.h"
#include "NiTransform.h"
#include "BSPointerHandle.h"
#include "NiObject.h"
#include <new>
#include <type_traits>
#include <utility>
#include "BSScrapArray.h"

// @f4 0x1403d7ea0
// BSSimpleList<TESObjectCELL::RENDER_FAILURE_DATA *>::AddTail   bssimplelist.inl:237
namespace f4m_1403d7eb0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1403d7eb0 {
    explicit ListNode1403d7eb0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1403d7eb0* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode1403d7eb0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1403d7eb0::BSSimpleList_AddTail(void* const& value, ListNode1403d7eb0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1403d7eb0* node = this;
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
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode1403d7eb0), 0, false);
        node->next = memory ? new (memory) ListNode1403d7eb0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1403d7eb0
