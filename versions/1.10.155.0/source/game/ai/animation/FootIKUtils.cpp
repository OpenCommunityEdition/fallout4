#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/animation/footikutils.local.h"

namespace FootIKUtils {

const BSFixedString alignWithGroundRotationNameSC("m_alignWithGroundRotation");
const BSFixedString errorOutTranslationNameSC("m_errorOutTranslation");
const BSFixedString humanoidFootIKDisableNameSC("bHumanoidFootIKDisable");
const BSFixedString footIKPlantedGainSC("fik_footplantedgain");
const BSFixedString WorldFromModelFeedbackGainSC("m_worldFromModelFeedbackGain");
SettingT<INISettingCollection> bFootIKFeedback("bFootIKFeedback:Animation", true);

}  // namespace FootIKUtils
