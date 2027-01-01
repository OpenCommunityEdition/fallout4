#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectscalableambientobscurance.h"

extern SettingT<INIPrefSettingCollection> bSAOEnable;

SettingT<INIPrefSettingCollection> bSAOEnable("bSAOEnable:Display", true);
SettingT<INISettingCollection> fSAOIntensity("fSAOIntensity:Display", 7.1f);
SettingT<INISettingCollection> fSAORadius("fSAORadius:Display", 108.2f);
SettingT<INISettingCollection> fSAOBias("fSAOBias:Display", 0.6f);

ImageSpaceEffectScalableAmbientObscurance::ImageSpaceEffectScalableAmbientObscurance() {
    bIsActive = false;
    EditorMode = false;
    m_CurrentFrame = 0;
}

bool ImageSpaceEffectScalableAmbientObscurance::IsActive() const {
    return bSAOEnable.Bool() && bIsActive;
}
