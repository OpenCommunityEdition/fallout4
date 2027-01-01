#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> iDefaultRetryCountC("iDefaultRetryCount:Pathfinding", 3);
SettingT<INISettingCollection> fDefaultPreferredFactorC("fDefaultPreferredFactor:Pathfinding", 0.5f);

}  // namespace

SettingT<INISettingCollection> fDefaultTangentSmoothingFactorC("fDefaultTangentSmoothingFactor:Pathfinding", 1.0f);
