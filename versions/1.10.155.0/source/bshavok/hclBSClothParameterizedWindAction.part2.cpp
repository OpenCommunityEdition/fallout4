#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <math.h>
#include <emmintrin.h>

// @f4 0x141dd6e60
// hclBSClothParameterizedWindAction::hclBSClothParameterizedWindAction   hclbsclothparameterizedwindaction.cpp:41
namespace f4m_141dd6e70 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void (*pfn50)();
	unsigned char u58;
};

extern void* DAT_142e45688[];
void goodNoiseFunction_f();
void hclSimpleWindAction_ctor();

Object* hclBSClothParameterizedWindAction_ctor(Object* apThis)
{
	hclSimpleWindAction_ctor();
	apThis->pVtable = DAT_142e45688;
	apThis->u58 = 0;
	apThis->pfn50 = goodNoiseFunction_f;
	return apThis;
}
}   // namespace f4m_141dd6e70

// @f4 0x141dd6ea0
// hclBSClothParameterizedWindAction::step   hclbsclothparameterizedwindaction.cpp:46
namespace f4m_141dd6eb0 {
struct hclBSClothParameterizedWindAction_141dd6eb0;

void hclBSClothParameterizedWindAction_updateAirVelocity(hclBSClothParameterizedWindAction_141dd6eb0* action, float time);

// src: RTTI (slot 7 of hclBSClothParameterizedWindAction's vtable); the function's name is not known. Advances the
// action's time (+0x40) by the step; while it is active (+0x58) continues in hclBSClothParameterizedWindAction_updateAirVelocity with the new time.
void hclBSClothParameterizedWindAction_step(hclBSClothParameterizedWindAction_141dd6eb0* action, float step)
{
    char* bytes = reinterpret_cast<char*>(action);
    bool active = bytes[0x58] != 0;
    float time = *reinterpret_cast<float*>(bytes + 0x40) + step;
    *reinterpret_cast<float*>(bytes + 0x40) = time;
    if (active) {
        hclBSClothParameterizedWindAction_updateAirVelocity(action, time);
    }
}
}   // namespace f4m_141dd6eb0

// @f4 0x141dd6ec0
// hclBSClothParameterizedWindAction::_updateAirVelocity   hclbsclothparameterizedwindaction.cpp:56
namespace f4m_141dd6ed0 {
extern "C" float DAT_142c48d60;
extern "C" float DAT_142c4b1a0;

struct hclBSClothParameterizedWindAction {
    char pad0[0x10];
    float vec[4];
    float f20, f24;
    float f28;
    char pad2[4];
    float out[4];
    float f40;
    char pad1[0xc];
    float (*cb)(float);

protected:
    void _updateAirVelocity();
};

// src: PC_PDB_2019 0x141dd6ed0
void hclBSClothParameterizedWindAction::_updateAirVelocity() {
    float b = f20;
    float r = (DAT_142c48d60 + cb(f40 * f28)) * DAT_142c4b1a0 * (f24 - b) + b;
    _mm_store_ps(out, _mm_mul_ps(_mm_load_ps(vec), _mm_set1_ps(r)));
}
}   // namespace f4m_141dd6ed0

// @f4 0x141dd6f50
// goodNoiseFunction   hclbsclothparameterizedwindaction.cpp:26
namespace f4m_141dd6f60 {
extern float DAT_142c49dd8;
extern float DAT_142c4b1b0;
extern float DAT_142c49180;

float goodNoiseFunction(float angle)
{
    float input = angle;
    float thirdHarmonic = sinf(sinf(input) * DAT_142c49dd8) * DAT_142c4b1b0;
    float fundamental = cosf(cosf(input) * DAT_142c49dd8) * DAT_142c49180;
    return thirdHarmonic - fundamental;
}
}   // namespace f4m_141dd6f60

// @f4 0x141dd6fc0
// fastNoiseFunction   hclbsclothparameterizedwindaction.cpp:32
namespace f4m_141dd6fd0 {
extern "C" float sinf(float value);
extern "C" float cosf(float value);

float fastNoiseFunction(float x)
{
    return sinf(x * 3.14159274f) * 3.0f
         - cosf(cosf(x) * 3.14159274f) * 2.0f
         + 1.0f;
}
}   // namespace f4m_141dd6fd0

// @f4 0x141dd70b0
// hclBSClothParameterizedWindAction::`scalar deleting destructor'
namespace f4m_141dd70c0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBSClothParameterizedWindAction; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBSClothParameterizedWindAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 96 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dd70c0

// @f4 0x141dd7110
// hclBSClothParameterizedWindAction::isActive   hclbsclothparameterizedwindaction.h:39
namespace f4m_141dd7120 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x58];
	unsigned char u58;
};

struct Arg1
{
	unsigned char u0;
};



Arg1* hclBSClothParameterizedWindAction_isActive(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = (unsigned char)apThis->u58;
	return apArg1;
}
}   // namespace f4m_141dd7120
