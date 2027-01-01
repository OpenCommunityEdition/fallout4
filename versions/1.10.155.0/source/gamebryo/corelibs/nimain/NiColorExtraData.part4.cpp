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
