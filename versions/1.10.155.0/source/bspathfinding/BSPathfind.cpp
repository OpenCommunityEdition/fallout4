#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> fFindClosestEdgesRadius("fFindClosestEdgesRadius:BSPathing", 512.0f);
SettingT<INISettingCollection> fPseudoSweptSegmentMinObstacleWidth("fPseudoSweptSegmentMinObstacleWidth:BSPathing", 30.0f);

namespace {

SettingT<INISettingCollection> fStaticPathTangentSmoothingFactorC("fStaticPathTangentSmoothingFactor:Pathfinding", 0.5f);
SettingT<INISettingCollection> fLedgeJumpHeightBufferSC("fLedgeJumpHeightBuffer:Pathfinding", 16.0f);

}  // namespace

SettingT<INISettingCollection> fTangentMagnitudeForPathEndpoints("fTangentMagnitudeForPathEndpoints:Pathfinding", 1.0f);
