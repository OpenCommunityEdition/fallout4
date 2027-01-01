#include <math.h>
#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectambientocclusion.h"

namespace { bool ComputeKernel(float); }

SettingT<INISettingCollection> fAOLightingStrength("fAOLightingStrength:Display", 1.0f);
SettingT<INISettingCollection> fAORadius("fAORadius:Display", 20.0f);
SettingT<INISettingCollection> fAOBlurSigma("fAOBlurSigma:Display", 1.5f);

namespace {

BSTArray<float, BSTArrayHeapAllocator> BlurKernel;

double Gauss1D(double aX, double aSigma) {
    return exp(-(aX * aX) / (aSigma * 2.0 * aSigma)) / sqrt(aSigma * 6.2831854820251465 * aSigma);
}

}  // namespace

ImageSpaceEffectAmbientOcclusion::ImageSpaceEffectAmbientOcclusion() {
    bIsActive = false;
}

bool ImageSpaceEffectAmbientOcclusion::SetBlurSigma(float afValue) {
    float fBlurSigma2 = fBlurSigma;
    fBlurSigma = afValue;
    if (!ComputeKernel(afValue)) {
        fBlurSigma = fBlurSigma2;
        return false;
    }
    return true;
}
