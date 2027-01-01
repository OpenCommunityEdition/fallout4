#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bForceToPPU("bForceToPPU:CollisionQuery", true);
SettingT<INISettingCollection> bDrawVDBRaycastResults("bDrawVDBRaycastResults:CollisionQuery", true);
SettingT<INISettingCollection> bDrawVDBContactResults("bDrawVDBContactResults:CollisionQuery", false);
SettingT<INISettingCollection> bDrawVDBClosestResults("bDrawVDBClosestResults:CollisionQuery", false);

}  // namespace
