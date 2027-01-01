#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141c32b50
// NiBlendQuaternionInterpolator::CreateClone   niblendquaternioninterpolator.cpp:170
namespace f4m_141c32b60 {
struct ColorA_141c32b60 {
    float r, g, b, a;
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e1ffb8[];
extern ColorA_141c32b60 NiInterpolator_INVALID_QUATERNION;
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiBlendInterpolator_ctor(void* mem);
void NiBlendInterpolator_CopyMembers(void* self, void* dst, void* arg);
}

struct TlsGuard_141c32b60 {
    uint32_t prev;
    TlsGuard_141c32b60(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~TlsGuard_141c32b60() { etMemContextS = prev; }
};

struct Obj_141c32b60 {
    void* vtbl;
    uint8_t pad08[0x40];
    ColorA_141c32b60 color;
    Obj_141c32b60() {
        NiBlendInterpolator_ctor(this);
        vtbl = DAT_142e1ffb8;
        color = NiInterpolator_INVALID_QUATERNION;
    }
};

// Clones the NiObject instance under TLS category 0x74 and copies its color field.
// src: PC_PDB_2019 0x141c32b60
Obj_141c32b60* CreateClone_141c32b60(Obj_141c32b60* self, void* arg) {
    TlsGuard_141c32b60 guard(0x74);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x58, 0, false);
    Obj_141c32b60* obj = mem ? new (mem) Obj_141c32b60() : 0;
    NiBlendInterpolator_CopyMembers(self, obj, arg);
    obj->color = self->color;
    return obj;
}
}   // namespace f4m_141c32b60

// @f4 0x141c32c60
// NiBlendQuaternionInterpolator::CopyMembers   niblendquaternioninterpolator.cpp:174
namespace f4m_141c32c70 {
struct CopyableState {
    unsigned char baseState[0x48];
    float first;
    float second;
    float third;
    float fourth;
};

extern "C" void NiBlendInterpolator_CopyMembers(const CopyableState*, CopyableState*);

void NiBlendQuaternionInterpolator_CopyMembers(const CopyableState* source, CopyableState* destination)
{
    NiBlendInterpolator_CopyMembers(source, destination);
    destination->first = source->first;
    destination->second = source->second;
    destination->third = source->third;
    destination->fourth = source->fourth;
}
}   // namespace f4m_141c32c70

// @f4 0x141c32ca0
// NiBlendQuaternionInterpolator::LoadBinary   niblendquaternioninterpolator.cpp:188
namespace f4m_141c32cb0 {
struct Stream_141c32cb0;

struct Member_141c32cb0
{
    void NiQuaternion_LoadBinary(Stream_141c32cb0* stream) throw();
};

class NiBlendQuaternionInterpolator
{
public:
    void NiBlendQuaternionInterpolator_LoadBinary(Stream_141c32cb0* stream) throw();
    void NiBlendInterpolator_LoadBinary(Stream_141c32cb0* stream) throw();

    char pad[0x48];
    Member_141c32cb0 member;    // 0x48
};

void NiBlendQuaternionInterpolator::NiBlendQuaternionInterpolator_LoadBinary(Stream_141c32cb0* stream) throw()
{
    NiBlendInterpolator_LoadBinary(stream);
    member.NiQuaternion_LoadBinary(stream);
}
}   // namespace f4m_141c32cb0

