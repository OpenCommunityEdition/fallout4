#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410c6360
// CombatBehaviorAcquireResource::~CombatBehaviorAcquireResource   combatbehaviorresource.cpp:260
namespace f4m_1410c6370 {
// CombatBehaviorAcquireResource_dtor: releases the two references held by the owner and reports
// one of them to the global tracking state.  // src: reasoned name

extern "C" void CombatBehaviorThread_dtor(void* handle);
extern "C" void MemoryManager_UpdateInitState(uint8_t* tracking, int* state);
extern "C" void MemoryManager_Deallocate(uint8_t* tracking, void* handle, int flags);

extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

struct TrackedHandle {
    virtual void destroy();
    virtual void release();
    volatile long refCount;
};

struct Owner {
    TrackedHandle* resource;
    uint64_t reserved;
    void* handle;
};

void CombatBehaviorAcquireResource_dtor(Owner* self)
{
    char dummy[8];
    char* pd = dummy;
    (void)pd;
    void* handle = self->handle;
    if (handle) {
        CombatBehaviorThread_dtor(handle);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, handle, 0);
    }
    TrackedHandle* resource = self->resource;
    if (resource) {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            resource->release();
    }
}
}   // namespace f4m_1410c6370
