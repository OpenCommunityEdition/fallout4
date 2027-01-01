#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x141b2bd00
// BSInputDeviceManager::BSInputDeviceManager   bsinputdevicemanager.cpp:41
namespace f4m_141b2bd10 {
struct Dev_141b2bd10 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual bool Check();
};
#pragma pack(push,1)
struct Obj_141b2bd10 {
    char pad0[8];
    uint64_t f8, f10;
    Dev_141b2bd10* dev;
    uint64_t f20, f28;
    char pad30[3];
    uint8_t b33;
    uint8_t b34;
    uint8_t b35;
};
#pragma pack(pop)
struct Flags_141b2bd10 {
    char pad[0x141];
    uint8_t flag;
};

extern Obj_141b2bd10* DAT_145a5f668;
extern void* DAT_145a5fa60;
extern char DAT_145b5be80;
extern Flags_141b2bd10* DAT_1459da210;
void* BSInputEventQueue_ctor(void* p);
void BSInputDeviceManager_CreateInputDevices(Obj_141b2bd10* self);

Obj_141b2bd10* BSInputDeviceManager_ctor(Obj_141b2bd10* self) {
    DAT_145a5f668 = self;
    self->b33 = 1;
    self->b34 = 0;
    self->b35 = 1;
    if (!DAT_145a5fa60)
        DAT_145a5fa60 = BSInputEventQueue_ctor(&DAT_145b5be80);
    self->f8 = 0;
    self->f10 = 0;
    self->dev = 0;
    self->f20 = 0;
    self->f28 = 0;
    BSInputDeviceManager_CreateInputDevices(self);
    if (self->dev && self->dev->Check())
        DAT_1459da210->flag = 1;
    else
        DAT_1459da210->flag = 0;
    return self;
}
}   // namespace f4m_141b2bd10

// @f4 0x141b2bda0
// BSInputDeviceManager::~BSInputDeviceManager   bsinputdevicemanager.cpp:50
namespace f4m_141b2bdb0 {
extern "C" void BSInputEventQueue_dtor(void* ptr);
extern "C" void* DAT_145a5fa60;
extern "C" void* DAT_145a5f668;

struct Cls_141b2bdb0 {
    uint8_t unk00[8];
    void* slots[5];
};

extern "C" void BSInputDeviceManager_dtor(Cls_141b2bdb0* self)
{
    void* p = DAT_145a5fa60;
    if (p != nullptr) {
        BSInputEventQueue_dtor(p);
        DAT_145a5fa60 = nullptr;
    }
    void** slot = &self->slots[0];
    uint64_t count = 5;
    do {
        void* obj = *slot;
        if (obj != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtbl[2])(obj);
            void* obj2 = *slot;
            if (obj2 != nullptr) {
                void** vtbl2 = *reinterpret_cast<void***>(obj2);
                reinterpret_cast<void(*)(void*, int)>(vtbl2[4])(obj2, 1);
            }
            *slot = nullptr;
        }
        ++slot;
    } while (--count);
    DAT_145a5f668 = nullptr;
}
}   // namespace f4m_141b2bdb0

// @f4 0x141b2be20
// BSInputDeviceManager::PollInputDevices   bsinputdevicemanager.cpp:79
namespace f4m_141b2be30 {
// src: RTTI
class BSInputDevice
{
public:
    virtual ~BSInputDevice();
    virtual void Poll(float timeDelta); // slot 1
};

void Rumble_Update(float timeDelta); // polls the remaining input sources

// src: RTTI
class BSInputDeviceManager
{
public:
    void BSInputDeviceManager_PollInputDevices(float timeDelta);

    uint64_t       unk00;
    BSInputDevice* devices[5]; // 0x08
    uint8_t        unk30[5];
    bool           enabled;    // 0x35
};

// Polls every device, then the other input sources, while enabled.
void BSInputDeviceManager::BSInputDeviceManager_PollInputDevices(float timeDelta)
{
    if (enabled)
    {
        for (int i = 0; i < 5; ++i)
        {
            if (devices[i])
            {
                devices[i]->Poll(timeDelta);
            }
        }
        Rumble_Update(timeDelta);
    }
}
}   // namespace f4m_141b2be30

