#include "bscore/bsassert.h"
#include "bsshader/imagespacedata.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesweather.h"
#include "shared/tesforms/world/tesweather.local.h"
#ifdef BETAVERSION
#include "bssystem/bsfixedstring.h"
#endif

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\World\\TESWeather.cpp"

ImageSpaceBaseData TESWeather::kImageSpaceBaseData;

namespace SkyStaticFunctors {

InitSkyStaticFunctor::InitSkyStaticFunctor(TESForm *apOwner) : pOwner(apOwner) {
    BSASSERT(84, apOwner != 0, "pOwner");
}

}  // namespace SkyStaticFunctors

void AverageDataColors(unsigned int *apData, unsigned int auiNumRows, unsigned int auiNumColumns, unsigned int auiDstCol,
    unsigned int auiSrcCol1, unsigned int auiSrcCol2) {
    for (unsigned int uishift = 0; uishift < auiNumRows; ++uishift, apData += auiNumColumns) {
        apData[auiDstCol] = 0;
        unsigned int uimask = 24;
        for (unsigned int uisrc1 = 0xFF000000; uisrc1; uisrc1 >>= 8, uimask -= 8) {
            apData[auiDstCol] <<= 8;
            apData[auiDstCol] |= ((apData[auiSrcCol1] & uisrc1) >> uimask) + ((apData[auiSrcCol2] & uisrc1) >> uimask) >> 1;
        }
    }
}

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

namespace {

#ifdef BETAVERSION
BSFixedString ucCloudLayerSpeedYTag("ucCloudLayerSpeedY");

BSFixedString ucCloudLayerSpeedXTag("ucCloudLayerSpeedX");

BSFixedString uiCloudColorDataTag("uiCloudColorData");

BSFixedString fCloudAlphaTag("fCloudAlpha");

BSFixedString ucWeatherDataTag("ucWeatherData");

BSFixedString fFogDataTag("fFogData");

BSFixedString uiColorDataTag("uiColorData");

BSFixedString FogColorScalesTag("FogColorScales");

BSFixedString pImageSpaceTag("pImageSpace");

BSFixedString uiNumCloudLayersTag("uiNumCloudLayers");

BSFixedString pPrecipitationDataTag("pPrecipitationData");

BSFixedString pReferenceEffectTag("pReferenceEffect");
#endif

}  // namespace

// The form ID takes the place of the sound until InitItem finds the form.
void TESWeather::WeatherSound::LoadFrom(const BSStreamer::ScrapStreamer &arStreamer) {
    unsigned int uisoundFormID = 0;
    arStreamer >> uisoundFormID >> reinterpret_cast<unsigned int &>(eType);
    pSoundForm = reinterpret_cast<BGSSoundDescriptorForm *>(static_cast<size_t>(uisoundFormID));
}
