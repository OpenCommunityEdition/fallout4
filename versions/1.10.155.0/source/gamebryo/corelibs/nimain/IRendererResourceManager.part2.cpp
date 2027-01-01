#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141ba0740
// IRendererResourceManager::~IRendererResourceManager   irendererresourcemanager.cpp:19
namespace f4m_141ba0750 {
// The destructor of IRendererResourceManager: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IRendererResourceManager {
public:
    virtual ~IRendererResourceManager();
};

IRendererResourceManager::~IRendererResourceManager()
{
}
}   // namespace f4m_141ba0750

// @f4 0x141ba0750
// IRendererResourceManager::`scalar deleting destructor'
namespace f4m_141ba0760 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIRendererResourceManager@@)
class IRendererResourceManager {
public:
    virtual ~IRendererResourceManager() {}
};

// src: RTTI (slot 0 of IRendererResourceManager's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IRendererResourceManager* object, unsigned int flags)
{
    object->IRendererResourceManager::~IRendererResourceManager();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141ba0760