// @f4 0x141b2be90
// BSInputDeviceManager::GetButtonNameFromID   bsinputdevicemanager.cpp:114
namespace f4m_141b2bea0 {
extern "C" bool BSInputDevice_GetButtonNameFromID(void* self, uint32_t index, void* arg);

extern "C" bool BSInputDeviceManager_GetButtonNameFromID(void* self, int32_t index, uint32_t arg, void* ptr)
{
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + (static_cast<int64_t>(index) * 8) + 8);
    if (entry != nullptr) {
        if (BSInputDevice_GetButtonNameFromID(entry, arg, ptr)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141b2bea0

// @f4 0x141b2bed0
// BSInputDeviceManager::GetButtonIDFromName   bsinputdevicemanager.cpp:123
namespace f4m_141b2bee0 {
int BSInputDevice_GetButtonIDFromName(void* slot, void* value);

// src: reasoned layout: slots from +8
struct Table_141b2bee0 {
    void* unk00;     // 00
    void* slots[1];  // 08
};

// src: reasoned; BSInputDevice_GetButtonIDFromName on slot i with the value, or -1 for an empty slot. Name unknown.
int BSInputDeviceManager_GetButtonIDFromName(const Table_141b2bee0* table, int i, void* value)
{
    void* slot = table->slots[i];
    if (slot) {
        return BSInputDevice_GetButtonIDFromName(slot, value);
    }
    return -1;
}
}   // namespace f4m_141b2bee0

// @f4 0x141b2bef0
// BSInputDeviceManager::GetKeyCodeFromID   bsinputdevicemanager.cpp:133
namespace f4m_141b2bf00 {
extern "C" bool BSInputDevice_GetKeyCodeFromID(void* self, uint32_t index, void* arg);

extern "C" bool BSInputDeviceManager_GetKeyCodeFromID(void* self, int32_t index, uint32_t arg, void* ptr)
{
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + (static_cast<int64_t>(index) * 8) + 8);
    if (entry != nullptr) {
        if (BSInputDevice_GetKeyCodeFromID(entry, arg, ptr)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141b2bf00

// @f4 0x141b2bf30
// BSInputDeviceManager::QUsingGamepad   bsinputdevicemanager.cpp:139
namespace f4m_141b2bf40 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    bool BSInputDeviceManager_QUsingGamepad() const;
};

// True when there is a part and it says yes.
bool Owner::BSInputDeviceManager_QUsingGamepad() const
{
    return part && part->Check();
}
}   // namespace f4m_141b2bf40

// @f4 0x141b2bf60
// BSInputDeviceManager::IsGamepadConnected   bsinputdevicemanager.cpp:155
namespace f4m_141b2bf70 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    bool BSInputDeviceManager_IsGamepadConnected() const;
};

// True when there is a part and it says yes.
bool Owner::BSInputDeviceManager_IsGamepadConnected() const
{
    return part && part->Check();
}
}   // namespace f4m_141b2bf70

// @f4 0x141b2bf90
// BSInputDeviceManager::IsDebugGamepadConnected   bsinputdevicemanager.cpp:162
namespace f4m_141b2bfa0 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    bool BSInputDeviceManager_IsDebugGamepadConnected() const;
};

// True when there is a part and it says yes.
bool Owner::BSInputDeviceManager_IsDebugGamepadConnected() const
{
    return part && part->Check();
}
}   // namespace f4m_141b2bfa0

