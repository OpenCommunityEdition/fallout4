#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1412416a0
// CombatAIFormulas::CalcActiveOptimalRanges   combataiformulas_rangedmovement.cpp:188
namespace f4m_1412416b0 {
extern float DAT_14371ebd8;
extern float DAT_14371ebf0;
extern float DAT_14371ec08;
extern float DAT_14371ec20;
extern float DAT_14371ec38;
extern float DAT_14371ec50;
extern float DAT_14371ec68;
extern float DAT_14371ec80;
extern float DAT_14371ec98;
extern float DAT_14371ecb0;

float CombatAIFormulas_Interpolate(float value, float a, float b, float c);

struct Unknown1412416b0Point {
    float x;
    float y;
    float z;
};

struct Unknown1412416b0Range {
    float low;
    float high;
};

struct Unknown1412416b0Data {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    float unk1B0;
    float unk1B4;
    float unk1B8;
    float unk1BC;
    float unk1C0;
    uint32_t unk1C4;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint32_t unk1D8;
    float unk1DC;
};

struct Unknown1412416b0Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Unknown1412416b0Data* unk50;
};

inline float Unknown1412416b0Max(float a, float b)
{
    return a > b ? a : b;
}

inline float Unknown1412416b0Min(float a, float b)
{
    return a < b ? a : b;
}

class Unknown1412416b0 {
public:
    float CombatAIFormulas_CalcOffensiveMultOffset();

    float GetLimit() const
    {
        if (unk328) {
            Unknown1412416b0Data* data = unk328->unk50;
            return Unknown1412416b0Min(data->unk1B0, data->unk1DC);
        }
        return FLT_MAX;
    }

    void CombatAIFormulas_CalcActiveOptimalRanges(const Unknown1412416b0Point* point, Unknown1412416b0Range* range);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    float unkD8;
    uint32_t unkDC;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    Unknown1412416b0Holder* unk328;
};

// Works out the height range from the holder's data and the point's height, then clamps it to the limit.
void Unknown1412416b0::CombatAIFormulas_CalcActiveOptimalRanges(const Unknown1412416b0Point* point, Unknown1412416b0Range* range)
{
    if (unk328) {
        Unknown1412416b0Data* data = unk328->unk50;
        float low = CombatAIFormulas_Interpolate(CombatAIFormulas_CalcOffensiveMultOffset(), DAT_14371ebd8, DAT_14371ebf0, DAT_14371ec08);
        low = Unknown1412416b0Max(low, Unknown1412416b0Max(DAT_14371ec20 + data->unk1BC, data->unk1C0));
        float top = Unknown1412416b0Max(data->unk1B0 - DAT_14371ecb0, data->unk1C0);
        low = Unknown1412416b0Max(low, (point->z - unkD8) * DAT_14371ec98);
        low = Unknown1412416b0Min(low, top);
        float high = Unknown1412416b0Min(DAT_14371ec50 + data->unk1B8, DAT_14371ec80);
        range->high = high;
        float value = Unknown1412416b0Max(data->unk1B4 - DAT_14371ec38 - low, 0.0f) * DAT_14371ec68 + low;
        value = Unknown1412416b0Min(value, high);
        range->low = value;
        high = Unknown1412416b0Min(high, GetLimit());
        range->high = high;
        range->low = Unknown1412416b0Min(value, high);
    }
}
}   // namespace f4m_1412416b0
