// @f4 0x14148da10
// std::deque<Json::OurReader::ErrorInfo,std::allocator<Json::OurReader::ErrorInfo> >::_Growmap   deque:1802
#include "f4_common.h"
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
#include <deque>

void* op_new(size_t size);
void op_delete(void* memory);

struct DequeElement {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

inline void* operator new(size_t size)
{
    return op_new(size);
}

inline void operator delete(void* memory)
{
    op_delete(memory);
}

// src: string in the executable ("deque<T> too long")
template void std::deque<DequeElement>::_Growmap(size_t);