// @f4 0x141c32ce0
// NiBlendQuaternionInterpolator::LinkObject   niblendquaternioninterpolator.cpp:195
namespace f4m_141c32cf0 {
void NiBlendInterpolator_LinkObject();

void NiBlendQuaternionInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c32cf0

// @f4 0x141c32cf0
// NiBlendQuaternionInterpolator::RegisterStreamables   niblendquaternioninterpolator.cpp:200
namespace f4m_141c32d00 {
void NiBlendInterpolator_RegisterStreamables();

void NiBlendQuaternionInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace f4m_141c32d00

// @f4 0x141c32d00
// NiBlendQuaternionInterpolator::SaveBinary   niblendquaternioninterpolator.cpp:205
namespace f4m_141c32d10 {
extern "C" {
    void NiBlendInterpolator_SaveBinary(void* param1, void* param2);
    void NiQuaternion_SaveBinary(void* param1, void* param2);
}

void NiBlendQuaternionInterpolator_SaveBinary(void* param_rcx, void* param_rdx) {
    void* rbx = param_rcx;
    void* rdi = param_rdx;

    NiBlendInterpolator_SaveBinary(rbx, rdi);

    void* arg_rcx = (uint8_t*)rbx + 0x48;
    void* arg_rdx = rdi;

    NiQuaternion_SaveBinary(arg_rcx, arg_rdx);
}
}   // namespace f4m_141c32d10

// @f4 0x141c32e80
// NiBlendQuaternionInterpolator::NiBlendQuaternionInterpolator   niblendquaternioninterpolator.cpp:27
namespace f4m_141c32e90 {
extern "C" void NiBlendInterpolator_ctor_2(void* self);
extern "C" void* DAT_142e1ffb8;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION;
extern "C" uint32_t DAT_145c0aa4c;
extern "C" uint32_t DAT_145c0aa50;
extern "C" uint32_t DAT_145c0aa54;

struct NiBlendQuaternionInterpolator_141c32e90 {
    void* vtable;
    uint64_t unk08[8];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
};

extern "C" NiBlendQuaternionInterpolator_141c32e90* NiBlendQuaternionInterpolator_ctor(NiBlendQuaternionInterpolator_141c32e90* self)
{
    NiBlendInterpolator_ctor_2(self);
    self->vtable = &DAT_142e1ffb8;
    self->unk48 = NiInterpolator_INVALID_QUATERNION;
    self->unk4c = DAT_145c0aa4c;
    self->unk50 = DAT_145c0aa50;
    self->unk54 = DAT_145c0aa54;
    return self;
}
}   // namespace f4m_141c32e90

// @f4 0x141c32ed0
// NiBlendQuaternionInterpolator::Update   niblendquaternioninterpolator.cpp:145
namespace f4m_141c32ee0 {
class NiObjectNET;
struct NiQuaternion;

// src: RTTI (.?AVNiBlendQuaternionInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendQuaternionInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool NiBlendQuaternionInterpolator_StoreSingleValue(NiBlendQuaternionInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuaternion& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendQuaternionInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendQuaternionInterpolator_BlendValues(NiBlendQuaternionInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuaternion& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 43, overridden by NiBlendQuaternionInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendQuaternionInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuaternion& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = NiBlendQuaternionInterpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendQuaternionInterpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace f4m_141c32ee0

// @f4 0x141c32f50
// NiBlendQuaternionInterpolator::IsQuaternionValueSupported   niblendquaternioninterpolator.cpp:36
namespace f4m_141c32f60 {
class NiBlendQuaternionInterpolator;

bool NiBlendQuaternionInterpolator_IsQuaternionValueSupported(const NiBlendQuaternionInterpolator*)
{
    return true;
}
}   // namespace f4m_141c32f60

// @f4 0x141c32f60
// NiBlendQuaternionInterpolator::NiBlendQuaternionInterpolator   niblendquaternioninterpolator.cpp:32
namespace f4m_141c32f70 {
extern "C" void NiBlendInterpolator_ctor(void* self);
extern "C" void* DAT_142e1ffb8;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION;
extern "C" uint32_t DAT_145c0aa4c;
extern "C" uint32_t DAT_145c0aa50;
extern "C" uint32_t DAT_145c0aa54;

struct NiBlendQuaternionInterpolator_141c32e90 {
    void* vtable;
    uint64_t unk08[8];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
};

extern "C" NiBlendQuaternionInterpolator_141c32e90* NiBlendQuaternionInterpolator_ctor_2(NiBlendQuaternionInterpolator_141c32e90* self)
{
    NiBlendInterpolator_ctor(self);
    self->vtable = &DAT_142e1ffb8;
    self->unk48 = NiInterpolator_INVALID_QUATERNION;
    self->unk4c = DAT_145c0aa4c;
    self->unk50 = DAT_145c0aa50;
    self->unk54 = DAT_145c0aa54;
    return self;
}
}   // namespace f4m_141c32f70

// @f4 0x141c32fb0
// NiBlendQuaternionInterpolator::InterpolatorIsCorrectType   niblendquaternioninterpolator.cpp:42
namespace f4m_141c32fc0 {
// NiBlendQuaternionInterpolator_InterpolatorIsCorrectType: calls virtual function 48 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c32fc0 {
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
    virtual void Unk2F();
    virtual void Unk30();  // 180
};

struct Object_141c32fc0 {
    uint64_t unk00;  // 00

