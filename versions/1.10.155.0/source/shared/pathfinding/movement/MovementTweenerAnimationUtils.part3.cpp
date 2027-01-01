#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140285ae0
// MovementTweenerAnimationUtils::GetAnimationMovementData   movementtweeneranimationutils.cpp:143
namespace f4m_140285af0 {
extern "C" float DAT_1438a52f8;

struct TESObjectREFR;
namespace AnimationSystemUtils
{
	struct UtilsClipData;
}
template <typename T>
struct BSScrapArray;

struct NiPoint3A
{
	float x;
	float y;
	float z;
	float pad;
};

struct IdleMovementData
{
	NiPoint3A Translation;
	NiPoint3A Rotation;
	NiPoint3A StartVelocity;
	NiPoint3A EndVelocity;
	NiPoint3A StartRotSpeed;
	NiPoint3A EndRotSpeed;
	NiPoint3A AverageRotSpeed;
	NiPoint3A TranslationUntilAllowRotation;
	NiPoint3A VelocityAtAllowRotation;
	NiPoint3A RotSpeedAtAllowRotation;
	float fDuration;
	float fTweenStart;
	float fTweenEnd;
	float fRotationTweenStart;
	float fRotationTweenEnd;
	float SyncAnimTimes[4];
	bool bUsesAllowRotation;
};

extern "C" float TESObjectREFR_GetScale(TESObjectREFR const* object);
extern "C" bool AnimationSystemUtils_GetAnimationEndpoint(float scale, BSScrapArray<AnimationSystemUtils::UtilsClipData> const& clips,
	NiPoint3A* translation, NiPoint3A* rotation, float* endTime,
	NiPoint3A* startVelocity, NiPoint3A* endVelocity,
	NiPoint3A* startRotSpeed, NiPoint3A* endRotSpeed);
extern "C" bool GetAnimationAverageRotationSpeed(BSScrapArray<AnimationSystemUtils::UtilsClipData> const& clips,
	NiPoint3A* rotation, float endTime, NiPoint3A* averageRotSpeed);
extern "C" void GetSplitAnimationTweenerData_f(BSScrapArray<AnimationSystemUtils::UtilsClipData> const* clips,
	float endTime, float* tweenStart, float* tweenEnd, float* rotationTweenStart,
	float* rotationTweenEnd, float (*syncAnimTimes)[4], bool* usesAllowRotation,
	NiPoint3A* translationUntilAllowRotation, NiPoint3A* velocityAtAllowRotation,
	NiPoint3A* rotSpeedAtAllowRotation);

namespace MovementTweenerAnimationUtils
{

bool GetAnimationMovementData(TESObjectREFR const& object,
	BSScrapArray<AnimationSystemUtils::UtilsClipData> const& clips,
	IdleMovementData& out, bool requireTweenability) // src: PC_PDB_2019 0x140285af0
{
	float* endTime = &out.fDuration;

	bool ok = AnimationSystemUtils_GetAnimationEndpoint(TESObjectREFR_GetScale(&object), clips, &out.Translation, &out.Rotation,
		endTime, &out.StartVelocity, &out.EndVelocity,
		&out.StartRotSpeed, &out.EndRotSpeed)
		&& GetAnimationAverageRotationSpeed(clips, &out.Rotation, *endTime, &out.AverageRotSpeed)
		&& !(requireTweenability && DAT_1438a52f8 >= *endTime);
	if (ok)
	{
		GetSplitAnimationTweenerData_f(&clips, *endTime, &out.fTweenStart, &out.fTweenEnd,
			&out.fRotationTweenStart, &out.fRotationTweenEnd,
			&out.SyncAnimTimes, &out.bUsesAllowRotation,
			&out.TranslationUntilAllowRotation, &out.VelocityAtAllowRotation,
			&out.RotSpeedAtAllowRotation);
	}
	return ok;
}

} // namespace MovementTweenerAnimationUtils
}   // namespace f4m_140285af0

