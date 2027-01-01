#include "f4_common.h"


// @f4 0x1408307c0
// `anonymous namespace'::HandleThresholdMinChange   bgsaudio.cpp:281
namespace f4m_1408307d0 {
// src: reasoned name. A setting holder with its value at +8.
struct DecibelSetting {
    char unk00[8];
    float value;  // 08
};

float BSAudioUtil_DecibelsToAmplitudeRatio(float decibels);  // converts the clamped value
extern float DAT_14374c5f0;  // the converted value

// src: reasoned name. Clamps the setting's value to [-100, 0] and stores its conversion.
void HandleThresholdMinChange_f(DecibelSetting* setting)
{
    float value = setting->value;
    DAT_14374c5f0 = BSAudioUtil_DecibelsToAmplitudeRatio(value > 0.0f ? 0.0f : (value < -100.0f ? -100.0f : value));
}
}   // namespace f4m_1408307d0

// @f4 0x140830800
// `anonymous namespace'::HandleThresholdMaxChange   bgsaudio.cpp:283
namespace f4m_140830810 {
// src: reasoned name. A setting holder with its value at +8.
struct DecibelSetting {
    char unk00[8];
    float value;  // 08
};

float BSAudioUtil_DecibelsToAmplitudeRatio(float decibels);  // converts the clamped value
extern float DAT_14374c5f4;  // the converted value

// src: reasoned name. Clamps the setting's value to [-100, 0] and stores its conversion.
void HandleThresholdMaxChange_f(DecibelSetting* setting)
{
    float value = setting->value;
    DAT_14374c5f4 = BSAudioUtil_DecibelsToAmplitudeRatio(value > 0.0f ? 0.0f : (value < -100.0f ? -100.0f : value));
}
}   // namespace f4m_140830810
