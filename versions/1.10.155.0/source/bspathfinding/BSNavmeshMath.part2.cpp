#include "f4_common.h"
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424c4de0
// BSNavmeshMath::GetInnerAngle   bsnavmeshmath.cpp:646
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424c4df0 {
#define NIPOINT3_SPECIAL_MEMBERS

extern "C" float acosf(float);
extern "C" float sqrtf(float);
extern const float RAD_TO_DEG_f; // RAD_TO_DEG

class BSNavmeshMath
{
public:
    static float GetInnerAngle(const NiPoint3& aVCenter, const NiPoint3& aV1, const NiPoint3& aV2);
};

// src: PC_PDB_2019 0x1424c4df0
float BSNavmeshMath::GetInnerAngle(const NiPoint3& aVCenter, const NiPoint3& aV1, const NiPoint3& aV2)
{
    const NiPoint3 first(aV1.x - aVCenter.x, aV1.y - aVCenter.y, aV1.z - aVCenter.z);
    const NiPoint3 second(aV2.x - aVCenter.x, aV2.y - aVCenter.y, aV2.z - aVCenter.z);
    // Q14: The first squared length sums Y before X; the second sums X before Y.
    const float firstLength = sqrtf(first.y * first.y + first.x * first.x + first.z * first.z);
    const float secondLength = sqrtf(second.x * second.x + second.y * second.y + second.z * second.z);
    const float dot = first.x * second.x + first.y * second.y + first.z * second.z;
    float cosine = dot / (firstLength * secondLength);
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    return acosf(cosine) * RAD_TO_DEG_f;
}
}   // namespace f4m_1424c4df0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