// @f4 0x140286010
// `anonymous namespace'::GetSplitAnimationTweenerData   movementtweeneranimationutils.cpp:93
namespace f4m_140286020 {
struct UnkValueReader_140286020;
// A value name: one pointer-sized handle.
struct UnkValueKey_140286020
{
    const char* name;                  // 00
};
struct UnkScaledValue_140286020;

// The object whose embedded key names the scale value.
struct UnkScaleSource_140286020
{
    uint64_t unk00;                    // 00
    UnkValueKey_140286020 key;         // 08
};

extern UnkValueKey_140286020 FixedStrings_strTweenStartEvent;
extern UnkValueKey_140286020 FixedStrings_strTweenEndEvent;
extern UnkValueKey_140286020 FixedStrings_strTweenRotateStartEvent;
extern UnkValueKey_140286020 FixedStrings_strTweenRotateEndEvent;
extern UnkValueKey_140286020 FixedStrings_strSyncFootLeftEvent;
extern UnkValueKey_140286020 FixedStrings_strSyncFootRightEvent;
extern UnkValueKey_140286020 FixedStrings_strSecondSyncFootLeftEvent;
extern UnkValueKey_140286020 FixedStrings_strSecondSyncFootRightEvent;
extern const float DAT_1438a52f8;

bool AnimationSystemUtils_GetEventTimeFromClipData(UnkValueReader_140286020* reader, UnkValueKey_140286020* key, void* value, int32_t flags);
UnkScaleSource_140286020* AnimationSystemUtils_QAllowRotationEvent();
void AnimationSystemUtils_GetTranslationFromClipData(UnkValueReader_140286020* reader, float scale, UnkScaledValue_140286020* value);
void AnimationSystemUtils_GetVelocityFromClipData(UnkValueReader_140286020* reader, float scale, UnkScaledValue_140286020* value);
void AnimationSystemUtils_GetRotSpeedFromClipData(UnkValueReader_140286020* reader, float scale, UnkScaledValue_140286020* value);

void GetSplitAnimationTweenerData_f(UnkValueReader_140286020* reader, float base, float* low, float* high, float* altLow, float* altHigh,
                   float* limits, bool* hasScale, UnkScaledValue_140286020* first, UnkScaledValue_140286020* second,
                   UnkScaledValue_140286020* third)
{
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strTweenStartEvent, low, 0))
    {
        *low = 0.0f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strTweenEndEvent, high, 0))
    {
        float value = base - DAT_1438a52f8;
        *high = value > 0.0f ? value : 0.0f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strTweenRotateStartEvent, altLow, 0))
    {
        *altLow = *low;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strTweenRotateEndEvent, altHigh, 0))
    {
        *altHigh = *high;
    }

    float scale = 0.0f;
    bool found = AnimationSystemUtils_GetEventTimeFromClipData(reader, &AnimationSystemUtils_QAllowRotationEvent()->key, &scale, 0);
    *hasScale = found;
    if (found)
    {
        AnimationSystemUtils_GetTranslationFromClipData(reader, scale, first);
        AnimationSystemUtils_GetVelocityFromClipData(reader, scale, second);
        AnimationSystemUtils_GetRotSpeedFromClipData(reader, scale, third);
    }

    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strSyncFootLeftEvent, &limits[0], 0))
    {
        limits[0] = -3.402823466e+38f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strSyncFootRightEvent, &limits[1], 0))
    {
        limits[1] = -3.402823466e+38f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strSecondSyncFootLeftEvent, &limits[2], 0))
    {
        limits[2] = -3.402823466e+38f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strSecondSyncFootRightEvent, &limits[3], 0))
    {
        limits[3] = -3.402823466e+38f;
    }

    if (*low >= *high)
    {
        *low = 0.0f;
        float value = base - DAT_1438a52f8;
        *high = value;
        if (!(value > 0.0f))
        {
            *high = base;
        }
    }
}
}   // namespace f4m_140286020
