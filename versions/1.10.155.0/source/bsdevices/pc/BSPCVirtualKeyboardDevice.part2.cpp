#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

// @f4 0x141b319b0
// BSPCVirtualKeyboardDevice::~BSPCVirtualKeyboardDevice   bspcvirtualkeyboarddevice.cpp:12
namespace f4m_141b319c0 {
extern void* DAT_142e0db18[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor(void* apThis);
void BSTScatterTableBase_dtor_2(void* apThis);

void BSPCVirtualKeyboardDevice_dtor(void** apThis)
{
	*apThis = DAT_142e0db18;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_2(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b319c0

// @f4 0x141b31a60
// BSVirtualKeyboardDevice::~BSVirtualKeyboardDevice
namespace f4m_141b31a70 {
struct Member_141b31a70
{
    void BSTScatterTableBase_dtor(); // destructor of the member at 0x48
    void BSTScatterTableBase_dtor_2(); // destructor of the member at 0x18

    uint8_t unk00[0x30];
};

// src: RTTI
class BSInputDevice
{
public:
    BSInputDevice() {}
    virtual ~BSInputDevice() {}

    void BSVirtualKeyboardDevice_dtor();
    void BSInputDevice_ClearButtonMap(); // releases the device's bindings

    uint8_t          unk08[0x10];
    Member_141b31a70 first;  // 0x18
    Member_141b31a70 second; // 0x48
};

// Destructor.
void BSInputDevice::BSVirtualKeyboardDevice_dtor()
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->BSInputDevice::BSInputDevice();
    BSInputDevice_ClearButtonMap();
    second.BSTScatterTableBase_dtor();
    first.BSTScatterTableBase_dtor_2();
}
}   // namespace f4m_141b31a70

// @f4 0x141b31a90
// BSPCVirtualKeyboardDevice::`scalar deleting destructor'
namespace f4m_141b31aa0 {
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

Obj* BSPCVirtualKeyboardDevice_scalar_deleting_destructor(Obj* self, uint32_t flags) {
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
}   // namespace f4m_141b31aa0
