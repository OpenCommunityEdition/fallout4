#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"


// 1.10.163: 0x140226f00
namespace f4m_140226f00 {
// addr: 0x140226f00
// src: reasoned from PC_PDB_2019 0x140226f00
// BGSTypedFormValuePair::ForEachPair with a forwarding closure

class TESForm;

template <class T1, class T2>
struct BSTTuple;

template <class T>
class BSScrapArray;

namespace Workshop
{
    template <class T>
    void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, uint32_t>>& items, T* form, uint32_t count);
}

struct Form_140226f00
{
    uint8_t unk_00[0x1a];
    uint8_t formType;
};

struct Pair_140226f00
{
    TESForm* form;
    uint32_t value;
};

struct Pairs_140226f00
{
    Pair_140226f00* data;
    uint32_t capacity;
    uint32_t pad_0c;
    uint32_t size;
};

struct Captures_140226f00
{
    BSScrapArray<BSTTuple<TESForm*, uint32_t>>* items;
    uint32_t* count;
};

struct Func_140226f00
{
    Captures_140226f00* captures;
};

void FUN_140226f00(Func_140226f00& arFunc, const Pairs_140226f00* apPairs)
{
    if (apPairs)
    {
        Pair_140226f00* it = apPairs->size == 0 ? 0 : apPairs->data;
        Pair_140226f00* last = apPairs->size == 0 ? 0 : apPairs->data + apPairs->size;
        for (; it != last; ++it)
        {
            TESForm* form = it->form;
            uint32_t value = it->value;
            if (reinterpret_cast<Form_140226f00*>(form)->formType == 8)
            {
                uint32_t count = *arFunc.captures->count;
                Workshop::AggregateItemAndCount(*arFunc.captures->items, form, count > value ? count : value);
            }
        }
    }
}
}   // namespace f4m_140226f00

// 1.10.163: 0x140226fc0
namespace f4m_140226fc0 {
// Offers each pair of the given list to this object in order, until one is refused.


class Object;

struct Pair
{
    Object* object;
    uint32_t value;
};

// A BSTArray of pairs; a private stand-in until include/ has the BSTArray template.
struct PairArray
{
    bool empty() const { return items.size == 0; }
    Pair* begin() const { return empty() ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return empty() ? 0 : static_cast<Pair*>(allocator.data) + items.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

class Receiver
{
public:
    uint32_t FUN_140213ee0(Object* object, uint32_t value);  // takes one pair; 0 refuses it
    void FUN_140226fc0(const PairArray* pairs);
};

void Receiver::FUN_140226fc0(const PairArray* pairs)
{
    if (pairs)
    {
        for (const Pair& pair : *pairs)
        {
            if (!FUN_140213ee0(pair.object, pair.value))
                break;
        }
    }
}
}   // namespace f4m_140226fc0
