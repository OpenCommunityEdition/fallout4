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

// @f4 0x14123ce90
// CombatAIFormulas::CalcCoverBlindFireChance   combataiformulas_cover.cpp:167
namespace f4m_14123cea0 {
// Computes a value from CombatAIFormulas_CalcDefensiveMultOffset, reshapes it with CombatAIFormulas_Interpolate and three settings, and scales it down when
// the linked record's timestamp (+0x328 -> +0x48 -> +0x5c) is more recent than a settings window. Real name unknown.

extern float DAT_143720b88;   // setting
extern float DAT_143720ba0;   // setting
extern float DAT_143720bb8;   // setting
extern float DAT_143720bd0;   // recent window
extern float DAT_143720be8;   // recent multiplier
extern float AITimer_fTimer;   // current game time

struct TimeStamp
{
    float time;
};

struct TimedRecord
{
    char unk00[0x5c];
    TimeStamp stamp;      // 5c
};

struct TimedLink
{
    char unk00[0x48];
    TimedRecord* record;  // 48
};

float CombatAIFormulas_Interpolate(float value, float a, float b, float c);

struct Scored14123cea0
{
    float CombatAIFormulas_CalcDefensiveMultOffset();
    float CombatAIFormulas_CalcCoverBlindFireChance();

    char unk000[0x328];
    TimedLink* link;      // 328
};

float Scored14123cea0::CombatAIFormulas_CalcCoverBlindFireChance()
{
    float result = CombatAIFormulas_Interpolate(CombatAIFormulas_CalcDefensiveMultOffset(), DAT_143720b88, DAT_143720ba0, DAT_143720bb8);
    if (link) {
        TimeStamp stamp = link->record->stamp;
        if (AITimer_fTimer - stamp.time < DAT_143720bd0)
            result *= DAT_143720be8;
    }
    return result;
}
}   // namespace f4m_14123cea0
