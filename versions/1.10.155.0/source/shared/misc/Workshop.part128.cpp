#include "f4_common.h"
#include <memory>

// @f4 0x14022dea0
// std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>   functional:515
namespace f4m_14022deb0 {
struct MemoryManager
{
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c66788;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
    void* fourth;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a four-pointer closure in a callback wrapper.
void std_Func_class_Reset_alloc(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_142c66788;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_14022deb0
