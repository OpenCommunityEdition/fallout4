#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bUseUnsupportedCastS("bUseUnsupportedCast:HAVOK", true);
SettingT<INISettingCollection> fUnsupportedGravMultS("fUnsupportedGravMult:HAVOK", 4.0f);
SettingT<INISettingCollection> fUnsupportCastLengthS("fUnsupportCastLength:HAVOK", 1.0f);

}  // namespace
