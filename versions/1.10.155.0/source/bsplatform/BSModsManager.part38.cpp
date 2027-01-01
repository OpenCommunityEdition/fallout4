#include "f4_common.h"
#include <algorithm>
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x14258a7b0
// std::_Uninit_move<char *,char *,bnet::_impl::StdAllocator<char>,char>   xmemory:448
namespace f4m_14258a7c0 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_14258a7c0(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14258a7c0
