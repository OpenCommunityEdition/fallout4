#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

// @f4 0x141b31b10
// BSPCGamepadDeviceHandler::BSPCGamepadDeviceHandler   bspcgamepaddevicehandler.cpp:25
namespace f4m_141b31b20 {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 uiValue;
};
extern void* DAT_142e0e4d8[];
void BSGamepadDevice_ctor(Object* apThis);

Object* BSPCGamepadDeviceHandler_ctor(Object* apThis)
{
	BSGamepadDevice_ctor(apThis);
	apThis->pVtable = DAT_142e0e4d8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141b31b20

// @f4 0x141b31b50
// BSPCGamepadDeviceHandler::~BSPCGamepadDeviceHandler   bspcgamepaddevicehandler.cpp:29
namespace f4m_141b31b60 {
// Vtables of the handler and its base class.  src: RTTI (class keys)
extern "C" char DAT_142e0e4d8[];   // ??_7BSPCGamepadDeviceHandler@@6B@
extern "C" char DAT_142e0db18[];   // ??_7BSInputDevice@@6B@

// Releases the gamepad device at +0xb0.  src: reasoned name
struct Device;

struct DeviceVtbl {
    void* pad000[4];                       // +0x00 .. +0x1f
    void (*release)(Device* self, int mode);   // +0x20
};

struct Device {
    DeviceVtbl* vtable;
};

// Destroys the object's base state.  src: reasoned name
void BSInputDevice_ClearButtonMap(void* self);

// Destroys the member at +0x48.  src: reasoned name
void BSTScatterTableBase_dtor(void* member);

// Destroys the member at +0x18.  src: reasoned name
void BSTScatterTableBase_dtor_2(void* member);

// Gamepad device handler object.  src: reasoned name
struct GamepadHandler {
    void** vtable;          // +0
    char pad008[0xa8];
    Device* device;         // +0xb0
};

// Tears the gamepad handler down.  src: reasoned name
void BSPCGamepadDeviceHandler_dtor(GamepadHandler* self)
{
    self->vtable = (void**)DAT_142e0e4d8;

    Device* device = self->device;
    if (device)
        device->vtable->release(device, 1);

    self->vtable = (void**)DAT_142e0db18;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor((char*)self + 0x48);
    BSTScatterTableBase_dtor_2((char*)self + 0x18);
}
}   // namespace f4m_141b31b60

// @f4 0x141b31bb0
// BSPCGamepadDeviceHandler::Initialize   bspcgamepaddevicehandler.cpp:38
namespace f4m_141b31bc0 {
class Object_141b31bc0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
};

void scePadInit(Object_141b31bc0* object);

// src: reasoned; scePadInit, then vtable slot 14. Name unknown.
void BSPCGamepadDeviceHandler_Initialize(Object_141b31bc0* object)
{
    scePadInit(object);
    object->Slot14();
}
}   // namespace f4m_141b31bc0

// @f4 0x141b31be0
// BSPCGamepadDeviceHandler::Poll   bspcgamepaddevicehandler.cpp:50
namespace f4m_141b31bf0 {
// src: reasoned layout from this function: the gamepad device (slot 3 says it is connected, slot 1 polls it)
class GamepadDevice {
public:
    virtual void v00();
    virtual void v01(float time);
    virtual void v02();
    virtual bool v03();

    uint32_t unk08;
    int32_t userIndex;   // 0C
    uint8_t unk10[0x9c];
    bool enabled;        // AC
};

// src: RTTI (.?AVBSPCGamepadDeviceHandler@@, a BSInputDevice); fields from this function; slot 14 resets it
class BSPCGamepadDeviceHandlerView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();

    uint32_t unk08;
    int32_t userIndex;      // 0C
    uint8_t unk10[0x9c];
    bool enabled;           // AC
    uint8_t unkAD[3];
    GamepadDevice* device;  // B0
};

extern bool DAT_143846340;   // whether gamepad input is allowed

// src: RTTI (slot 1 of BSPCGamepadDeviceHandler's vtable); the function's name is not known. Copies the enabled flag
// and user index to the device, resets the handler (slot 14) unless it is enabled with a user and input is allowed,
// and polls a connected device with the frame time.
void BSPCGamepadDeviceHandler_Poll(BSPCGamepadDeviceHandlerView* handler, float time)
{
    if (handler->device) {
        handler->device->enabled = handler->enabled;
        handler->device->userIndex = handler->userIndex;
    }
    if (!handler->enabled || handler->userIndex == -1 || !DAT_143846340) {
        handler->v14();
    }
    if (handler->device && handler->device->v03() && DAT_143846340) {
        handler->device->v01(time);
    }
}
}   // namespace f4m_141b31bf0

