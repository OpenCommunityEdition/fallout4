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

// @f4 0x141c56410
// NiFloatInterpController::LoadBinary   nifloatinterpcontroller.cpp:89
namespace f4m_141c56420 {
void NiSingleInterpController_LoadBinary();

void NiFloatInterpController_LoadBinary(void)
{
    NiSingleInterpController_LoadBinary();
    return;
}
}   // namespace f4m_141c56420

// @f4 0x141c56420
// NiFloatInterpController::LinkObject   nifloatinterpcontroller.cpp:94
namespace f4m_141c56430 {
void NiSingleInterpController_LinkObject();

void NiFloatInterpController_LinkObject(void)
{
    NiSingleInterpController_LinkObject();
    return;
}
}   // namespace f4m_141c56430

// @f4 0x141c56430
// NiFloatInterpController::RegisterStreamables   nifloatinterpcontroller.cpp:99
namespace f4m_141c56440 {
void NiSingleInterpController_RegisterStreamables();

void NiFloatInterpController_RegisterStreamables(void)
{
    NiSingleInterpController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c56440

// @f4 0x141c56440
// NiFloatInterpController::SaveBinary   nifloatinterpcontroller.cpp:104
namespace f4m_141c56450 {
void NiSingleInterpController_SaveBinary();

void NiFloatInterpController_SaveBinary(void)
{
    NiSingleInterpController_SaveBinary();
    return;
}
}   // namespace f4m_141c56450

// @f4 0x141c56450
// NiFloatInterpController::IsEqual   nifloatinterpcontroller.cpp:109
namespace f4m_141c56460 {
void NiSingleInterpController_IsEqual();

void NiFloatInterpController_IsEqual(void)
{
    NiSingleInterpController_IsEqual();
    return;
}
}   // namespace f4m_141c56460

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

// @f4 0x141c565d0
// NiFloatInterpController::NiFloatInterpController   nifloatinterpcontroller.cpp:27
namespace f4m_141c565e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e258a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiFloatInterpController_ctor();
};
// Base class constructor.
void NiSingleInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiFloatInterpController_ctor()
{
    NiSingleInterpController_ctor(this);
    vftable = DAT_142e258a8;
    return this;
}
}   // namespace f4m_141c565e0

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

// @f4 0x141c56610
// NiFloatInterpController::`scalar deleting destructor'
namespace f4m_141c56620 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiInterpController;

void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiFloatInterpControllerMemberRef {
public:
    virtual ~NiFloatInterpControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiFloatInterpController@@); the reference it holds at +0x48
struct NiFloatInterpControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiFloatInterpControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of NiFloatInterpController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiFloatInterpControllerDtorView* object, unsigned int flags)
{
    NiFloatInterpControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    NiTimeController_dtor(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c56620

// @f4 0x141c56680
// NiFloatInterpController::GetRTTI   nifloatinterpcontroller.h:23
namespace f4m_141c56690 {
struct NiRTTI;
extern const NiRTTI NiFloatInterpController_ms_RTTI;

class NiFloatInterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatInterpController::GetRTTI() const
{
    return &NiFloatInterpController_ms_RTTI;
}
}   // namespace f4m_141c56690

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
