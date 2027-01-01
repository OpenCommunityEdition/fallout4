#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c56400
// NiFloatInterpController::CopyMembers   nifloatinterpcontroller.cpp:80
namespace f4m_141c56410 {
void NiSingleInterpController_CopyMembers();

void NiFloatInterpController_CopyMembers(void)
{
    NiSingleInterpController_CopyMembers();
    return;
}
}   // namespace f4m_141c56410

// @f4 0x141c56460
// NiFloatInterpController::CreatePoseInterpolator   nifloatinterpcontroller.cpp:32
namespace f4m_141c56470 {
class LightDimmerController {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void ReadIntensity(float* value);
};

class FloatInterpolator_FUN_141c1df30 {
public:
    explicit FloatInterpolator_FUN_141c1df30(float value) throw();
    char data[0x30];
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*);

FloatInterpolator_FUN_141c1df30* NiFloatInterpController_CreatePoseInterpolator(LightDimmerController* controller)
{
    float intensity;
    controller->ReadIntensity(&intensity);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = DAT_1438cc980.Allocate(sizeof(FloatInterpolator_FUN_141c1df30), 0, false);
    if (memory)
        return new (memory) FloatInterpolator_FUN_141c1df30(intensity);

    return NULL;
}
}   // namespace f4m_141c56470

// @f4 0x141c56560
// NiFloatInterpController::CreateBlendInterpolator   nifloatinterpcontroller.cpp:58
namespace f4m_141c56570 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* MemoryManager_Allocate(MemoryManager* pool, int size, int flags, int reserved);
void NiBlendFloatInterpolator_ctor(void* slot, uint8_t flag, float value, uint8_t extra);

void NiFloatInterpController_CreateBlendInterpolator(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, 0);
    if (slot != NULL)
        NiBlendFloatInterpolator_ctor(slot, flag, value, extra);
}
}   // namespace f4m_141c56570

// @f4 0x141c56600
// NiFloatInterpController::InterpolatorIsCorrectType   nifloatinterpcontroller.cpp:68
namespace f4m_141c56610 {
// NiFloatInterpController_InterpolatorIsCorrectType: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c56610 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();  // 178
};

struct Object_141c56610 {
    uint64_t unk00;  // 00

    void NiFloatInterpController_InterpolatorIsCorrectType(Inner_141c56610* a_object);
};

void Object_141c56610::NiFloatInterpController_InterpolatorIsCorrectType(Inner_141c56610* a_object)
{
    a_object->Unk2F();
}
}   // namespace f4m_141c56610

// @f4 0x142af2340
// `dynamic initializer for 'NiFloatInterpController::ms_RTTI''   nifloatinterpcontroller.cpp:23
namespace f4m_142af2350 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatInterpController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatInterpController type by name.  src: STRING "NiFloatInterpController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatInterpController_ms_RTTI, "NiFloatInterpController", &NiSingleInterpController_ms_RTTI);
}
}   // namespace f4m_142af2350