    void NiBlendQuaternionInterpolator_InterpolatorIsCorrectType(Inner_141c32fc0* a_object);
};

void Object_141c32fc0::NiBlendQuaternionInterpolator_InterpolatorIsCorrectType(Inner_141c32fc0* a_object)
{
    a_object->Unk30();
}
}   // namespace f4m_141c32fc0

// @f4 0x141c33410
// CreateNS_NiBlendQuaternionInterpolator::Create   niblendquaternioninterpolator.cpp:184
namespace f4m_141c33420 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendQuaternionInterpolator_CreateObject();

void CreateNS_NiBlendQuaternionInterpolator_Create(void)
{
    NiBlendQuaternionInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c33420

// @f4 0x141c33430
// NiBlendQuaternionInterpolator::`scalar deleting destructor'
namespace f4m_141c33440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendQuaternionInterpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiBlendInterpolator_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c33440

// @f4 0x141c33490
// NiBlendQuaternionInterpolator::GetRTTI   niblendquaternioninterpolator.h:28
namespace f4m_141c334a0 {
struct NiRTTI;
extern const NiRTTI NiBlendQuaternionInterpolator_ms_RTTI;

class NiBlendQuaternionInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendQuaternionInterpolator::GetRTTI() const
{
    return &NiBlendQuaternionInterpolator_ms_RTTI;
}
}   // namespace f4m_141c334a0

// @f4 0x141c334a0
// NiBlendQuaternionInterpolator::Update   niblendquaternioninterpolator.h:44
namespace f4m_141c334b0 {
void NiInterpolator_Update();

void NiBlendQuaternionInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c334b0

// @f4 0x141c334b0
// NiBlendQuaternionInterpolator::Update   niblendquaternioninterpolator.h:46
namespace f4m_141c334c0 {
void NiInterpolator_Update_2();

void NiBlendQuaternionInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c334c0

// @f4 0x141c334c0
// NiBlendQuaternionInterpolator::Update   niblendquaternioninterpolator.h:45
namespace f4m_141c334d0 {
void NiInterpolator_Update_3();

void NiBlendQuaternionInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c334d0

// @f4 0x141c334d0
// NiBlendQuaternionInterpolator::Update   niblendquaternioninterpolator.h:47
namespace f4m_141c334e0 {
void NiInterpolator_Update_4();

void NiBlendQuaternionInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c334e0

// @f4 0x141c334e0
// NiBlendQuaternionInterpolator::Update   niblendquaternioninterpolator.h:43
namespace f4m_141c334f0 {
void NiInterpolator_Update_5();

void NiBlendQuaternionInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c334f0

// @f4 0x142af14f0
// `dynamic initializer for 'NiBlendQuaternionInterpolator::ms_RTTI''   niblendquaternioninterpolator.cpp:20
namespace f4m_142af1500 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendQuaternionInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendQuaternionInterpolator type by name.  src: STRING "NiBlendQuaternionInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendQuaternionInterpolator_ms_RTTI, "NiBlendQuaternionInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1500
