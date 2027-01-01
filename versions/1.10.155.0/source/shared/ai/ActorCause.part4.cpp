#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x140699cb0
// ActorCause::DecRefCount   actorcause.cpp:135
namespace f4m_140699cc0 {
extern "C" void ActorCause_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140699cc0 {
    uint8_t unk00[0x14];
    volatile long refCount;
};

extern "C" void ActorCause_DecRefCount(Cls_140699cc0* self)
{
    if (_InterlockedDecrement(&self->refCount) == 0 && self != nullptr) {
        ActorCause_dtor(self);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_140699cc0

// @f4 0x14069aab0
// ActorCause::`scalar deleting destructor'
namespace f4m_14069aac0 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

void ActorCause_dtor(void* self);
void MemoryManager_UpdateInitState(void* lock, void* state);
void MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);

// Notifies the object, then optionally registers it with the guarded pool;
// hands back the same pointer.
void* ActorCause_scalar_deleting_destructor(void* self, unsigned int flags)
{
    ActorCause_dtor(self);

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_14069aac0
