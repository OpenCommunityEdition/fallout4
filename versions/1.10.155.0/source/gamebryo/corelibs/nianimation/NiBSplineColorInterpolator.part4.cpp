#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141c36800
// NiBSplineColorInterpolator::SetPoseValue   nibsplinecolorinterpolator.cpp:108
namespace f4m_141c36810 {
// Reference-counted object: the count at +0x08, DeleteThis in vtable slot 1.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// Four 32-bit values copied as a block.
struct Rect141c36810 {
    float left;
    float right;
    float top;
    float bottom;
};

// Stand-in: a cached object at +0x20, a rectangle at +0x30 and an index at +0x40.
struct Stand141c36810 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    NiRefObject* object;
    void* unk28;
    Rect141c36810 rect;
    uint32_t index;

    void NiBSplineColorInterpolator_SetPoseValue(const Rect141c36810& value);
};

void Stand141c36810::NiBSplineColorInterpolator_SetPoseValue(const Rect141c36810& value)
{
    rect.left = value.left;
    rect.right = value.right;
    rect.top = value.top;
    rect.bottom = value.bottom;
    NiRefObject* current = object;
    if (current) {
        index = 0xFFFF;
        object = 0;
        if (_InterlockedDecrement(&current->refCount) == 0)
            current->DeleteThis();
    }
}
}   // namespace f4m_141c36810

// @f4 0x141c36860
// NiBSplineColorInterpolator::GetDimension   nibsplinecolorinterpolator.cpp:91
namespace f4m_141c36870 {
// The number of values in a key on a channel: 4 for channel 0, the only one; 0 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator)
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t NiBSplineColorInterpolator_GetDimension(uint16_t channel) const;
};

uint32_t NiBSplineColorInterpolator::NiBSplineColorInterpolator_GetDimension(uint16_t channel) const
{
    if (0 == channel)
        return 4;
    return 0;
}
}   // namespace f4m_141c36870

// @f4 0x141c36880
// NiBSplineColorInterpolator::GetDegree   nibsplinecolorinterpolator.cpp:100
namespace f4m_141c36890 {
// The curve degree on a channel: cubic (3) for channel 0, the only one; 0 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator)
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t NiBSplineColorInterpolator_GetDegree(uint16_t channel) const;
};

uint32_t NiBSplineColorInterpolator::NiBSplineColorInterpolator_GetDegree(uint16_t channel) const
{
    if (0 == channel)
        return 3;
    return 0;
}
}   // namespace f4m_141c36890

// @f4 0x142af1600
// `dynamic initializer for 'NiBSplineColorInterpolator::ms_RTTI''   nibsplinecolorinterpolator.cpp:20
namespace f4m_142af1610 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineColorInterpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineColorInterpolator type by name.  src: STRING "NiBSplineColorInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineColorInterpolator_ms_RTTI, "NiBSplineColorInterpolator", &NiBSplineInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1610
