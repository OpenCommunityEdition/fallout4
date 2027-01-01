#include "f4_common.h"
#include "MemoryManager.h"
#include <memory>

// @f4 0x14021e360
// std::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridAdjacencyMapNode &)>::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridAdjacencyMapNode &)><<lambda_1e2e2f3207944a   functional:673
namespace f4m_14021e370 {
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

// Stores a heap copy of a three-pointer closure in a callback wrapper and returns the wrapper.
Callback* std_function_ctor(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_142c667c8;
    object->closure = closure;
    callback->implementation = object;
    return callback;
}
}   // namespace f4m_14021e370
