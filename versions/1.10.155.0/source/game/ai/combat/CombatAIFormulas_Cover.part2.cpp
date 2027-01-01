#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14123cc00
// CombatAIFormulas::CalcActiveCoverRanges   combataiformulas_cover.cpp:84
namespace f4m_14123cc10 {
extern const float DAT_1437206c0;
extern const float DAT_1437206f0;
extern const float DAT_1437206a8;
extern const float DAT_1437206d8;
extern const float DAT_143720738;

struct LimitData
{
    uint8_t unk000[0x1b0];
    float limit;  // 0x1b0
};

struct LimitOwner
{
    uint8_t unk00[0x50];
    LimitData* data;  // 0x50
};

// A pair of floats (x, y).
struct FloatPair
{
    float x;
    float y;
};

struct RangeSource
{
    uint8_t unk000[0x328];
    LimitOwner* limits;  // 0x328
};

void CombatAIFormulas_CalcActiveOptimalRanges(RangeSource* source, void* context, FloatPair* values);

// Maps the source's two values to a range: the upper end is clamped to [0, limit], the lower end to [minimum, upper].
void CombatAIFormulas_CalcActiveCoverRanges(RangeSource* source, void* context, FloatPair* range)
{
    if (source->limits) {
        FloatPair values = {0.0f, 0.0f};
        CombatAIFormulas_CalcActiveOptimalRanges(source, context, &values);
        float limit = source->limits->data->limit;
        float upper = values.y * DAT_1437206c0 + DAT_1437206f0;
        upper = upper > 0.0f ? upper : 0.0f;
        upper = upper < limit ? upper : limit;
        range->y = upper;
        float lower = values.x * DAT_1437206a8 + DAT_1437206d8;
        lower = lower > DAT_143720738 ? lower : DAT_143720738;
        lower = lower < upper ? lower : upper;
        range->x = lower;
    }
}
}   // namespace f4m_14123cc10
