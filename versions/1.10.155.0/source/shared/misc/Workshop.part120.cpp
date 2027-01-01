#include "f4_common.h"
#include <memory>

// @f4 0x14022d350
// std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_1   functional:515
namespace f4m_14022d360 {
struct MemoryManager
{
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c667c8;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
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

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Do_alloc(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_142c667c8;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_14022d360
