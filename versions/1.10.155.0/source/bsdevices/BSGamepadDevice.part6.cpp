#include "f4_common.h"


// @f4 0x141b2e1d0
// ThumbstickDirectionHandler::ResetRepeat   bsgamepaddevice.cpp:261
namespace f4m_141b2e1e0 {
struct Record_141b2e1e0
{
    unsigned int current;
    unsigned int initial;
    unsigned __int64 field08;
    unsigned int first;
    unsigned int second;
};

// src: reasoned - restores the initial value and clears the final pair of fields.
void ResetRecordValues(Record_141b2e1e0* record)
{
    record->current = record->initial;
    record->first = 0;
    record->second = 0;
}
}   // namespace f4m_141b2e1e0

// @f4 0x141b2e320
// BSGamepadDevice::SetDirectionRepeatRates   bsgamepaddevice.cpp:149
namespace f4m_141b2e330 {
struct RangeSettings
{
    unsigned char prefix[0x74];
    float primaryUpper;
    float primaryLower;
    unsigned char secondaryState[0x14];
    float secondaryUpper;
    float secondaryLower;

    void BSGamepadDevice_SetDirectionRepeatRates(float lower, float upper, bool primary);
};

void RangeSettings::BSGamepadDevice_SetDirectionRepeatRates(float lower, float upper, bool primary)
{
    if (primary)
    {
        primaryLower = lower;
        primaryUpper = upper;
    }
    else
    {
        secondaryLower = lower;
        secondaryUpper = upper;
    }
}
}   // namespace f4m_141b2e330

// @f4 0x141b2e350
// BSGamepadDevice::RestoreDirectionRepeatRates   bsgamepaddevice.cpp:158
namespace f4m_141b2e360 {
// src: PC_PDB_2019 0x141b2e360
extern volatile float DAT_1438465d0;
extern volatile float DAT_1438465e8;
struct BSGamepadDevice {
    uint8_t pad0[0x70];
    float f70, f74, f78;
    uint8_t pad7c[0x10];
    float f8c, f90, f94;
    void RestoreDirectionRepeatRates(bool b);
};

void BSGamepadDevice::RestoreDirectionRepeatRates(bool b)
{
    float* p = &this->f70;
    if (!b) p = &this->f8c;
    float y = DAT_1438465e8;
    float x = DAT_1438465d0;
    p[2] = x;
    p[1] = y;
}
}   // namespace f4m_141b2e360

// @f4 0x141b2e380
// BSGamepadDevice::NormalizeThumbstickValue   bsgamepaddevice.cpp:86
namespace f4m_141b2e390 {
struct GamepadDevice;

// src: reasoned name (converts the raw thumbstick axes to normalized floats)
void NormalizeThumbstick(GamepadDevice* device, int rawX, int rawY, float* x, float* y)
{
    float axis = rawX * (1.0f / 32767.0f);
    if (axis > 1.0f)
        axis = 1.0f;
    else if (!(axis >= -1.0f))
        axis = -1.0f;
    *x = axis;
    axis = rawY * (1.0f / 32767.0f);
    if (axis > 1.0f)
        axis = 1.0f;
    else if (!(axis >= -1.0f))
        axis = -1.0f;
    *y = axis;
}
}   // namespace f4m_141b2e390

// @f4 0x141b2e590
// BSGamepadDevice::FLerp   bsgamepaddevice.cpp:58
namespace f4m_141b2e5a0 {
// Maps value from the range [inMin, inMax] onto [outMin, outMax] linearly.  src: reasoned name
float RemapRange(float outMin, float outMax, float inMin, float inMax, float value)
{
    return (value - inMin) / (inMax - inMin) * (outMax - outMin) + outMin;
}
}   // namespace f4m_141b2e5a0

// @f4 0x141b2e5c0
// BSGamepadDevice::FLerp01   bsgamepaddevice.cpp:65
namespace f4m_141b2e5d0 {
extern float DAT_142c48d60;

float BSGamepadDevice_FLerp01(float start, float end, float value)
{
    float ratio = (value - start) / (end - start);
    if (ratio > 0.0f)
    {
        if (ratio >= DAT_142c48d60)
            return DAT_142c48d60;
    }
    else
    {
        ratio = 0.0f;
    }
    return ratio;
}
}   // namespace f4m_141b2e5d0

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

// @f4 0x141b2eeb0
// BSGamepadDevice::DoEnableListeningMode   bsgamepaddevice.h:121
namespace f4m_141b2eec0 {
class BSGamepadDevice;

void BSGamepadDevice_DoEnableListeningMode(BSGamepadDevice*)
{
}
}   // namespace f4m_141b2eec0

// @f4 0x141b2eec0
// BSGamepadDevice::IsConnected   bsgamepaddevice.h:69
namespace f4m_141b2eed0 {
// src: reasoned layout from this function
struct Object_141b2eed0 {
    char unk00[0xc];
    int id;            // 0c
    char unk10[0x9c];
    bool enabled;      // ac
};

// src: reasoned; true when enabled with a valid id. Name unknown.
bool BSGamepadDevice_IsConnected(const Object_141b2eed0* object)
{
    return object->enabled && object->id != -1;
}
}   // namespace f4m_141b2eed0

// @f4 0x141b2eee0
// BSInputDevice::IsConnected   bsinputdevice.h:42
namespace f4m_141b2eef0 {
class BSInputDevice;

bool BSInputDevice_IsConnected(const BSInputDevice*)
{
    return true;
}
}   // namespace f4m_141b2eef0

// @f4 0x141b2eef0
// BSGamepadDevice::IsRemoteController   bsgamepaddevice.h:83
namespace f4m_141b2ef00 {
class BSGamepadDevice;

bool BSGamepadDevice_IsRemoteController(const BSGamepadDevice*)
{
    return false;
}
}   // namespace f4m_141b2ef00

// @f4 0x141b2efc0
// BSGamepadDevice::ResetDeviceLight   bsgamepaddevice.h:80
namespace f4m_141b2efd0 {
class BSGamepadDevice;

void BSGamepadDevice_ResetDeviceLight(BSGamepadDevice*)
{
}
}   // namespace f4m_141b2efd0

// @f4 0x141b2efd0
// BSGamepadDevice::SetDeviceLight   bsgamepaddevice.h:79
namespace f4m_141b2efe0 {
class BSGamepadDevice;

void BSGamepadDevice_SetDeviceLight(BSGamepadDevice*)
{
}
}   // namespace f4m_141b2efe0

// @f4 0x141b2efe0
// ThumbstickDirectionHandler::SetRepeatRates   bsgamepaddevice.h:35
namespace f4m_141b2eff0 {
// src: reasoned layout: two floats at +4 and +8
struct Object_141b2eff0 {
    unsigned int unk00;  // 00
    float second;        // 04
    float first;         // 08
};

// src: reasoned; stores the two values (the first at +8, the second at +4). Name unknown.
void ThumbstickDirectionHandler_SetRepeatRates(Object_141b2eff0* object, float first, float second)
{
    object->first = first;
    object->second = second;
}
}   // namespace f4m_141b2eff0
