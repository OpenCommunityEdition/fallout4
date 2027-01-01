#include "f4_common.h"


// @f4 0x1402f08d0
// BGSMod::Property::CompareEQ<float>   bgsmod_bridge.cpp:33
namespace f4m_1402f08e0 {
struct FloatHolder
{
    int unk00;
    int unk04;
    float component;
};

bool BGSMod_Property_CompareEQ(FloatHolder* a, FloatHolder* b)
{
    return b->component == a->component;
}
}   // namespace f4m_1402f08e0

// @f4 0x1402f08f0
// BGSMod::Property::CompareNE<float>   bgsmod_bridge.cpp:40
namespace f4m_1402f0900 {
struct FloatHolder
{
    int unk00;
    int unk04;
    float component;
};

bool BGSMod_Property_CompareNE(FloatHolder* a, FloatHolder* b)
{
    return b->component != a->component;
}
}   // namespace f4m_1402f0900

// @f4 0x1402f0950
// BGSMod::Property::CompareWithin<float>   bgsmod_bridge.cpp:75
namespace f4m_1402f0960 {
// src: reasoned — tests the point's third coordinate against an inclusive
// interval.
bool IsPointHeightInRange(const float *point, const void *bounds) {
  const uint8_t *data = static_cast<const uint8_t *>(bounds);
  return point[2] >= *reinterpret_cast<const float *>(data + 8) &&
         point[2] <= *reinterpret_cast<const float *>(data + 0x28);
}
}   // namespace f4m_1402f0960
