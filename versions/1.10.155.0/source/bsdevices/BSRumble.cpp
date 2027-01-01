#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> fSmallVibrationFactor("fSmallVibrationFactor:Controls", 1.0f);
SettingT<INISettingCollection> fBigVibrationFactor("fBigVibrationFactor:Controls", 1.0f);

}  // namespace
