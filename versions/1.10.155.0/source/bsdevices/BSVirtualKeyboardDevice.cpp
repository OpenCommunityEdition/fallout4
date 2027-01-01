#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b32450
// BSVirtualKeyboardDevice::BSVirtualKeyboardDevice   bsvirtualkeyboarddevice.cpp:14
namespace f4m_141b32460 {
struct DispatchObject141b32460 { const void* dispatch; };
extern const char DAT_142e0e7b8[];
void BSKeyboardDevice_ctor(DispatchObject141b32460* self);

DispatchObject141b32460* BSVirtualKeyboardDevice_ctor(DispatchObject141b32460* self)
{
    BSKeyboardDevice_ctor(self);
    self->dispatch = DAT_142e0e7b8;
    return self;
}
}   // namespace f4m_141b32460

// @f4 0x141b32480
// BSVirtualKeyboardDevice::`scalar deleting destructor'
namespace f4m_141b32490 {
extern "C" {
    extern const void* DAT_142e0db18[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor(void* p);
    void BSTScatterTableBase_dtor_2(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* BSVirtualKeyboardDevice_scalar_deleting_destructor(Obj* self, uint32_t flags) {
    self->vptr = DAT_142e0db18;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor(&self->m48);
    BSTScatterTableBase_dtor_2(&self->m18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141b32490
