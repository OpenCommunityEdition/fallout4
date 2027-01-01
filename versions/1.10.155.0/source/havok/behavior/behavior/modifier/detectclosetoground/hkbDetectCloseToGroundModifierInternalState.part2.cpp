#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb3b0
// hkbDetectCloseToGroundModifier::getInternalState   hkbdetectclosetogroundmodifierinternalstate.cpp:21
namespace f4m_141fcb3c0 {
// hkbDetectCloseToGroundModifier, virtual slot 17: copies the modifier's
// one-byte setting at +0x78 into the output record's byte at +0x10.
struct hkbDetectCloseToGroundModifierOutput
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbDetectCloseToGroundModifier
{
    char pad00[0x78];
    unsigned char value;

    void hkbDetectCloseToGroundModifier_getInternalState(hkbDetectCloseToGroundModifierOutput* out) const;
};

void hkbDetectCloseToGroundModifier::hkbDetectCloseToGroundModifier_getInternalState(hkbDetectCloseToGroundModifierOutput* out) const
{
    out->value = value;
}
}   // namespace f4m_141fcb3c0

// @f4 0x141fcb3c0
// hkbDetectCloseToGroundModifier::setInternalState   hkbdetectclosetogroundmodifierinternalstate.cpp:28
namespace f4m_141fcb3d0 {
// hkbDetectCloseToGroundModifier: loads the modifier's one-byte setting at 0x78 from the record's byte at +0x10.
struct hkbDetectCloseToGroundModifierRecord
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbDetectCloseToGroundModifier
{
    char pad00[0x78];
    unsigned char value;

    void hkbDetectCloseToGroundModifier_setInternalState(const hkbDetectCloseToGroundModifierRecord* in);
};

void hkbDetectCloseToGroundModifier::hkbDetectCloseToGroundModifier_setInternalState(const hkbDetectCloseToGroundModifierRecord* in)
{
    value = in->value;
}
}   // namespace f4m_141fcb3d0
