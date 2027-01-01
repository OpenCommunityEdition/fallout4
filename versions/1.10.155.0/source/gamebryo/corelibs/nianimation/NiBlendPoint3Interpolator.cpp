#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x141c323f0
// NiBlendPoint3Interpolator::CopyMembers   niblendpoint3interpolator.cpp:146
namespace f4m_141c32400 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned char u54;
};

struct Arg1
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned char u54;
};

void NiBlendInterpolator_CopyMembers();

void NiBlendPoint3Interpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBlendInterpolator_CopyMembers();
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	unsigned char v0 = apThis->u54;
	apArg1->u54 = (unsigned char)v0;
}
}   // namespace f4m_141c32400

// @f4 0x141c324a0
// NiBlendPoint3Interpolator::LinkObject   niblendpoint3interpolator.cpp:171
namespace f4m_141c324b0 {
void NiBlendInterpolator_LinkObject();

void NiBlendPoint3Interpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c324b0

// @f4 0x141c324b0
// NiBlendPoint3Interpolator::RegisterStreamables   niblendpoint3interpolator.cpp:176
namespace f4m_141c324c0 {
void NiBlendInterpolator_RegisterStreamables();

void NiBlendPoint3Interpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace f4m_141c324c0

// @f4 0x141c324c0
// NiBlendPoint3Interpolator::SaveBinary   niblendpoint3interpolator.cpp:181
namespace f4m_141c324d0 {
extern "C" {
    void NiBlendInterpolator_SaveBinary(void* param1, void* param2);
    void NiPoint3_SaveBinary(void* param1, void* param2);
}

void NiBlendPoint3Interpolator_SaveBinary(void* param_rcx, void* param_rdx) {
    void* rbx = param_rcx;
    void* rdi = param_rdx;

    NiBlendInterpolator_SaveBinary(rbx, rdi);

    void* arg_rcx = (uint8_t*)rbx + 0x48;
    void* arg_rdx = rdi;

    NiPoint3_SaveBinary(arg_rcx, arg_rdx);
}
}   // namespace f4m_141c324d0

// @f4 0x141c32630
// NiBlendPoint3Interpolator::NiBlendPoint3Interpolator   niblendpoint3interpolator.cpp:28
namespace f4m_141c32640 {
class NiBlendInterpolator_FUN_141c2a960
{
public:
    NiBlendInterpolator_FUN_141c2a960() throw();
    virtual ~NiBlendInterpolator_FUN_141c2a960() throw();

    char pad08[0x48 - 8];
};

struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

extern NiPoint3 NiInterpolator_INVALID_POINT3;  // NiPoint3::INVALID_POINT

class NiBlendPoint3Interpolator : public NiBlendInterpolator_FUN_141c2a960
{
public:
    NiBlendPoint3Interpolator() throw();
    virtual ~NiBlendPoint3Interpolator() throw();

    NiPoint3 m_kPoint3Value;    // 0x48
    bool m_bValidValue;         // 0x54
};

NiBlendPoint3Interpolator::NiBlendPoint3Interpolator() throw()
    : m_kPoint3Value(NiInterpolator_INVALID_POINT3), m_bValidValue(false)
{
}
}   // namespace f4m_141c32640

// @f4 0x141c32690
// NiBlendPoint3Interpolator::Update   niblendpoint3interpolator.cpp:117
namespace f4m_141c326a0 {
class NiObjectNET;
struct NiPoint3;

// src: RTTI (.?AVNiBlendPoint3Interpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendPoint3InterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool NiBlendPoint3Interpolator_StoreSingleValue(NiBlendPoint3InterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiPoint3& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendPoint3InterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendPoint3Interpolator_BlendValues(NiBlendPoint3InterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiPoint3& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 42, overridden by NiBlendPoint3Interpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendPoint3InterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiPoint3& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = NiBlendPoint3Interpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendPoint3Interpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace f4m_141c326a0

// @f4 0x141c32710
// NiBlendPoint3Interpolator::IsPoint3ValueSupported   niblendpoint3interpolator.cpp:37
namespace f4m_141c32720 {
class NiBlendPoint3Interpolator;

bool NiBlendPoint3Interpolator_IsPoint3ValueSupported(const NiBlendPoint3Interpolator*)
{
    return true;
}
}   // namespace f4m_141c32720

// @f4 0x141c32720
// NiBlendPoint3Interpolator::NiBlendPoint3Interpolator   niblendpoint3interpolator.cpp:33
namespace f4m_141c32730 {
// src: PC_PDB_2019 0x141c32730 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class NiBlendInterpolator
{
protected:
    NiBlendInterpolator();
    virtual ~NiBlendInterpolator();
    uint8_t pad08[0x40];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

extern NiPoint3 NiInterpolator_INVALID_POINT3;

class NiBlendPoint3Interpolator : public NiBlendInterpolator
{
public:
protected:
    NiBlendPoint3Interpolator();

public:
    NiPoint3 m_kPoint3Value;   // 48 NiPoint3
    bool m_bValidValue;   // 54
};

NiBlendPoint3Interpolator::NiBlendPoint3Interpolator()
    : NiBlendInterpolator(), m_kPoint3Value(NiInterpolator_INVALID_POINT3), m_bValidValue(false)
{
}
}   // namespace f4m_141c32730

// @f4 0x141c32780
// NiBlendPoint3Interpolator::InterpolatorIsCorrectType   niblendpoint3interpolator.cpp:43
namespace f4m_141c32790 {
// NiBlendPoint3Interpolator_InterpolatorIsCorrectType: calls virtual function 49 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c32790 {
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
    virtual void Unk31();  // 188
};

struct Object_141c32790 {
    uint64_t unk00;  // 00

