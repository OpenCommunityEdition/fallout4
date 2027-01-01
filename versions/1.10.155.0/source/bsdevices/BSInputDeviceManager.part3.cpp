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
