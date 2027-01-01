#include <math.h>
#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> fTAASharpness("fTAASharpen:Display", 1.0f);
SettingT<INISettingCollection> fTAALowFreq("fTAALowFreq:Display", 0.5f);
SettingT<INISettingCollection> fTAAHighFreq("fTAAHighFreq:Display", 0.8f);
SettingT<INISettingCollection> fTAAPostSharpen("fTAAPostSharpen:Display", 0.21f);
SettingT<INISettingCollection> fTAAPostOverlay("fTAAPostOverlay:Display", 0.21f);

float BlackmanHarris(float x) {
    if ((x + 1.0f) * 0.5f >= 0.0f && (x + 1.0f) * 0.5f <= 1.0f)
        return 1.0f - fabsf(0.5f - (x + 1.0f) * 0.5f) * 2.0f;
    return 0.0f;
}
