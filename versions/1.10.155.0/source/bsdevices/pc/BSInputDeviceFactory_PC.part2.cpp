#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b2f5d0
// BSInputDeviceFactory::CreateInputDevice   bsinputdevicefactory_pc.cpp:21
namespace f4m_141b2f5e0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern __declspec(thread) int32_t etMemContextS;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
void* BSPCVirtualKeyboardDevice_ctor(void* device);
void* BSPCGamepadDeviceHandler_ctor(void* device);
void* BSMouseDevice_ctor(void* device);
void* BSKeyboardDevice_ctor(void* device);

extern "C" { extern void* DAT_142e0dd68[]; extern void* DAT_142e0dd30[]; }

struct InputDevice_141b2f5e0
{
    void* vtable;                     
};

struct AllocationContextScope_141b2f5e0
{
    int32_t previous;                 

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

static inline void EnsureInitState_141b2f5e0()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
}

void* BSInputDeviceFactory_CreateInputDevice(uint32_t type)
{
    AllocationContextScope_141b2f5e0 scope;
    void* result = 0;
    scope.Enter(0x56);

    switch (type)
    {
    case 4:
        EnsureInitState_141b2f5e0();
        {
            void* device = MemoryManager_Allocate(&DAT_1438cc980, 0x70, 0, false);
            if (device)
                result = BSPCVirtualKeyboardDevice_ctor(device);
        }
        break;

    case 2:
        EnsureInitState_141b2f5e0();
        {
            void* device = MemoryManager_Allocate(&DAT_1438cc980, 0xb8, 0, false);
            if (device)
                result = BSPCGamepadDeviceHandler_ctor(device);
        }
        break;

    case 1:
        EnsureInitState_141b2f5e0();
        {
            void* device = MemoryManager_Allocate(&DAT_1438cc980, 0x88, 0, false);
            if (device)
            {
                BSMouseDevice_ctor(device);
                void* vtable = DAT_142e0dd68;
                static_cast<InputDevice_141b2f5e0*>(device)->vtable = vtable;
                result = device;
            }
        }
        break;

    case 0:
        EnsureInitState_141b2f5e0();
        {
            void* device = MemoryManager_Allocate(&DAT_1438cc980, 0x270, 0, false);
            if (device)
            {
                BSKeyboardDevice_ctor(device);
                void* vtable = DAT_142e0dd30;
                static_cast<InputDevice_141b2f5e0*>(device)->vtable = vtable;
                result = device;
            }
        }
        break;
    }

    scope.Leave();
    return result;
}
}   // namespace f4m_141b2f5e0

// @f4 0x141b2f780
// BSPCKeyboardDevice::BSPCKeyboardDevice
namespace f4m_141b2f790 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BSKeyboardDevice_ctor(ConstructedObject* object);

extern const char DAT_142e0dd30;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSPCKeyboardDevice_ctor(ConstructedObject* object)
{
    BSKeyboardDevice_ctor(object);
    object->vtable = &DAT_142e0dd30;
    return object;
}
}   // namespace f4m_141b2f790

// @f4 0x141b2f7b0
// BSPCMouseDevice::BSPCMouseDevice
namespace f4m_141b2f7c0 {
class BSInputDevice;

void BSMouseDevice_ctor(BSInputDevice* device) throw();

// Base of every input device; its constructor sets up the shared device state.  src: RTTI
class __declspec(novtable) BSInputDevice
{
public:
    BSInputDevice() { BSMouseDevice_ctor(this); }

    virtual ~BSInputDevice();
};

// The PC mouse.  src: RTTI
class BSPCMouseDevice : public BSInputDevice
{
public:
    BSPCMouseDevice* BSPCMouseDevice_ctor();

    virtual ~BSPCMouseDevice();
};

// Constructor: builds the device base, then becomes a mouse device.
BSPCMouseDevice* BSPCMouseDevice::BSPCMouseDevice_ctor()
{
    this->BSPCMouseDevice::BSPCMouseDevice();
    return this;
}
}   // namespace f4m_141b2f7c0

// @f4 0x141b2f7e0
// BSKeyboardDevice::~BSKeyboardDevice
namespace f4m_141b2f7f0 {
extern void* DAT_142e0db18[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor(void* apThis);
void BSTScatterTableBase_dtor_2(void* apThis);

void BSKeyboardDevice_dtor(void** apThis)
{
	*apThis = DAT_142e0db18;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_2(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b2f7f0

// @f4 0x141b2f810
// BSMouseDevice::~BSMouseDevice
namespace f4m_141b2f820 {
extern void* DAT_142e0db18[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor(void* apThis);
void BSTScatterTableBase_dtor_2(void* apThis);

void BSMouseDevice_dtor(void** apThis)
{
	*apThis = DAT_142e0db18;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_2(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b2f820

// @f4 0x141b2f840
// BSPCKeyboardDevice::~BSPCKeyboardDevice
namespace f4m_141b2f850 {
extern void* DAT_142e0db18[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor(void* apThis);
void BSTScatterTableBase_dtor_2(void* apThis);

void BSPCKeyboardDevice_dtor(void** apThis)
{
	*apThis = DAT_142e0db18;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_2(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b2f850

// @f4 0x141b2f870
// BSPCMouseDevice::~BSPCMouseDevice
namespace f4m_141b2f880 {
extern void* DAT_142e0db18[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor(void* apThis);
void BSTScatterTableBase_dtor_2(void* apThis);

void BSPCMouseDevice_dtor(void** apThis)
{
	*apThis = DAT_142e0db18;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_2(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b2f880

// @f4 0x141b2f8a0
// BSPCKeyboardDevice::`scalar deleting destructor'
namespace f4m_141b2f8b0 {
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

Obj* BSPCKeyboardDevice_scalar_deleting_destructor(Obj* self, uint32_t flags) {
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
}   // namespace f4m_141b2f8b0

// @f4 0x141b2f920
// BSPCMouseDevice::`scalar deleting destructor'
namespace f4m_141b2f930 {
struct MemoryManager;

struct InputBindingTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    void* chainEnd;
    void* allocator;
    void* entries;
    size_t allocationSize;
};

struct BSInputDevice
{
    const void* dispatch;
    uint32_t deviceType;
    uint32_t deviceIndex;
    const char* deviceName;
    InputBindingTable bindings;
    InputBindingTable namedBindings;
};

extern const void* DAT_142e0db18[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSInputDevice_ClearButtonMap(BSInputDevice* device);
void BSTScatterTableBase_dtor(InputBindingTable* table);
void BSTScatterTableBase_dtor_2(InputBindingTable* table);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSInputDevice* BSPCMouseDevice_scalar_deleting_destructor(BSInputDevice* device, uint32_t flags)
{
    device->dispatch = DAT_142e0db18;
    BSInputDevice_ClearButtonMap(device);
    BSTScatterTableBase_dtor(&device->namedBindings);
    BSTScatterTableBase_dtor_2(&device->bindings);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, device, false);
    }
    return device;
}
}   // namespace f4m_141b2f930
