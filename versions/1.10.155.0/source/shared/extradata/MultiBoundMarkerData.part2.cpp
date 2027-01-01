#include "f4_common.h"


// @f4 0x1400dee20
// MultiBoundMarkerData::Compare   multiboundmarkerdata.cpp:91
namespace f4m_1400dee20 {
struct FloatCompareStruct
{
    float field_00;
    float field_04;
    float field_08;
};

extern "C" bool MultiBoundMarkerData_Compare(const FloatCompareStruct* self, const FloatCompareStruct* other)
{
    if (other != nullptr &&
        self->field_00 == other->field_00 &&
        self->field_04 == other->field_04 &&
        self->field_08 == other->field_08)
    {
        return false;
    }

    return true;
}
}   // namespace f4m_1400dee20

// @f4 0x1400dee70
// MultiBoundMarkerData::IsDefault   multiboundmarkerdata.cpp:112
namespace f4m_1400dee70 {
// The "not set" sentinel component, 100.0f.
// src: reasoned name
extern "C" const float MultiBoundMarkerData_DefHalfExtents;
extern "C" const float DAT_1436d3fbc;
extern "C" const float DAT_1436d3fc0;

// Tells whether the vector still holds the sentinel value.
// src: reasoned name
bool Vector_IsUnset(const float* value)
{
    return value[0] == MultiBoundMarkerData_DefHalfExtents &&
           value[1] == DAT_1436d3fbc &&
           value[2] == DAT_1436d3fc0;
}
}   // namespace f4m_1400dee70
