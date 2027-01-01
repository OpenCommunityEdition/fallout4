#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x142567950
// IPathFollowerStateUtils::GetDistanceToParameter   ipathfollowerstate.cpp:105
namespace f4m_142567960 {
extern const float DAT_142c48d68;  // the "to the end" marker

float BSPathingSolution_ComputeDistanceBetweenParameters(void* path, float start, float end);

// Measures the path (+0x28) from the position at +0x48 to `end` (BSPathingSolution_ComputeDistanceBetweenParameters); the marker DAT_142c48d68 means its
// last point. Returns 0 when the position is already past the end.
float IPathFollowerStateUtils_GetDistanceToParameter(char* object, float end)
{
    char* path = *reinterpret_cast<char**>(object + 0x28);
    if (end == DAT_142c48d68) {
        end = static_cast<float>(*reinterpret_cast<uint32_t*>(path + 0xA0) - 1);
    }
    float start = *reinterpret_cast<float*>(object + 0x48);
    if (start < end) {
        return BSPathingSolution_ComputeDistanceBetweenParameters(*reinterpret_cast<char**>(object + 0x28), start, end);
    }
    return 0.0f;
}
}   // namespace f4m_142567960
