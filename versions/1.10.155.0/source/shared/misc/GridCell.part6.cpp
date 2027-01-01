#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x1401d4130
// Find<GridCellArray::QueuedAttach,ArrayEqualFunctor<GridCellArray::QueuedAttach,TESObjectCELL *>,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:197
namespace f4m_1401d4140 {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int Find_f(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_1401d4140

// @f4 0x1401d42c0
// RemoveFirstEqual<GridCellArray::QueuedAttach,ArrayEqualFunctor<GridCellArray::QueuedAttach,TESObjectCELL *>,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:409
namespace f4m_1401d42d0 {
// RemoveFirstEqual_f: removes the pair whose key is the given one from an array of key/value pairs and says whether one was
// there: the first matching pair is found, and the pairs after it move down one place (an array of one pair is just
// emptied). The array uses include/ BSTArray.h; the pair is a private stand-in in own words.

struct KeyValuePair
{
    void* key;
    void* value;
};

struct PairArray
{
    bool RemoveFirstEqual_f(void* const& key);

    uint32_t Find(void* const& key) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<KeyValuePair*>(allocator.data)[i].key == key)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(KeyValuePair));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool PairArray::RemoveFirstEqual_f(void* const& key)
{
    uint32_t index = Find(key);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1401d42d0

// @f4 0x1401d4360
// RemoveFirstEqual<GridCellArray::QueuedAttach,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:417
namespace f4m_1401d4370 {
// Removes the first 16-byte entry whose key equals *key from a BSTArray; returns whether one was found.
// src: reasoned name unknown; kept as the placeholder.

struct ArrayEntry1401d4370 {
    void* key;
    void* value;
};

struct EntryArray1401d4370 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool RemoveFirstEqual_2(EntryArray1401d4370* array, void* const* key)
{
    int index = -1;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == -1; ++i) {
        if (static_cast<ArrayEntry1401d4370*>(array->allocator.data)[i].key == *key)
            index = i;
    }
    if (index != -1) {
        if (array->base.size == 1) {
            if (array->allocator.data)
                array->base.size = 0;
        } else {
            array->base.MoveItems(array->allocator.data, index, index + 1, array->base.size - index - 1, sizeof(ArrayEntry1401d4370));
            --array->base.size;
        }
    }
    return index != -1;
}
}   // namespace f4m_1401d4370
