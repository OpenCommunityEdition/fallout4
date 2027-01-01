#include "f4_common.h"


// @f4 0x141b2ebe0
// BSGamepadDevice::~BSGamepadDevice
namespace f4m_141b2ebf0 {
class BSInputDevice
{
public:
    BSInputDevice() {}
    virtual void unknown000();
    uint8_t unknown008[0x10];
    uint8_t unknown018;
    uint8_t unknown019[0x2f];
    uint8_t unknown048;
};

void BSInputDevice_ClearButtonMap(void* object);
void BSTScatterTableBase_dtor_2(void* object);
void BSTScatterTableBase_dtor(void* object);

void BSGamepadDevice_dtor(BSInputDevice* object)
{
    object->BSInputDevice::BSInputDevice();
    BSInputDevice_ClearButtonMap(object);
    BSTScatterTableBase_dtor_2(&object->unknown048);
    BSTScatterTableBase_dtor(&object->unknown018);
}
}   // namespace f4m_141b2ebf0

// @f4 0x141b2ec10
// BSInputDevice::~BSInputDevice   bsinputdevice.h:45
namespace f4m_141b2ec20 {
extern void* DAT_142e0db18[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_2(void* apThis);
void BSTScatterTableBase_dtor(void* apThis);

void BSInputDevice_dtor(void** apThis)
{
	*apThis = DAT_142e0db18;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_2(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b2ec20

// @f4 0x141b2ed10
// BSGamepadDevice::`scalar deleting destructor'
namespace f4m_141b2ed20 {
extern const unsigned char DAT_142e0db18[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct BSGamepadDevice;  // src: PDB 1.10.155

void BSInputDevice_ClearButtonMap(BSGamepadDevice* self);  // BSInputDevice::ClearButtonMap  // src: PDB 1.10.155
void BSTScatterTableBase_dtor_2(void* table);            // ~BSTScatterTableBase<BSFixedStringCS,unsigned int>  // src: PDB 1.10.155
void BSTScatterTableBase_dtor(void* table);            // ~BSTScatterTableBase<unsigned int,InputButton*>  // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);  // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* fence);            // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// Opaque storage for one of the scatter tables embedded in the device. // src: PDB 1.10.155
struct BSTScatterTableStorage
{
    char data[0x30];
};

// BSGamepadDevice from the PDB class layout. // src: PDB 1.10.155
struct BSGamepadDevice
{
    const unsigned char* vftable;         // +0x00
    char pad08[0x10];                     // +0x08
    BSTScatterTableStorage deviceButtons;     // +0x18
    BSTScatterTableStorage buttonNameIDMap;   // +0x48
};

// BSGamepadDevice::`scalar deleting destructor' (virtual slot 4)  // src: PDB 1.10.155
BSGamepadDevice* BSGamepadDevice_scalar_deleting_destructor(BSGamepadDevice* self, int flags)
{
    self->vftable = DAT_142e0db18;

    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_2(&self->buttonNameIDMap);
    BSTScatterTableBase_dtor(&self->deviceButtons);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_141b2ed20

// @f4 0x141b2ed90
// BSInputDevice::`scalar deleting destructor'
namespace f4m_141b2eda0 {
extern "C" {
    extern const void* DAT_142e0db18[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor_2(void* p);
    void BSTScatterTableBase_dtor(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* BSInputDevice_scalar_deleting_destructor(Obj* self, uint32_t flags) {
    self->vptr = DAT_142e0db18;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_2(&self->m48);
    BSTScatterTableBase_dtor(&self->m18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141b2eda0

// @f4 0x141b2efd0
// BSGamepadDevice::SetDeviceLight   bsgamepaddevice.h:79
namespace f4m_141b2efe0 {
class BSGamepadDevice;

void BSGamepadDevice_SetDeviceLight(BSGamepadDevice*)
{
}
}   // namespace f4m_141b2efe0
