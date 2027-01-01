#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"
#include <new>

// @f4 0x141c31aa0
// NiBlendColorInterpolator::CopyMembers   niblendcolorinterpolator.cpp:145
namespace f4m_141c31ab0 {
class NiCloningProcess;

// src: reasoned - Gamebryo-style CopyMembers: base members first, then this class's five fields.
class ClonedObject
{
public:
	void NiBlendInterpolator_CopyMembers(ClonedObject* a_dest, NiCloningProcess& a_cloning);  // base CopyMembers
	void NiBlendColorInterpolator_CopyMembers(ClonedObject* a_dest, NiCloningProcess& a_cloning);

	uint8_t  unk00[0x48];
	float    value48;  // 48
	float    value4C;  // 4C
	float    value50;  // 50
	float    value54;  // 54
	bool     flag58;   // 58
};

void ClonedObject::NiBlendColorInterpolator_CopyMembers(ClonedObject* a_dest, NiCloningProcess& a_cloning)
{
	NiBlendInterpolator_CopyMembers(a_dest, a_cloning);
	a_dest->value48 = value48;
	a_dest->value4C = value4C;
	a_dest->value50 = value50;
	a_dest->value54 = value54;
	a_dest->flag58 = flag58;
}
}   // namespace f4m_141c31ab0

// @f4 0x141c31b70
// NiBlendColorInterpolator::LinkObject   niblendcolorinterpolator.cpp:171
namespace f4m_141c31b80 {
// src: PC_PDB_2019 0x141c31b80
class NiStream;

// src: PC_PDB_2019 0x141c29d10
class NiBlendInterpolator
{
public:
    virtual void LinkObject(NiStream& kStream);
};

class NiBlendColorInterpolator : public NiBlendInterpolator
{
public:
    virtual void LinkObject(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c31b80
void NiBlendColorInterpolator::LinkObject(NiStream& kStream)
{
    NiBlendInterpolator::LinkObject(kStream);
}
}   // namespace f4m_141c31b80

// @f4 0x141c31b80
// NiBlendColorInterpolator::RegisterStreamables   niblendcolorinterpolator.cpp:176
namespace f4m_141c31b90 {
void NiBlendInterpolator_RegisterStreamables();

void NiBlendColorInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace f4m_141c31b90

// @f4 0x141c31b90
// NiBlendColorInterpolator::SaveBinary   niblendcolorinterpolator.cpp:181
namespace f4m_141c31ba0 {
// Writes a blend color interpolator: its base class's data, then its color value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void NiColorA_SaveBinary(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator
{
public:
    void NiBlendInterpolator_SaveBinary(NiStream& stream);   // NiBlendInterpolator::SaveBinary, the base class's own

    unsigned char unknown000[0x48];
};

// src: RTTI (NiBlendColorInterpolator); the value field as the NIF format names it (NifTools nif.xml).
class NiBlendColorInterpolator : public NiBlendInterpolator
{
public:
    void NiBlendColorInterpolator_SaveBinary(NiStream& stream);

