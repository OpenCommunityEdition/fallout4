#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>


// 1.10.163: 0x141321710
namespace f4m_141321710 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct SimpleValue_141321710 { uint64_t a; uint64_t b; uint64_t c; };

// the lambda declared in BGSGameScriptObjectBindPolicy.cpp; its operator() is FUN_141320500
struct Functor_141321710
{
    BSContainer::ForEachResult FUN_141320500(SimpleValue_141321710& value) const;
};

struct BSScrapArrayAllocator_141321710
{
    void* allocator;                 // 0x00
    SimpleValue_141321710* data;     // 0x08
    uint32_t capacity;               // 0x10
};

struct Array_141321710 : BSScrapArrayAllocator_141321710, BSTArrayBase
{
    SimpleValue_141321710* begin() { return size == 0 ? 0 : data; }
    SimpleValue_141321710* end() { return size == 0 ? 0 : data + size; }
    BSContainer::ForEachResult ForEach(const Functor_141321710& functor);
};

// src: PC_PDB_2019 0x141321710
BSContainer::ForEachResult Array_141321710::ForEach(const Functor_141321710& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SimpleValue_141321710* it = begin(), *last = end(); it != last; ++it)
    {
        result = functor.FUN_141320500(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_141321710

// 1.10.163: 0x141321790
namespace f4m_141321790 {
struct Elem_141321790
{
    char pad00[8];
    uint64_t key;               // 0x08
    char pad10[8];
};

struct Pad_141321790
{
    uint64_t value;
};

struct SmallArray_141321790
{
    uint32_t size;              // 0x00
    char pad04[4];
    Elem_141321790* external;   // 0x08 (inline storage starts here when size <= 1)

    Elem_141321790* data() { return size > 1 ? external : (Elem_141321790*)&external; }

    int FUN_141321790(void* visitor);
};

struct Visitor_141321790
{
    bool* out;                  // 0x00
    void* key;                  // 0x08
};

uint64_t* FUN_1426ff5d0(void* p) throw();

int SmallArray_141321790::FUN_141321790(void* visitorPtr)
{
    Visitor_141321790* visitor = (Visitor_141321790*)visitorPtr;
    Elem_141321790* base = data();
    int result = 1;
    for (uint32_t i = 0; i < size && result == 1; ++i)
    {
        uint64_t* wanted = FUN_1426ff5d0(visitor->key);
        uint64_t* actual = FUN_1426ff5d0(&base[i].key);
        *visitor->out = *actual == *wanted;
        result = *visitor->out == 0;
    }
    return result;
}
}   // namespace f4m_141321790
