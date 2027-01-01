#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> fUICameraNearDistance("fUICameraNearDistance:Interface", 15.0f);
SettingT<INISettingCollection> fUICameraFarDistance("fUICameraFarDistance:Interface", 15000.0f);
SettingT<INISettingCollection> fLongRangeUICameraNearDistance("fLongRangeUICameraNearDistance:Interface", 100.0f);
SettingT<INISettingCollection> fLongRangeUICameraFarDistance("fLongRangeUICameraFarDistance:Interface", 25000.0f);

namespace Interface3D { namespace {

SettingT<INISettingCollection> fUIMaskRectEdgeSharpness("fUIMaskRectEdgeSharpness:Interface", 800.0f);

}}  // namespace Interface3D