    void NiBlendPoint3Interpolator_InterpolatorIsCorrectType(Inner_141c32790* a_object);
};

void Object_141c32790::NiBlendPoint3Interpolator_InterpolatorIsCorrectType(Inner_141c32790* a_object)
{
    a_object->Unk31();
}
}   // namespace f4m_141c32790

// @f4 0x141c32a70
// CreateNS_NiBlendPoint3Interpolator::Create   niblendpoint3interpolator.cpp:157
namespace f4m_141c32a80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendPoint3Interpolator_CreateObject();

void CreateNS_NiBlendPoint3Interpolator_Create(void)
{
    NiBlendPoint3Interpolator_CreateObject();
    return;
}
}   // namespace f4m_141c32a80

// @f4 0x141c32a90
// NiBlendPoint3Interpolator::`scalar deleting destructor'
namespace f4m_141c32aa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendPoint3Interpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c32aa0

// @f4 0x141c32af0
// NiBlendPoint3Interpolator::GetRTTI   niblendpoint3interpolator.h:27
namespace f4m_141c32b00 {
struct NiRTTI;
extern const NiRTTI NiBlendPoint3Interpolator_ms_RTTI;

class NiBlendPoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendPoint3Interpolator::GetRTTI() const
{
    return &NiBlendPoint3Interpolator_ms_RTTI;
}
}   // namespace f4m_141c32b00

// @f4 0x141c32b00
// NiBlendPoint3Interpolator::Update   niblendpoint3interpolator.h:43
namespace f4m_141c32b10 {
void NiInterpolator_Update();

void NiBlendPoint3Interpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c32b10

// @f4 0x141c32b10
// NiBlendPoint3Interpolator::Update   niblendpoint3interpolator.h:45
namespace f4m_141c32b20 {
void NiInterpolator_Update_2();

void NiBlendPoint3Interpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c32b20

// @f4 0x141c32b20
// NiBlendPoint3Interpolator::Update   niblendpoint3interpolator.h:44
namespace f4m_141c32b30 {
void NiInterpolator_Update_3();

void NiBlendPoint3Interpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c32b30

// @f4 0x141c32b30
// NiBlendPoint3Interpolator::Update   niblendpoint3interpolator.h:46
namespace f4m_141c32b40 {
void NiInterpolator_Update_4();

void NiBlendPoint3Interpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c32b40

// @f4 0x141c32b40
// NiBlendPoint3Interpolator::Update   niblendpoint3interpolator.h:42
namespace f4m_141c32b50 {
void NiInterpolator_Update_5();

void NiBlendPoint3Interpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c32b50

// @f4 0x142af14d0
// `dynamic initializer for 'NiBlendPoint3Interpolator::ms_RTTI''   niblendpoint3interpolator.cpp:21
namespace f4m_142af14e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendPoint3Interpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendPoint3Interpolator type by name.  src: STRING "NiBlendPoint3Interpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendPoint3Interpolator_ms_RTTI, "NiBlendPoint3Interpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af14e0
