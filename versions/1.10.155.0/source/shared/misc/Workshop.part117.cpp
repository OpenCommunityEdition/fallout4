#include "f4_common.h"
#include <memory>

// @f4 0x14021e480
// std::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridConnection const &)>::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridConnection const &)><<lambda_929d9fe29ecc0b   functional:673
namespace f4m_14021e490 {
struct MemoryManager
{
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c66988;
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
    object->vtable = &DAT_142c66988;
    object->closure = closure;
    callback->implementation = object;
    return callback;
}
}   // namespace f4m_14021e490
