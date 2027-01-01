#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <float.h>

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
