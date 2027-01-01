#include "f4_common.h"


// @f4 0x14192d1b0
// hkpStiffSpringConstraintData::isValid   hkpstiffspringconstraintdata.cpp:44
namespace f4m_14192d1c0 {
struct Range_14192d1c0
{
    uint8_t unk00[0x64];
    float low;   
    float high;  
};

bool* hkpStiffSpringConstraintData_isValid(Range_14192d1c0* range, bool* result)
{
    float low = range->low;
    if (low > 0.0f && low <= range->high)
        *result = true;
    else
        *result = false;
    return result;
}
}   // namespace f4m_14192d1c0
