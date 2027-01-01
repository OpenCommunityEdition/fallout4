#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <math.h>
#include <string.h>

// @f4 0x141aede90
// BSAudioUtil::SecondsToMilliseconds   bsaudioutil.cpp:25
namespace f4m_141aedea0 {
// src: reasoned; scales the float by 1000.0 and truncates it to an int. Name unknown.
int BSAudioUtil_SecondsToMilliseconds(float value)
{
    return (int)(value * 1000.0f);
}
}   // namespace f4m_141aedea0

// @f4 0x141aedeb0
// BSAudioUtil::ClampFadeTimeMS   bsaudioutil.cpp:34
namespace f4m_141aedec0 {
// src: reasoned; clamps the value to 16 bits. Name unknown.
unsigned short BSAudioUtil_ClampFadeTimeMS(unsigned int value)
{
    return (unsigned short)(value > 0xffff ? 0xffff : value);
}
}   // namespace f4m_141aedec0

// @f4 0x141aeded0
// BSAudioUtil::ClampFadeTimeSeconds   bsaudioutil.cpp:43
namespace f4m_141aedee0 {
// src: reasoned; scales the float by 1000.0, truncates and clamps it to 0xffff. Name unknown.
unsigned int BSAudioUtil_ClampFadeTimeSeconds(float value)
{
    unsigned int v = (int)(value * 1000.0f);
    return v > 0xffff ? 0xffff : v;
}
}   // namespace f4m_141aedee0

// @f4 0x141aedef0
// BSAudioUtil::MillibelsToDecibels   bsaudioutil.cpp:51
namespace f4m_141aedf00 {
extern const float fDecibelsPerMillibelC;

// src: reasoned; the 16-bit value times the global factor. Name unknown.
float BSAudioUtil_MillibelsToDecibels(const unsigned short* value)
{
    return (float)*value * fDecibelsPerMillibelC;
}
}   // namespace f4m_141aedf00

// @f4 0x141aedf10
// BSAudioUtil::DecibelsToMillibels   bsaudioutil.cpp:58
namespace f4m_141aedf20 {
// src: reasoned; scales the float by 100.0 and truncates it to an unsigned value. Name unknown.
unsigned int BSAudioUtil_DecibelsToMillibels(float value)
{
    return (unsigned int)(value * 100.0f);
}
}   // namespace f4m_141aedf20

// @f4 0x141aedf30
// BSAudioUtil::ClampAttenDecibels   bsaudioutil.cpp:66
namespace f4m_141aedf40 {
uint16_t BSAudioUtil_ClampAttenDecibels(float value)
{
    int64_t scaled = (int64_t)(value * 100.0f);
    uint16_t result = (uint16_t)scaled;
    if (result > 10000) {
        return 10000;
    }
    return result;
}
}   // namespace f4m_141aedf40

// @f4 0x141aedf60
// BSAudioUtil::AmplitudeToMillibels   bsaudioutil.cpp:72
namespace f4m_141aedf70 {
extern float DAT_142c48d60;
extern float DAT_142c89518;
extern float DAT_142d3e32c;

extern "C" float log10f(float x);

short BSAudioUtil_AmplitudeToMillibels(float x)
{
    if (x > DAT_142c48d60) {
        x = DAT_142c48d60;
    } else if (!(x >= DAT_142c89518)) {
        x = DAT_142c89518;
    }
    short r = (short)(int)(log10f(x) * DAT_142d3e32c);
    if (r > 0) {
        return 0;
    }
    if (r < -10000) {
        r = -10000;
    }
    return r;
}
}   // namespace f4m_141aedf70

// @f4 0x141aedfc0
// BSAudioUtil::DecibelsToAmplitudeRatio   bsaudioutil.cpp:81
namespace f4m_141aedfd0 {
extern "C" float __cdecl powf(float base, float exponent);

// src: reasoned; 10 to the power of value / 20 (decibels to a linear gain). Name unknown.
float BSAudioUtil_DecibelsToAmplitudeRatio(float value)
{
    return powf(10.0f, value * 0.05f);
}
}   // namespace f4m_141aedfd0

// @f4 0x141aee020
// BSAudioUtil::AudioSliderToVolume   bsaudioutil.cpp:107
namespace f4m_141aee030 {
extern "C" float __cdecl powf(float base, float exponent);

// src: reasoned; maps x to (10^x - 1) / 9, so 0 gives 0 and 1 gives 1. Name unknown.
float BSAudioUtil_AudioSliderToVolume(float x)
{
    return (powf(10.0f, x) - 1.0f) * 0.111111112f;
}
}   // namespace f4m_141aee030

// @f4 0x141aee050
// BSAudioUtil::AudioVolumeToSlider   bsaudioutil.cpp:115
namespace f4m_141aee060 {
extern "C" float __cdecl logf(float value);

extern float SliderTranslationLogInvC_f;

// src: reasoned; the inverse curve: ln(9x + 1) times the global scale. Name unknown.
float BSAudioUtil_AudioVolumeToSlider(float x)
{
    return logf(x * 9.0f + 1.0f) * SliderTranslationLogInvC_f;
}
}   // namespace f4m_141aee060

// @f4 0x141aee080
// BSISoundOutputModel::~BSISoundOutputModel   bsaudioutil.cpp:17
namespace f4m_141aee090 {
// src: RTTI
class BSISoundOutputModel
{
public:
    BSISoundOutputModel() {}
    virtual ~BSISoundOutputModel();

    void BSISoundOutputModel_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSISoundOutputModel::BSISoundOutputModel_dtor()
{
    this->BSISoundOutputModel::BSISoundOutputModel();
}
}   // namespace f4m_141aee090

// @f4 0x141aee0a0
// BSISoundOutputModel::BSIAttenuationCharacteristics::~BSIAttenuationCharacteristics   bsaudioutil.cpp:18
namespace f4m_141aee0b0 {
// The destructor of BSISoundOutputModel::BSIAttenuationCharacteristics: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSISoundOutputModel {
// src: RTTI
class BSIAttenuationCharacteristics {
public:
    virtual ~BSIAttenuationCharacteristics();
};
}

BSISoundOutputModel::BSIAttenuationCharacteristics::~BSIAttenuationCharacteristics()
{
}
}   // namespace f4m_141aee0b0

// @f4 0x141aee0b0
// BSClamp<short>   bscoremath.inl:47
namespace f4m_141aee0c0 {
// src: reasoned; clamps the 16-bit value to [low, high]. Name unknown.
void BSClamp_f(short* value, short low, short high)
{
    if (*value > high) {
        *value = high;
    } else if (*value < low) {
        *value = low;
    }
}
}   // namespace f4m_141aee0c0

// @f4 0x142aebad0
// `anonymous namespace'::`dynamic initializer for 'SliderTranslationLogInvC''   bsaudioutil.cpp:100
namespace f4m_142aebae0 {
extern float DAT_142c52e94;
extern float DAT_142c48d60;
extern float SliderTranslationLogInvC_f;

// Stores 1 / ln of the constant at 0x142c52e94.
void init_SliderTranslationLogInvC()
{
    SliderTranslationLogInvC_f = DAT_142c48d60 / logf(DAT_142c52e94);
}
}   // namespace f4m_142aebae0