// @f4 0x141b2bfc0
// BSInputDeviceManager::QGamepad   bsinputdevicemanager.cpp:147
namespace f4m_141b2bfd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BSInputDeviceManager_QGamepad(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_141b2bfd0

// @f4 0x141b2bfd0
// BSInputDeviceManager::QDebugGamepad   bsinputdevicemanager.cpp:148
namespace f4m_141b2bfe0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BSInputDeviceManager_QDebugGamepad(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_141b2bfe0

// @f4 0x141b2bfe0
// BSInputDeviceManager::QKeyboard   bsinputdevicemanager.cpp:150
namespace f4m_141b2bff0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSInputDeviceManager_QKeyboard(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141b2bff0

// @f4 0x141b2bff0
// BSInputDeviceManager::QVkeyboard   bsinputdevicemanager.cpp:151
namespace f4m_141b2c000 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BSInputDeviceManager_QVkeyboard(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_141b2c000

// @f4 0x141b2c000
// BSInputDeviceManager::QMouse   bsinputdevicemanager.cpp:149
namespace f4m_141b2c010 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BSInputDeviceManager_QMouse(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141b2c010

// @f4 0x141b2c010
// BSInputDeviceManager::ClearInputState   bsinputdevicemanager.cpp:169
namespace f4m_141b2c020 {
class Device_141b2c020 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
};

struct Manager_141b2c020 {
    void* vtable;                    // 00
    Device_141b2c020* devices[5];    // 08
};

// src: reasoned; runs slot 5 on each of the five devices that exist. Name unknown.
void BSInputDeviceManager_ClearInputState(Manager_141b2c020* manager)
{
    for (int i = 0; i < 5; ++i) {
        Device_141b2c020* device = manager->devices[i];
        if (device) {
            device->Slot05();
        }
    }
}
}   // namespace f4m_141b2c020

// @f4 0x141b2c050
// BSInputDeviceManager::ProcessGamepadEnabledChange   bsinputdevicemanager.cpp:180
namespace f4m_141b2c060 {
extern unsigned char DAT_143846340;

// src: reasoned layout: a pending byte at +0x33 and its flag at +0x34
struct Object_141b2c060 {
    char unk00[0x33];
    unsigned char value;  // 33
    bool pending;         // 34
};

// src: reasoned; publishes the pending byte to the global once. Name unknown.
void BSInputDeviceManager_ProcessGamepadEnabledChange(Object_141b2c060* object)
{
    if (object->pending) {
        DAT_143846340 = object->value;
        object->pending = false;
    }
}
}   // namespace f4m_141b2c060

// @f4 0x141b2c070
// BSInputDeviceManager::SetInputDeviceLightState   bsinputdevicemanager.cpp:194
namespace f4m_141b2c080 {
extern uint32_t DAT_143846370;
extern uint32_t DAT_143846388;
extern uint32_t DAT_1438463a0;
extern uint32_t DAT_1438463b8;
extern uint32_t DAT_1438463d0;
extern uint32_t DAT_1438463e8;
extern uint32_t DAT_143846400;
extern uint32_t DAT_143846418;
extern uint32_t DAT_143846430;

struct ConfigTriple_141b2c080 {
    uint32_t first;                      
    uint32_t second;                     
    uint32_t third;                      
};

struct Interface_141b2c080 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48(ConfigTriple_141b2c080* value) = 0;
    virtual void unk50() = 0;
};

struct Owner_141b2c080 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    Interface_141b2c080* iface;          
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint8_t flags[3];                    
};

void BSInputDeviceManager_SetInputDeviceLightState(Owner_141b2c080* self, int index, bool value)
{
    if (self->iface == 0)
        return;

    if (!self->iface->unk18())
        return;

    self->flags[index] = value;

    int count = 0;
    for (int i = 0; i < 3; ++i) {
        if (self->flags[i] != 0) {
            ConfigTriple_141b2c080 config = {};
            switch (count) {
            case 0:
                config.first = DAT_143846370;
                config.second = DAT_143846388;
                config.third = DAT_1438463a0;
                break;
            case 1:
                config.first = DAT_1438463b8;
                config.second = DAT_1438463d0;
                config.third = DAT_1438463e8;
                break;
            case 2:
                config.first = DAT_143846400;
                config.second = DAT_143846418;
                config.third = DAT_143846430;
                break;
            }
            self->iface->unk48(&config);
            return;
        }
        ++count;
    }

    return self->iface->unk50();
}
}   // namespace f4m_141b2c080

// @f4 0x141b2c170
// BSInputDeviceManager::CreateInputDevices   bsinputdevicemanager.cpp:57
namespace f4m_141b2c180 {
uint64_t BSInputDeviceFactory_CreateInputDevice(uint32_t);
class DispatchInterface141b2c180_76 {
public:

    virtual uint64_t Invoke() = 0;
};

void BSInputDeviceManager_CreateInputDevices(uint64_t arg1)
{
    const uint64_t callResult151 = BSInputDeviceFactory_CreateInputDevice(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult151;
    const uint64_t callResult291 = BSInputDeviceFactory_CreateInputDevice(4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = callResult291;
    const uint64_t callResult431 = BSInputDeviceFactory_CreateInputDevice(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult431;
    const uint64_t callResult571 = BSInputDeviceFactory_CreateInputDevice(2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult571;
    const uint64_t callResult711 = BSInputDeviceFactory_CreateInputDevice(2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = callResult711;
    uint64_t loopValue1 = callResult711;
    uint64_t loopValue2 = static_cast<uint64_t>(0);
    for (;;) {
        const uint64_t value821 = *reinterpret_cast<const uint64_t*>(arg1 + (loopValue2 * 8) + 0x8);
        if (!(value821 == 0)) {
            if (!(loopValue2 != 3)) {
                const uint64_t value961 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
                loopValue1 = value961;
                *reinterpret_cast<uint32_t*>(loopValue1 + 0xa8) = 1;
            }
            const uint64_t value1101 = *reinterpret_cast<const uint64_t*>(arg1 + (loopValue2 * 8) + 0x8);
            const uint64_t value1151 = *reinterpret_cast<const uint64_t*>(value1101);
            loopValue1 = value1151;
            const uint64_t callResult1181 = reinterpret_cast<DispatchInterface141b2c180_76*>(value1101)->Invoke();
            loopValue1 = callResult1181;
        }
        loopValue2 = (loopValue2 + 1);
        if (!(static_cast<int64_t>(loopValue2) < static_cast<int64_t>(5))) {
            break;
        }
    }
}
}   // namespace f4m_141b2c180

// @f4 0x141b2c210
// BSInputDeviceManager::DestroyInputDevices   bsinputdevicemanager.cpp:96
namespace f4m_141b2c220 {
struct Cls_141b2c220 {
    uint8_t unk00[8];
    void* slots[5];
};

extern "C" void BSInputDeviceManager_DestroyInputDevices(Cls_141b2c220* self)
{
    void** slot = &self->slots[0];
    uint64_t count = 5;
    do {
        void* obj = *slot;
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[2])(obj);
            obj = *slot;
            if (obj != nullptr) {
                vtable = *reinterpret_cast<void***>(obj);
                reinterpret_cast<void(*)(void*, int)>(vtable[4])(obj, 1);
            }
            *slot = nullptr;
        }
        ++slot;
    } while (--count);
}
}   // namespace f4m_141b2c220

// @f4 0x141b2c840
// CursorMoveEvent::CursorMoveEvent   bsinputevent.h:171
namespace f4m_141b2c850 {
extern void* DAT_142e0d7e0[]; // ??_7CursorMoveEvent@@6B@

void IDEvent_ctor(void* event); // base constructor

// A pointer-sized handle, cleared by value-initialisation.
struct Handle_141b2c850
{
    void* value;
};

// src: RTTI
class CursorMoveEvent
{
public:
    CursorMoveEvent* CursorMoveEvent_ctor(); // constructor

    void**   vtable; // 0x00
    uint32_t unk08;  // 0x08
    uint32_t unk0C;
    uint32_t unk10;  // 0x10
    uint8_t  unk14[0x1c];
    uint32_t unk30;  // 0x30
    uint32_t unk34;
    Handle_141b2c850 unk38; // 0x38
};

CursorMoveEvent* CursorMoveEvent::CursorMoveEvent_ctor()
{
    IDEvent_ctor(this);
    vtable = DAT_142e0d7e0;
    unk08 = 1;
    unk38 = Handle_141b2c850();
    unk10 = 2;
    unk30 = 0xa00;
    return this;
}
}   // namespace f4m_141b2c850

// @f4 0x141b2c8c0
// KinectEvent::KinectEvent   bsinputevent.h:243
namespace f4m_141b2c8d0 {
struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	char pad14[0x24];
	Member38 k38;
};
void IDEvent_ctor(Object* apThis);
extern void* DAT_142e0d860[];
void BSFixedString_ctor(void* apThis);

Object* KinectEvent_ctor(Object* apThis)
{
	IDEvent_ctor(apThis);
	apThis->pVtable = DAT_142e0d860;
	BSFixedString_ctor(&apThis->k38);
	apThis->u8 = 3;
	apThis->u10 = 6;
	return apThis;
}
}   // namespace f4m_141b2c8d0

// @f4 0x141b2c900
// MouseMoveEvent::MouseMoveEvent   bsinputevent.h:155
namespace f4m_141b2c910 {
extern void* DAT_142e0d7c0[]; // ??_7MouseMoveEvent@@6B@

void IDEvent_ctor(void* event); // base constructor

// A pointer-sized handle, cleared by value-initialisation.
struct Handle_141b2c910
{
    void* value;
};

// src: RTTI
class MouseMoveEvent
{
public:
    MouseMoveEvent* MouseMoveEvent_ctor(); // constructor

    void**   vtable; // 0x00
    uint32_t unk08;  // 0x08
    uint32_t unk0C;
    uint32_t unk10;  // 0x10
    uint8_t  unk14[0x1c];
    uint32_t unk30;  // 0x30
    uint32_t unk34;
    Handle_141b2c910 unk38; // 0x38
};

MouseMoveEvent* MouseMoveEvent::MouseMoveEvent_ctor()
{
    IDEvent_ctor(this);
    vtable = DAT_142e0d7c0;
    unk08 = 1;
    unk38 = Handle_141b2c910();
    unk10 = 1;
    unk30 = 0xa00;
    return this;
}
}   // namespace f4m_141b2c910

// @f4 0x141b2c940
// ThumbstickEvent::ThumbstickEvent   bsinputevent.h:197
namespace f4m_141b2c950 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	char pad14[0x24];
	unsigned __int64 u38;
	unsigned __int64 u40;
};
extern void* DAT_142e0d800[];
void IDEvent_ctor(Object* apThis);

Object* ThumbstickEvent_ctor(Object* apThis)
{
	IDEvent_ctor(apThis);
	apThis->pVtable = DAT_142e0d800;
	apThis->u8 = 2;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u10 = 4;
	return apThis;
}
}   // namespace f4m_141b2c950

// @f4 0x141b2c9e0
// BSInputEventQueue::~BSInputEventQueue
namespace f4m_141b2c9f0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_142d1e1f8;
extern "C" void* DAT_145a5fa60;

struct Cls_141b2c9f0 {
    uint8_t unk00[0x788];
};

extern "C" void BSInputEventQueue_dtor(Cls_141b2c9f0* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void* vft = &DAT_142d1e1f8;

    uint8_t* rbx = base + 0xf00;
    int esi = 2;
    do {
        rbx -= 0x40;
        BSFixedString_dtor(rbx + 0x10);
        BSFixedString_dtor(rbx);
        --esi;
        *reinterpret_cast<void**>(rbx - 0x28) = vft;
    } while (esi >= 0);

    uint8_t* rax = base + 0xe18;
    int ecx = 2;
    do {
        --ecx;
        rax -= 0x30;
        *reinterpret_cast<void**>(rax) = vft;
    } while (ecx >= 0);

    rbx = base + 0xd88;
    esi = 5;
    do {
        rbx -= 0x48;
        BSFixedString_dtor(rbx + 0x28);
        --esi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (esi >= 0);

    rbx = base + 0xbd8;
    esi = 2;
    do {
        rbx -= 0x40;
        BSFixedString_dtor(rbx + 0x28);
        --esi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (esi >= 0);

    rbx = base + 0xb18;
    int edi = 2;
    do {
        rbx -= 0x40;
        BSFixedString_dtor(rbx + 0x28);
        --edi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (edi >= 0);

    rax = base + 0xa58;
    ecx = 0xe;
    do {
        --ecx;
        rax -= 0x30;
        *reinterpret_cast<void**>(rax) = vft;
    } while (ecx >= 0);

    rbx = base + 0x788;
    edi = 0x1d;
    do {
        rbx -= 0x40;
        BSFixedString_dtor(rbx + 0x28);
        --edi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (edi >= 0);

    DAT_145a5fa60 = nullptr;
}
}   // namespace f4m_141b2c9f0

// @f4 0x141b2cb30
// CursorMoveEvent::~CursorMoveEvent
namespace f4m_141b2cb40 {
struct BSFixedString
{
    ~BSFixedString();
};

struct InputEvent
{
    virtual ~InputEvent() {}
    uint8_t unknown008[0x20];
};

struct DerivedEvent : InputEvent
{
    BSFixedString unknown028;
};

void CursorMoveEvent_dtor(DerivedEvent* event)
{
    event->unknown028.~BSFixedString();
    event->InputEvent::~InputEvent();
}
}   // namespace f4m_141b2cb40

// @f4 0x141b2cb70
// KinectEvent::~KinectEvent
namespace f4m_141b2cb80 {
// The engine's fixed string; only its destructor is used here.  src: RTTI
class BSFixedString {
public:
    ~BSFixedString();

    void* m_data;
};

// The input event object whose two strings are released.  src: reasoned name
struct InputEvent {
    void* m_vtbl;           // +0x00
    uint8_t m_pad08[0x20];
    BSFixedString m_str28;  // +0x28
    uint8_t m_pad30[8];
    BSFixedString m_str38;  // +0x38
};

// The base input-event vtable.  src: RTTI
extern "C" uint8_t DAT_142d1e1f8[];

// Releases the two strings and installs the base event's vtable.
// src: reasoned name
void DestroyInputEvent(InputEvent* self)
{
    self->m_str38.~BSFixedString();
    self->m_str28.~BSFixedString();
    self->m_vtbl = DAT_142d1e1f8;
}
}   // namespace f4m_141b2cb80

// @f4 0x141b2cba0
// MouseMoveEvent::~MouseMoveEvent
namespace f4m_141b2cbb0 {
struct BSFixedString
{
    ~BSFixedString();
};

struct InputEvent
{
    virtual ~InputEvent() {}
    uint8_t unknown008[0x20];
};

struct DerivedEvent : InputEvent
{
    BSFixedString unknown028;
};

void MouseMoveEvent_dtor(DerivedEvent* event)
{
    event->unknown028.~BSFixedString();
    event->InputEvent::~InputEvent();
}
}   // namespace f4m_141b2cbb0

// @f4 0x141b2cbd0
// ThumbstickEvent::~ThumbstickEvent
namespace f4m_141b2cbe0 {
struct BSFixedString
{
    ~BSFixedString();
};

struct InputEvent
{
    virtual ~InputEvent() {}
    uint8_t unknown008[0x20];
};

struct DerivedEvent : InputEvent
{
    BSFixedString unknown028;
};

void ThumbstickEvent_dtor(DerivedEvent* event)
{
    event->unknown028.~BSFixedString();
    event->InputEvent::~InputEvent();
}
}   // namespace f4m_141b2cbe0

// @f4 0x141b2cc00
// BSInputEventQueue::`scalar deleting destructor'
namespace f4m_141b2cc10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSInputEventQueue_dtor(void*, int);

void* BSInputEventQueue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSInputEventQueue_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b2cc10

// @f4 0x141b2cc60
// CharacterEvent::`scalar deleting destructor'
namespace f4m_141b2cc70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVInputEvent@@)
class InputEvent {
public:
    virtual ~InputEvent() {}
};

// src: RTTI (.?AVCharacterEvent@@)
class CharacterEvent : public InputEvent {
public:
    virtual ~CharacterEvent() {}
};

// src: RTTI (slot 0 of CharacterEvent's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CharacterEvent* object, unsigned int flags)
{
    object->CharacterEvent::~CharacterEvent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b2cc70

// @f4 0x141b2ccb0
// CursorMoveEvent::`scalar deleting destructor'
namespace f4m_141b2ccc0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d1e1f8;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct InputEvent_140b44750 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" InputEvent_140b44750* CursorMoveEvent_scalar_deleting_destructor(InputEvent_140b44750* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &DAT_142d1e1f8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b2ccc0

// @f4 0x141b2cd20
// DeviceConnectEvent::`scalar deleting destructor'
namespace f4m_141b2cd30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVInputEvent@@)
class InputEvent {
public:
    virtual ~InputEvent() {}
};

// src: RTTI (.?AVDeviceConnectEvent@@)
class DeviceConnectEvent : public InputEvent {
public:
    virtual ~DeviceConnectEvent() {}
};

// src: RTTI (slot 0 of DeviceConnectEvent's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DeviceConnectEvent* object, unsigned int flags)
{
    object->DeviceConnectEvent::~DeviceConnectEvent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b2cd30

// @f4 0x141b2cd70
// KinectEvent::`scalar deleting destructor'
namespace f4m_141b2cd80 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d1e1f8;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct InputEvent_141b2cd80 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

extern "C" InputEvent_141b2cd80* KinectEvent_scalar_deleting_destructor(InputEvent_141b2cd80* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSFixedString_dtor(p + 0x38);
    BSFixedString_dtor(p + 0x28);
    self->vtable = &DAT_142d1e1f8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b2cd80

// @f4 0x141b2cde0
// MouseMoveEvent::`scalar deleting destructor'
namespace f4m_141b2cdf0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d1e1f8;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct InputEvent_140b44750 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" InputEvent_140b44750* MouseMoveEvent_scalar_deleting_destructor(InputEvent_140b44750* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &DAT_142d1e1f8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b2cdf0

// @f4 0x141b2ce50
// ThumbstickEvent::`scalar deleting destructor'
namespace f4m_141b2ce60 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d1e1f8;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct InputEvent_140b44750 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" InputEvent_140b44750* ThumbstickEvent_scalar_deleting_destructor(InputEvent_140b44750* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &DAT_142d1e1f8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b2ce60

// @f4 0x141b2cef0
// BSTSingletonSDM<BSInputEventQueue,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141b2cf00 {
extern unsigned char DAT_145b5be80[];
extern void* DAT_145a5fa60;
void* BSInputEventQueue_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145a5fa60 == 0)
    {
        DAT_145a5fa60 = BSInputEventQueue_ctor(DAT_145b5be80);
    }
}
}   // namespace f4m_141b2cf00

// @f4 0x141b2cf20
// BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue,BSTSingletonSDMOpStaticBuffer<BSInputEventQueue> > >::InitSDM   bstsingleton.h:101
namespace f4m_141b2cf30 {
extern unsigned char DAT_145b5be80[];
extern void* DAT_145a5fa60;
void* BSInputEventQueue_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145a5fa60 == 0)
    {
        DAT_145a5fa60 = BSInputEventQueue_ctor(DAT_145b5be80);
    }
}
}   // namespace f4m_141b2cf30

// @f4 0x141b2cf50
// BSTSingletonSDM<BSInputEventQueue,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b2cf60 {
extern void* DAT_145a5fa60;
void BSInputEventQueue_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_145a5fa60 != 0)
    {
        BSInputEventQueue_dtor(DAT_145a5fa60);
        DAT_145a5fa60 = 0;
    }
}
}   // namespace f4m_141b2cf60

// @f4 0x141b2cf80
// BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue,BSTSingletonSDMOpStaticBuffer<BSInputEventQueue> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b2cf90 {
extern void* DAT_145a5fa60;
void BSInputEventQueue_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145a5fa60 != 0)
    {
        BSInputEventQueue_dtor(DAT_145a5fa60);
        DAT_145a5fa60 = 0;
    }
}
}   // namespace f4m_141b2cf90
