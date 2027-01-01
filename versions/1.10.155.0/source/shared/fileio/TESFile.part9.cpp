#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "BSTArray.h"
#include <windows.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include <new>
#include <stdlib.h>
#include <errno.h>
#include "CHUNK_ID.h"
#include <algorithm>
#include <type_traits>
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1401351b0
// BSSimpleList<char *>::AddTail   bssimplelist.inl:237
namespace f4m_1401351c0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1401351c0 {
    explicit ListNode1401351c0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1401351c0* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode1401351c0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1401351c0::BSSimpleList_AddTail(void* const& value, ListNode1401351c0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1401351c0* node = this;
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
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode1401351c0), 0, false);
        node->next = memory ? new (memory) ListNode1401351c0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1401351c0

// @f4 0x140135280
// BSSimpleList<_ULARGE_INTEGER *>::AddTail   bssimplelist.inl:237
namespace f4m_140135290 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140135290 {
    explicit ListNode140135290(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140135290* next;  // 08

    void BSSimpleList_AddTail_2(void* const& value, ListNode140135290* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140135290::BSSimpleList_AddTail_2(void* const& value, ListNode140135290* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140135290* node = this;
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
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode140135290), 0, false);
        node->next = memory ? new (memory) ListNode140135290(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140135290

// @f4 0x1401358d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum ENUM_FORM_ID,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1133
namespace f4m_1401358e0 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_2(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 4);
    }
    return ok;
}
}   // namespace f4m_1401358e0

// @f4 0x140136d70
// NiTArray<unsigned int,NiTMallocInterface<unsigned int> >::SetAt   nitarray.inl:151
namespace f4m_140136d80 {
struct SparseUInt32Array {
    virtual ~SparseUInt32Array();
    uint32_t* entries;
    uint16_t capacity;
    uint16_t size;
    uint16_t occupied;
};

// src: Reasoned from the indexed assignment and the count of nonzero entries.
void SetSparseUInt32At(SparseUInt32Array* array, uint32_t index, const uint32_t& value) {
    if (index >= array->size) {
        array->size = static_cast<uint16_t>(index + 1);
        if (value)
            ++array->occupied;
    } else if (value) {
        if (!array->entries[index])
            ++array->occupied;
    } else if (array->entries[index]) {
        --array->occupied;
    }
    array->entries[index] = value;
}
}   // namespace f4m_140136d80

// @f4 0x140136ea0
// NiTArray<unsigned int,NiTMallocInterface<unsigned int> >::SetAtGrow   nitarray.inl:189
namespace f4m_140136eb0 {
template <class T>
class NiTMallocInterface
{
};

template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray() {}
    void SetSize(unsigned int uiMaxSize);
    unsigned int SetAtGrow(unsigned int uiIndex, const T& element);

    T* m_pBase;                     // 0x08
    unsigned short m_usMaxSize;     // 0x10
    unsigned short m_usSize;        // 0x12
    unsigned short m_usESize;       // 0x14
    unsigned short m_usGrowBy;      // 0x16
};

// src: PC_PDB_2019 0x140136eb0
template <>
unsigned int NiTArray<unsigned int, NiTMallocInterface<unsigned int> >::SetAtGrow(unsigned int uiIndex, const unsigned int& element)
{
    if (uiIndex >= m_usMaxSize)
        SetSize(m_usGrowBy + uiIndex);

    if (uiIndex >= m_usSize)
    {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != 0)
            ++m_usESize;
    }
    else if (element != 0)
    {
        if (m_pBase[uiIndex] == 0)
            ++m_usESize;
    }
    else if (m_pBase[uiIndex] != 0)
    {
        --m_usESize;
    }

    m_pBase[uiIndex] = element;
    return uiIndex;
}
}   // namespace f4m_140136eb0
