#include "f4_common.h"


// @f4 0x140723b40
// PatrolRefData::Compare   packagedatapatrol.cpp:175
namespace f4m_140723b50 {
extern "C" bool PackageEventAction_Compare(void* self, void* other);

extern "C" bool PatrolRefData_Compare(void* self, void* other)
{
    uint8_t* a = reinterpret_cast<uint8_t*>(self);
    uint8_t* b = reinterpret_cast<uint8_t*>(other);
    if (PackageEventAction_Compare(a + 8, b + 8)) {
        return true;
    }
    float lhs = *reinterpret_cast<float*>(a);
    float rhs = *reinterpret_cast<float*>(b);
    if (lhs != rhs) {
        return true;
    }
    return false;
}
}   // namespace f4m_140723b50
