#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b33820
// BSPCOrbisGamepadDevice::Initialize   bspcorbisgamepaddevice.cpp:58
namespace f4m_141b33830 {
extern "C" void NiMemStream_ctor(void* self, void* src, uint32_t size);
extern "C" void BSInputDevice_LoadButtonInfoFromStream(void* self, void* src);
extern "C" void ControlMap_SwitchGamepadBindings(void* self, uint32_t flag);
extern "C" void NiMemStream_dtor(void* self);
extern "C" char OrbisGamepadString;
extern "C" void* DAT_1459da210;

extern "C" void BSPCOrbisGamepadDevice_Initialize(void* self)
{
    uint8_t buf[0x40];
    NiMemStream_ctor(buf, &OrbisGamepadString, 0x10F);
    BSInputDevice_LoadButtonInfoFromStream(self, buf);
    ControlMap_SwitchGamepadBindings(DAT_1459da210, 1);
    NiMemStream_dtor(buf);
}
}   // namespace f4m_141b33830

// @f4 0x141b33c30
// BSPCOrbisGamepadDevice::Shutdown   bspcorbisgamepaddevice.cpp:67
namespace f4m_141b33c40 {
void scePadClose(int count);

// src: reasoned layout: a count at +0xc
struct Object_141b33c40 {
    char unk00[0xc];
    int count;  // 0c
};

// src: reasoned; scePadClose with the count when it is positive. Name unknown.
void BSPCOrbisGamepadDevice_Shutdown(const Object_141b33c40* object)
{
    int count = object->count;
    if (count > 0) {
        scePadClose(count);
    }
}
}   // namespace f4m_141b33c40

// @f4 0x141b33c50
// BSPCOrbisGamepadDevice::ClearInputState   bspcorbisgamepaddevice.cpp:75
namespace f4m_141b33c60 {
// src: PDB 1.10.155
__int64 memset(__int64, int, int);

// src: PDB 1.10.155
class BSPCOrbisGamepadDevice
{
public:
	// src: PDB 1.10.155
	char pad_0[0xB8];
	char PrevState[0x90];  // BSGamepadDevice::GamepadState<ScePadData>
	char CurrState[0x90];  // BSGamepadDevice::GamepadState<ScePadData>

	void ClearInputState();  // src: PDB 1.10.155
};

// src: PDB 1.10.155
void BSPCOrbisGamepadDevice::ClearInputState()
{
	memset((__int64)&this->PrevState, 0, 0x90);
	memset((__int64)&this->CurrState, 0, 0x90);
}
}   // namespace f4m_141b33c60

// @f4 0x141b33d00
// BSPCOrbisGamepadDevice::SetDeviceLight   bspcorbisgamepaddevice.cpp:180
namespace f4m_141b33d10 {
// Packs a red/green/blue colour into a zeroed four-byte colour and passes it with the device's id to the callee.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; ColorInput, PadColor and their fields are our own words.
struct ColorInput
{
    int32_t red;     // 0
    int32_t green;   // 4
    int32_t blue;    // 8
};

struct PadColor
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t unknown03;
};

void scePadSetLightBar(int32_t deviceID, PadColor* color);

// src: RTTI (BSPCOrbisGamepadDevice, slot 9 of its vtable); deviceID after CommonLibF4 BSInputDeviceManager.h
// (BSInputDevice)
class BSPCOrbisGamepadDevice
{
public:
    void BSPCOrbisGamepadDevice_SetDeviceLight(const ColorInput* color);

    uint8_t unknown000[0xC];
    int32_t deviceID;   // 0C
};

void BSPCOrbisGamepadDevice::BSPCOrbisGamepadDevice_SetDeviceLight(const ColorInput* color)
{
    PadColor padColor = {};
    padColor.red = static_cast<uint8_t>(color->red);
    padColor.green = static_cast<uint8_t>(color->green);
    padColor.blue = static_cast<uint8_t>(color->blue);
    scePadSetLightBar(deviceID, &padColor);
}
}   // namespace f4m_141b33d10

// @f4 0x141b33d40
// BSPCOrbisGamepadDevice::ResetDeviceLight   bspcorbisgamepaddevice.cpp:191
namespace f4m_141b33d50 {
int scePadResetLightBar(unsigned int a_handle);

// An object whose 32-bit handle at +0xC is passed to a library call that returns a status code.
struct HandleOwner
{
	void* unk00;
	int unk08;
	unsigned int m_handle;  // 0C

	int BSPCOrbisGamepadDevice_ResetDeviceLight();
};

// Runs the call on the object's handle and returns its status.
int HandleOwner::BSPCOrbisGamepadDevice_ResetDeviceLight()
{
	return scePadResetLightBar(m_handle);
}
}   // namespace f4m_141b33d50

// @f4 0x141b33d50
// BSPCOrbisGamepadDevice::NormalizeThumbstickValue   bspcorbisgamepaddevice.cpp:41
namespace f4m_141b33d60 {
class BSPCOrbisGamepadDevice;

float BSGamepadDevice_FLerp(float outLow, float outHigh, float inLow, float inHigh, float value);  // maps value from [inLow, inHigh] to [outLow, outHigh]

// src: modding community (NiClamp, inlined)
inline float ClampStick(float value, float low, float high)
{
    if (value > high) {
        return high;
    }
    if (!(value >= low)) {
        return low;
    }
    return value;
}

// src: RTTI (slot 12 of BSPCOrbisGamepadDevice's vtable); the function's name is not known. Turns the raw stick
// position (0..255 per axis) into [-1, 1] on both axes; the vertical axis is flipped.
void BSPCOrbisGamepadDevice_NormalizeThumbstickValue(BSPCOrbisGamepadDevice* device, int x, int y, float* outX, float* outY)
{
    *outX = ClampStick(BSGamepadDevice_FLerp(-1.0f, 1.0f, 0.0f, 255.0f, (float)x), -1.0f, 1.0f);
    *outY = ClampStick(BSGamepadDevice_FLerp(-1.0f, 1.0f, 255.0f, 0.0f, (float)y), -1.0f, 1.0f);
}
}   // namespace f4m_141b33d60
