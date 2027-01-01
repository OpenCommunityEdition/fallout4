#include <float.h>
#include "bsmain/xinisetting.h"
#include "bsmenu/idebugtext.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingsolution.local.h"

SettingT<INISettingCollection> iFindMaxSpeedMinIterationCountSC("iFindMaxSpeedMinIterationCount:Pathfinding", 10);
SettingT<INISettingCollection> fFindMaxSpeedMinParamIncrementPercentSC("fFindMaxSpeedMinParamIncrementPercent:Pathfinding", 0.1f);

void BSPathingSolution::PrintDebugText(IDebugText *apDebugText) {}

namespace {

FindMinimumTurnRadiusFunctor::FindMinimumTurnRadiusFunctor() : fOutRadius(FLT_MAX) {}

}  // namespace
