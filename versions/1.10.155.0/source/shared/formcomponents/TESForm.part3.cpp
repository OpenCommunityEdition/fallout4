#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140154ff0
// BGSTypedFormValuePair::SetFormValue   tesform.cpp:6569
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140155000 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(T1 aFirst, unsigned int aSecond) : first(aFirst)
    {
        second.i = aSecond;
    }

    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    T* begin()
    {
        return !size ? 0 : static_cast<T*>(this->data);
    }

    T* end()
    {
        return !size ? 0 : static_cast<T*>(this->data) + size;
    }

    T* AddUninitializedSlot()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, this->capacity, static_cast<uint32_t>(sizeof(T)));
        if (idx != static_cast<uint32_t>(-1)) {
            return static_cast<T*>(this->data) + idx;
        }
        return 0;
    }
};

namespace BGSTypedFormValuePair {

union SharedVal {
    unsigned int i;
    float f;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair, BSTArrayHeapAllocator> PairArray;

static inline Pair* FindPair(PairArray* apPairs, const TESForm* apForm)
{
    Pair* found = 0;
    if (apPairs) {
        Pair* it = apPairs->begin();
        Pair* end = apPairs->end();
        for (; it != end; ++it) {
            if (it->first == apForm) {
                found = it;
                break;
            }
        }
    }
    return found;
}

// src: PC_PDB_2019 0x140155000
void SetFormValue(PairArray*& arpPairs, const TESForm* apForm, unsigned int auiValue)
{
    Pair* found = FindPair(arpPairs, apForm);
    if (found) {
        found->second.i = auiValue;
        return;
    }

    if (!arpPairs) {
        arpPairs = new PairArray();
    }

    Pair* slot = arpPairs->AddUninitializedSlot();
    if (slot) {
        new (slot) Pair(const_cast<TESForm*>(apForm), auiValue);
    }
}

} // namespace BGSTypedFormValuePair
}   // namespace f4m_140155000
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
