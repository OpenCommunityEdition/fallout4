#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesweather.h"
#include "shared/tesforms/world/tesweather.local.h"

namespace SkyStaticFunctors {

InitSkyStaticFunctor::InitSkyStaticFunctor(TESForm *apOwner) : pOwner(apOwner) {}

}  // namespace SkyStaticFunctors

namespace WeatherUtils {

unsigned int AverageColors(unsigned int auiColor1, unsigned int auiColor2) {
    unsigned int uiValue = 0;
    unsigned int uiValue2 = 24;
    unsigned int uiValue3 = 0xFF000000;
    while (uiValue3 != 0) {
        uiValue = ((uiValue3 & auiColor1) >> uiValue2) + ((uiValue3 & auiColor2) >> uiValue2) >> 1 | uiValue << 8;
        uiValue2 -= 8;
        uiValue3 >>= 8;
    }
    return uiValue;
}

}  // namespace WeatherUtils

void TESWeather::SetCloudColor(unsigned int auiLayer, TESWeather::ColorTime aeColorTime, unsigned int auiColor) {
    if (auiLayer < uiNumCloudLayers)
        uiCloudColorData[auiLayer][aeColorTime] = auiColor;
}

float TESWeather::GetCloudAlpha(unsigned int auiLayer, TESWeather::ColorTime aeColorTime) const {
    if (uiNumCloudLayers != 0)
        return fCloudAlpha[auiLayer >= uiNumCloudLayers ? 0 : auiLayer][aeColorTime];
    return 1.0f;
}