// @f4 0x141b31c80
// BSPCGamepadDeviceHandler::Shutdown   bspcgamepaddevicehandler.cpp:73
namespace f4m_141b31c90 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x10
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void BSPCGamepadDeviceHandler_Shutdown(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSPCGamepadDeviceHandler_Shutdown(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_141b31c90

// @f4 0x141b31ca0
// BSPCGamepadDeviceHandler::ClearInputState   bspcgamepaddevicehandler.cpp:173
namespace f4m_141b31cb0 {
// src: RTTI — BSPCGamepadDeviceHandler, virtual function slot 5.
// The forwarded object's slot at vtable +0x28 is modelled as onDeviceChange.
class GamepadForwardTarget {
public:
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void onDeviceChange() {}
};

// src: RTTI — BSPCGamepadDeviceHandler stand-in (only the fields this function needs).
class BSPCGamepadDeviceHandler {
public:
    char unk00[0xb0];
    GamepadForwardTarget* target;   // +0xb0

    void BSPCGamepadDeviceHandler_ClearInputState();
};

void BSPCGamepadDeviceHandler::BSPCGamepadDeviceHandler_ClearInputState() {
    if (target)
        target->onDeviceChange();
}
}   // namespace f4m_141b31cb0

// @f4 0x141b31cc0
// BSPCGamepadDeviceHandler::SetVibration   bspcgamepaddevicehandler.cpp:186
namespace f4m_141b31cd0 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x30
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void BSPCGamepadDeviceHandler_SetVibration(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSPCGamepadDeviceHandler_SetVibration(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_141b31cd0

// @f4 0x141b31f10
// BSPCGamepadDeviceHandler::SetDirectionRepeatRates   bspcgamepaddevicehandler.cpp:211
namespace f4m_141b31f20 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x38
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void BSPCGamepadDeviceHandler_SetDirectionRepeatRates(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSPCGamepadDeviceHandler_SetDirectionRepeatRates(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_141b31f20

// @f4 0x141b31f30
// BSPCGamepadDeviceHandler::RestoreDirectionRepeatRates   bspcgamepaddevicehandler.cpp:218
namespace f4m_141b31f40 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x40
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void BSPCGamepadDeviceHandler_RestoreDirectionRepeatRates(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSPCGamepadDeviceHandler_RestoreDirectionRepeatRates(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_141b31f40

// @f4 0x141b31f50
// BSPCGamepadDeviceHandler::SetDeviceLight   bspcgamepaddevicehandler.cpp:194
namespace f4m_141b31f60 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x48
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void BSPCGamepadDeviceHandler_SetDeviceLight(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSPCGamepadDeviceHandler_SetDeviceLight(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_141b31f60

// @f4 0x141b31f70
// BSPCGamepadDeviceHandler::ResetDeviceLight   bspcgamepaddevicehandler.cpp:202
namespace f4m_141b31f80 {
// Real name: BSPCGamepadDeviceHandler::ResetDeviceLight  // src: PDB 1.10.155
class BSPCGamepadDeviceDelegate
{
public:
    virtual void Initialize() {}
    virtual void Poll(float) {}
    virtual void Shutdown() {}
    virtual bool IsConnected() { return false; }
    virtual void dtr_BSInputDevice() {}
    virtual void ClearInputState() {}
    virtual void SetVibration(float, float) {}
    virtual void SetDirectionRepeatRates(float, float, bool) {}
    virtual void RestoreDirectionRepeatRates(bool) {}
    virtual void SetDeviceLight(const unsigned int (*)[3]) {}
    virtual void ResetDeviceLight() {}
};

class BSPCGamepadDeviceHandler
{
public:
    unsigned char basePadding[0xb0];
    BSPCGamepadDeviceDelegate* pCurrentPCGamePadDelegate;
};

void BSPCGamepadDeviceHandler_ResetDeviceLight(BSPCGamepadDeviceHandler* handler)
{
    BSPCGamepadDeviceDelegate* delegate = handler->pCurrentPCGamePadDelegate;
    if (delegate != nullptr)
        delegate->ResetDeviceLight();
}
}   // namespace f4m_141b31f80

// @f4 0x141b31f90
// BSPCGamepadDevice::BSPCGamepadDevice
namespace f4m_141b31fa0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e0e5d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSPCGamepadDevice_ctor();
};
// Base class constructor.
void BSGamepadDevice_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSPCGamepadDevice_ctor()
{
    BSGamepadDevice_ctor(this);
    vftable = DAT_142e0e5d8;
    return this;
}
}   // namespace f4m_141b31fa0

// @f4 0x141b31fc0
// BSPCGamepadDeviceDelegate::BSPCGamepadDeviceDelegate
namespace f4m_141b31fd0 {
struct DispatchObject141b31fd0 { const void* dispatch; };
extern const char DAT_142e0e558[];
void BSGamepadDevice_ctor(DispatchObject141b31fd0* self);

DispatchObject141b31fd0* BSPCGamepadDeviceDelegate_ctor(DispatchObject141b31fd0* self)
{
    BSGamepadDevice_ctor(self);
    self->dispatch = DAT_142e0e558;
    return self;
}
}   // namespace f4m_141b31fd0

// @f4 0x141b31ff0
// BSPCOrbisGamepadDevice::BSPCOrbisGamepadDevice
namespace f4m_141b32000 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e0e658[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSPCOrbisGamepadDevice_ctor();
};
// Base class constructor.
void BSGamepadDevice_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSPCOrbisGamepadDevice_ctor()
{
    BSGamepadDevice_ctor(this);
    vftable = DAT_142e0e658;
    return this;
}
}   // namespace f4m_141b32000

// @f4 0x141b32020
// BSPCGamepadDevice::~BSPCGamepadDevice
namespace f4m_141b32030 {
extern void* DAT_142e0db18[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor(void* apThis);
void BSTScatterTableBase_dtor_2(void* apThis);

void BSPCGamepadDevice_dtor(void** apThis)
{
	*apThis = DAT_142e0db18;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_2(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b32030

// @f4 0x141b32050
// BSPCGamepadDeviceDelegate::~BSPCGamepadDeviceDelegate
namespace f4m_141b32060 {
extern void* DAT_142e0db18[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor(void* apThis);
void BSTScatterTableBase_dtor_2(void* apThis);

void BSPCGamepadDeviceDelegate_dtor(void** apThis)
{
	*apThis = DAT_142e0db18;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_2(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b32060

// @f4 0x141b32080
// BSPCOrbisGamepadDevice::~BSPCOrbisGamepadDevice
namespace f4m_141b32090 {
class BSInputDevice;

void BSInputDevice_ClearButtonMap(BSInputDevice* device) throw();

// The device's two button hash maps (BSTHashMap, 0x30 bytes each); only their destructors are used here.
struct BSInputDeviceButtonMap {
    ~BSInputDeviceButtonMap();

    uint32_t unk00;
    uint32_t freeCount;     // 0x04
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t sentinel;      // 0x10
    uint64_t unk18;
    void* entries;          // 0x20
    uint64_t unk28;
};

struct BSInputDeviceCodeMap {
    ~BSInputDeviceCodeMap();

    uint32_t unk00;
    uint32_t freeCount;     // 0x04
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t sentinel;      // 0x10
    uint64_t unk18;
    void* entries;          // 0x20
    uint64_t unk28;
};

void BSTScatterTableBase_dtor_2(BSInputDeviceButtonMap* map) throw();
void BSTScatterTableBase_dtor(BSInputDeviceCodeMap* map) throw();

inline BSInputDeviceButtonMap::~BSInputDeviceButtonMap() { BSTScatterTableBase_dtor_2(this); }
inline BSInputDeviceCodeMap::~BSInputDeviceCodeMap() { BSTScatterTableBase_dtor(this); }

// src: RTTI (BSInputDevice vtable)
class BSInputDevice {
public:
    virtual ~BSInputDevice();

    uint32_t deviceType;                    // 0x08
    uint32_t deviceID;                      // 0x0C
    uint64_t unk10;
    BSInputDeviceButtonMap buttonNameMap;   // 0x18
    BSInputDeviceCodeMap buttonCodeMap;     // 0x48
};

BSInputDevice::~BSInputDevice()
{
    BSInputDevice_ClearButtonMap(this);
}
}   // namespace f4m_141b32090

// @f4 0x141b320b0
// BSPCGamepadDevice::`scalar deleting destructor'
namespace f4m_141b320c0 {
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

Obj* BSPCGamepadDevice_scalar_deleting_destructor(Obj* self, uint32_t flags) {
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
}   // namespace f4m_141b320c0

// @f4 0x141b32130
// BSPCGamepadDeviceDelegate::`scalar deleting destructor'
namespace f4m_141b32140 {
// src: RTTI (??_7BSInputDevice@@6B@ vtable reference in the target).
// The input device base object; only the fields the initializer touches are named.
struct BSInputDevice {
    virtual void vfunc() {}
    void* unk08;
    void* unk10;
    void* field18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* field48;
    void* unk50;
    void* unk58;

    BSInputDevice(int arg);
};

extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* a1, void* a2);
extern void MemoryManager_Deallocate(void* a1, void* a2, void* a3);
extern void BSInputDevice_ClearButtonMap(void* a1);
extern void BSTScatterTableBase_dtor(void* a1);
extern void BSTScatterTableBase_dtor_2(void* a1);

// BSInputDevice base initializer (BSPCGamepadDeviceDelegate, virtual slot 4).
BSInputDevice::BSInputDevice(int arg)
{
    BSInputDevice_ClearButtonMap(this);
    BSTScatterTableBase_dtor(&field48);
    BSTScatterTableBase_dtor_2(&field18);
    if (arg & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_141b32140

// @f4 0x141b321b0
// BSPCGamepadDeviceHandler::`scalar deleting destructor'
namespace f4m_141b321c0 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator DAT_1438cc980;extern void* DAT_142e0e4d8[];extern void* DAT_142e0db18[];
struct Data{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void DeleteThis(unsigned);};
struct Part18{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void BSTScatterTableBase_dtor_2();};struct Part48{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void BSTScatterTableBase_dtor();};struct Object{void* vtable;void* field08;void* field10;Part18 a;Part48 b;Data* data;void BSInputDevice_ClearButtonMap();Object* BSPCGamepadDeviceHandler_scalar_deleting_destructor(unsigned);};Object* Object::BSPCGamepadDeviceHandler_scalar_deleting_destructor(unsigned flags){vtable=DAT_142e0e4d8;if(data)data->DeleteThis(1);vtable=DAT_142e0db18;BSInputDevice_ClearButtonMap();b.BSTScatterTableBase_dtor();a.BSTScatterTableBase_dtor_2();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace f4m_141b321c0

// @f4 0x141b32250
// BSPCOrbisGamepadDevice::`scalar deleting destructor'
namespace f4m_141b32260 {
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

Obj* BSPCOrbisGamepadDevice_scalar_deleting_destructor(Obj* self, uint32_t flags) {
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
}   // namespace f4m_141b32260

// @f4 0x141b322d0
// BSPCGamepadDeviceDelegate::ClearInputState   bspcgamepaddevicedelegate.h:31
namespace f4m_141b322e0 {
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_ClearInputState(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace f4m_141b322e0

// @f4 0x141b322e0
// BSPCGamepadDeviceDelegate::Initialize   bspcgamepaddevicedelegate.h:28
namespace f4m_141b322f0 {
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_Initialize(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace f4m_141b322f0

// @f4 0x141b322f0
// BSPCGamepadDeviceDelegate::Poll   bspcgamepaddevicedelegate.h:29
namespace f4m_141b32300 {
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_Poll(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace f4m_141b32300

// @f4 0x141b32300
// BSPCGamepadDeviceDelegate::SetConnectedState   bspcgamepaddevicedelegate.h:39
namespace f4m_141b32310 {
struct Obj {
    char m_pad[0xac];
    unsigned char m_value;
};

void BSPCGamepadDeviceDelegate_SetConnectedState(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_141b32310

// @f4 0x141b32310
// BSPCGamepadDeviceDelegate::SetDeviceID   bspcgamepaddevicedelegate.h:38
namespace f4m_141b32320 {
struct Object_141b32320
{
    uint8_t unk00[0xC];
    uint32_t value; // 0x0C
};

// Sets the 32-bit field at offset 0xC.
void BSPCGamepadDeviceDelegate_SetDeviceID(Object_141b32320* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_141b32320

// @f4 0x141b32320
// BSPCGamepadDeviceDelegate::SetGamepadDeviceHandler   bspcgamepaddevicedelegate.h:41
namespace f4m_141b32330 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void BSPCGamepadDeviceDelegate_SetGamepadDeviceHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141b32330

// @f4 0x141b32330
// BSPCGamepadDeviceDelegate::SetVibration   bspcgamepaddevicedelegate.h:33
namespace f4m_141b32340 {
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_SetVibration(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace f4m_141b32340

// @f4 0x141b32340
// BSPCGamepadDeviceDelegate::Shutdown   bspcgamepaddevicedelegate.h:30
namespace f4m_141b32350 {
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_Shutdown(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace f4m_141b32350
