#include <math.h>
#include "bsgraphics/bsgraphicsenums.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffecttemporalaa.h"

namespace BSGraphics { extern State gState; }

SettingT<INISettingCollection> fTAASharpness("fTAASharpen:Display", 1.0f);
SettingT<INISettingCollection> fTAALowFreq("fTAALowFreq:Display", 0.5f);
SettingT<INISettingCollection> fTAAHighFreq("fTAAHighFreq:Display", 0.8f);
SettingT<INISettingCollection> fTAAPostSharpen("fTAAPostSharpen:Display", 0.21f);
SettingT<INISettingCollection> fTAAPostOverlay("fTAAPostOverlay:Display", 0.21f);

ImageSpaceEffectTemporalAA::ImageSpaceEffectTemporalAA() : PreviousInvTexSizeX(0.1f), PreviousInvTexSizeY(0.1f),
                                                       PreviousDynamicWidthRatio(1.0f), PreviousDynamicHeightRatio(1.0f) {
    bIsActive = true;
}

float BlackmanHarris(float x) {
    if ((x + 1.0f) * 0.5f >= 0.0f && (x + 1.0f) * 0.5f <= 1.0f)
        return 1.0f - fabsf(0.5f - (x + 1.0f) * 0.5f) * 2.0f;
    return 0.0f;
}

bool ImageSpaceEffectTemporalAA::IsActive() const {
    return BSGraphics::gState.TaaState == BSGraphics::TAA_ENABLED && bIsActive && BSGraphics::gState.TaaDisableCounter == 0;
}
