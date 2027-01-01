#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"
#include <new>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141bd0e70
// NiColorExtraData::CopyMembers   nicolorextradata.cpp:54
namespace f4m_141bd0e80 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

void NiExtraData_CopyMembers();

void NiColorExtraData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	apArg1->u20 = apThis->u20;
	unsigned int v0 = apThis->u24;
	apArg1->u24 = v0;
}
}   // namespace f4m_141bd0e80

// @f4 0x141bd10d0
// NiColorExtraData::NiColorExtraData   nicolorextradata.cpp:29
namespace f4m_141bd10e0 {
// src: PC_PDB_2019 0x141bd10e0 (declaration types; members are read and written at byte offsets)
// NiColorExtraData::NiColorExtraData(class NiColor) (symbols file)

// src: RTTI
class NiColor
{
public:
    float r;
    float g;
    float b;
};

// src: RTTI
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f)
        : r(fR), g(fG), b(fB), a(fA)
    {
    }
};

// src: RTTI
class NiExtraData
{
public:
    NiExtraData();
    virtual ~NiExtraData();

    uint32_t unk08;
    void* m_kName;
};

// src: RTTI
class NiColorExtraData : public NiExtraData
{
public:
    NiColorExtraData(NiColor kColor);
    virtual ~NiColorExtraData();

    void SetValue(const NiColor kColor)
    {
        m_kColor.r = kColor.r;
        m_kColor.g = kColor.g;
        m_kColor.b = kColor.b;
        m_kColor.a = 1.0f;
    }

    NiColorA m_kColor;
};

NiColorExtraData::NiColorExtraData(NiColor kColor)
{
    SetValue(kColor);
}
}   // namespace f4m_141bd10e0

// @f4 0x141bd1190
// NiColorExtraData::NiColorExtraData   nicolorextradata.inl:18
namespace f4m_141bd11a0 {
uint64_t NiExtraData_ctor();

extern unsigned char DAT_142e19d28[];
extern uint32_t NiColorA_BLACK;
extern uint32_t DAT_143848cb4;
extern uint32_t DAT_143848cb8;
extern uint32_t DAT_143848cbc;

uint64_t NiColorExtraData_ctor(uint64_t arg1)
{
    NiExtraData_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e19d28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    const uint32_t value5 = NiColorA_BLACK;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value5;
    const uint32_t value7 = DAT_143848cb4;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value7;
    const uint32_t value9 = DAT_143848cb8;
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value9;
    const uint32_t value11 = DAT_143848cbc;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value11;
    return arg1;
}
}   // namespace f4m_141bd11a0

// @f4 0x142aefed0
// `dynamic initializer for 'NiColorExtraData::ms_RTTI''   nicolorextradata.cpp:19
namespace f4m_142aefee0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiColorExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorExtraData type by name.  src: STRING "NiColorExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiColorExtraData_ms_RTTI, "NiColorExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142aefee0
