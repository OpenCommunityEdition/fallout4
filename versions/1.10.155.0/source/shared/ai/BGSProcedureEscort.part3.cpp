#include "f4_common.h"


// @f4 0x1406d1930
// BSPathingGoal::SetGoalRadius   bspathinggoal.h:106
namespace f4m_1406d1940 {
extern "C" float DAT_142c48d68;

struct FUN_1406d1940_Param {
    uint8_t unk00[0x44];
    float targetField;
};

void BSPathingGoal_SetGoalRadius(FUN_1406d1940_Param* self, float val)
{
    if (val <= 0.0f)
    {
        self->targetField = DAT_142c48d68;
    }
    else
    {
        self->targetField = val;
    }
}
}   // namespace f4m_1406d1940

// @f4 0x1406d19a0
// BSPathingRequest::SetTargetRadius   bspathingrequest.h:156
namespace f4m_1406d19b0 {
extern "C" float DAT_142c48d68;

struct FUN_1406d19b0_Param {
    uint8_t unk00[0x8c];
    float targetField;
};

void BSPathingRequest_SetTargetRadius(FUN_1406d19b0_Param* self, float val)
{
    if (val <= 0.0f)
    {
        self->targetField = DAT_142c48d68;
    }
    else
    {
        self->targetField = val;
    }
}
}   // namespace f4m_1406d19b0