    NiColorA value;
};

void NiBlendColorInterpolator::NiBlendColorInterpolator_SaveBinary(NiStream& stream)
{
    NiBlendInterpolator::NiBlendInterpolator_SaveBinary(stream);
    value.NiColorA_SaveBinary(stream);
}
}   // namespace f4m_141c31ba0

// @f4 0x141c31d20
// NiBlendColorInterpolator::NiBlendColorInterpolator   niblendcolorinterpolator.cpp:28
namespace f4m_141c31d30 {
extern "C" void NiBlendInterpolator_ctor(void* self);
extern "C" void* DAT_142e1fb78;
extern "C" uint32_t NiInterpolator_INVALID_COLORA;
extern "C" uint32_t DAT_14384aa74;
extern "C" uint32_t DAT_14384aa78;
extern "C" uint32_t DAT_14384aa7c;

struct NiBlendColorInterpolator_141c31d30 {
    void* vtable;
    uint8_t unk08[0x40];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint8_t unk58;
};

extern "C" NiBlendColorInterpolator_141c31d30* NiBlendColorInterpolator_ctor(NiBlendColorInterpolator_141c31d30* self)
{
    NiBlendInterpolator_ctor(self);
    self->vtable = &DAT_142e1fb78;
    self->unk48 = NiInterpolator_INVALID_COLORA;
    self->unk4c = DAT_14384aa74;
    self->unk50 = DAT_14384aa78;
    self->unk54 = DAT_14384aa7c;
    self->unk58 = 0;
    return self;
}
}   // namespace f4m_141c31d30

// @f4 0x141c31d70
// NiBlendColorInterpolator::Update   niblendcolorinterpolator.cpp:117
namespace f4m_141c31d80 {
class NiObjectNET;
struct NiColorA;

// src: RTTI (.?AVNiBlendColorInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendColorInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool NiBlendColorInterpolator_StoreSingleValue(NiBlendColorInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiColorA& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendColorInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendColorInterpolator_BlendValues(NiBlendColorInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiColorA& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 41, overridden by NiBlendColorInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendColorInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiColorA& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = NiBlendColorInterpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendColorInterpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace f4m_141c31d80

// @f4 0x141c31df0
// NiBlendColorInterpolator::IsColorAValueSupported   niblendcolorinterpolator.cpp:37
namespace f4m_141c31e00 {
class NiBlendColorInterpolator;

bool NiBlendColorInterpolator_IsColorAValueSupported(const NiBlendColorInterpolator*)
{
    return true;
}
}   // namespace f4m_141c31e00

// @f4 0x141c31e00
// NiBlendColorInterpolator::NiBlendColorInterpolator   niblendcolorinterpolator.cpp:33
namespace f4m_141c31e10 {
extern "C" void NiBlendInterpolator_ctor_2(void* self);
extern "C" void* DAT_142e1fb78;
extern "C" uint32_t NiInterpolator_INVALID_COLORA;
extern "C" uint32_t DAT_14384aa74;
extern "C" uint32_t DAT_14384aa78;
extern "C" uint32_t DAT_14384aa7c;

struct NiBlendColorInterpolator_141c31d30 {
    void* vtable;
    uint8_t unk08[0x40];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint8_t unk58;
};

extern "C" NiBlendColorInterpolator_141c31d30* NiBlendColorInterpolator_ctor_2(NiBlendColorInterpolator_141c31d30* self)
{
    NiBlendInterpolator_ctor_2(self);
    self->vtable = &DAT_142e1fb78;
    self->unk48 = NiInterpolator_INVALID_COLORA;
    self->unk4c = DAT_14384aa74;
    self->unk50 = DAT_14384aa78;
    self->unk54 = DAT_14384aa7c;
    self->unk58 = 0;
    return self;
}
}   // namespace f4m_141c31e10

// @f4 0x141c31e50
// NiBlendColorInterpolator::InterpolatorIsCorrectType   niblendcolorinterpolator.cpp:43
namespace f4m_141c31e60 {
// NiBlendColorInterpolator_InterpolatorIsCorrectType: calls virtual function 50 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c31e60 {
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();  // 190
};

struct Object_141c31e60 {
    uint64_t unk00;  // 00

    void NiBlendColorInterpolator_InterpolatorIsCorrectType(Inner_141c31e60* a_object);
};

void Object_141c31e60::NiBlendColorInterpolator_InterpolatorIsCorrectType(Inner_141c31e60* a_object)
{
    a_object->Unk32();
}
}   // namespace f4m_141c31e60

// @f4 0x141c32180
// CreateNS_NiBlendColorInterpolator::Create   niblendcolorinterpolator.cpp:156
namespace f4m_141c32190 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendColorInterpolator_CreateObject();

void CreateNS_NiBlendColorInterpolator_Create(void)
{
    NiBlendColorInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c32190

// @f4 0x141c32220
// NiBlendColorInterpolator::`scalar deleting destructor'
namespace f4m_141c32230 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendColorInterpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c32230

// @f4 0x141c32280
// NiBlendColorInterpolator::GetRTTI   niblendcolorinterpolator.h:27
namespace f4m_141c32290 {
struct NiRTTI;
extern const NiRTTI NiBlendColorInterpolator_ms_RTTI;

class NiBlendColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendColorInterpolator::GetRTTI() const
{
    return &NiBlendColorInterpolator_ms_RTTI;
}
}   // namespace f4m_141c32290

// @f4 0x141c32290
// NiBlendColorInterpolator::Update   niblendcolorinterpolator.h:43
namespace f4m_141c322a0 {
void NiInterpolator_Update();

void NiBlendColorInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c322a0

// @f4 0x141c322a0
// NiBlendColorInterpolator::Update   niblendcolorinterpolator.h:44
namespace f4m_141c322b0 {
void NiInterpolator_Update_2();

void NiBlendColorInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c322b0

// @f4 0x141c322b0
// NiBlendColorInterpolator::Update   niblendcolorinterpolator.h:45
namespace f4m_141c322c0 {
void NiInterpolator_Update_3();

void NiBlendColorInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c322c0

// @f4 0x141c322c0
// NiBlendColorInterpolator::Update   niblendcolorinterpolator.h:46
namespace f4m_141c322d0 {
void NiInterpolator_Update_4();

void NiBlendColorInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c322d0

// @f4 0x141c322d0
// NiBlendColorInterpolator::Update   niblendcolorinterpolator.h:42
namespace f4m_141c322e0 {
void NiInterpolator_Update_5();

void NiBlendColorInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c322e0

// @f4 0x142af14b0
// `dynamic initializer for 'NiBlendColorInterpolator::ms_RTTI''   niblendcolorinterpolator.cpp:21
namespace f4m_142af14c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendColorInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendColorInterpolator type by name.  src: STRING "NiBlendColorInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendColorInterpolator_ms_RTTI, "NiBlendColorInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af14c0
