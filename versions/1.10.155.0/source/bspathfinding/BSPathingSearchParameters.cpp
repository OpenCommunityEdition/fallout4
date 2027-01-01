#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingsearchparameters.h"

extern SettingT<INISettingCollection> fDefaultTangentSmoothingFactorC;
namespace { extern SettingT<INISettingCollection> fDefaultPreferredFactorC; }
namespace { extern SettingT<INISettingCollection> iDefaultRetryCountC; }

namespace {

SettingT<INISettingCollection> iDefaultRetryCountC("iDefaultRetryCount:Pathfinding", 3);
SettingT<INISettingCollection> fDefaultPreferredFactorC("fDefaultPreferredFactor:Pathfinding", 0.5f);

}  // namespace

SettingT<INISettingCollection> fDefaultTangentSmoothingFactorC("fDefaultTangentSmoothingFactor:Pathfinding", 1.0f);

BSPathingSearchParameters::BSPathingSearchParameters() : fPreferredCostFactor(fDefaultPreferredFactorC.uValue.f),
    fTangentSmoothingFactor(fDefaultTangentSmoothingFactorC.uValue.f), uiRetryCount(iDefaultRetryCountC.uValue.i), uiFlags(8) {
}
