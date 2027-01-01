#include "f4_common.h"
#include <memory>

// @f4 0x14022ceb0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_a3113fde1043ec947d3abfa6f74f6964>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:22
namespace f4m_14022cec0 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Allocates raw storage for a number of elements.
Element* std_Allocate(size_t count)
{
    std::allocator<Element> allocator;
    return allocator.allocate(count);
}
}   // namespace f4m_14022cec0
