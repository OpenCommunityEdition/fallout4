#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudsubtitletext.h"

namespace { 
unsigned int GetDefaultFontSize(BSGFxShaderFXTarget &arTextField);
}

SettingT<INISettingCollection> uMaxSubtitleFontSize("uMaxSubtitleFontSize:Interface", 21u);
SettingT<INISettingCollection> uMidSubtitleFontSize("uMidSubtitleFontSize:Interface", 21u);
SettingT<INISettingCollection> uMinSubtitleFontSize("uMinSubtitleFontSize:Interface", 12u);
SettingT<INISettingCollection> fMaxSubtitleWidth("fMaxSubtitleWidth:Interface", 1000.0f);
SettingT<INISettingCollection> uSubtitleR("uSubtitleR:Interface", 187u);
SettingT<INISettingCollection> uSubtitleG("uSubtitleG:Interface", 187u);
SettingT<INISettingCollection> uSubtitleB("uSubtitleB:Interface", 187u);

HUDSubtitleText::HUDSubtitleText(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QSubtitlesModesA()), SpeakerName_tf(GetMember("SpeakerName_tf")),
      SubtitleText_tf(GetMember("SubtitleText_tf")), ShowingLongSubtitle(false), ShowingWideSubtitle(false),
      OriginalFontSize(GetDefaultFontSize(SubtitleText_tf)), OriginalSubtitleWidth(SubtitleText_tf.GetMemberFloat("width")),
      OriginalSubtitleHeight(SubtitleText_tf.GetMemberFloat("height")), OriginalSubtitleX(SubtitleText_tf.GetMemberFloat("x")),
      LongSubtitle(false), WideSubtitle(false) {
    SpeakerName_tf.SetText(" ");
    SubtitleText_tf.SetText(" ");

    ShaderFXObjectsA.Add(&SpeakerName_tf);
    ShaderFXObjectsA.Add(&SubtitleText_tf);
}
