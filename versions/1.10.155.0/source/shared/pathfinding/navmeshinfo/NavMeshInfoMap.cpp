#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bFixNavmeshInfosOnLoadSC("bFixNavmeshInfosOnLoad:Pathfinding", false);
SettingT<INISettingCollection> bUseTaskletsToRecomputeBoundsSC("bUseTaskletsToRecomputeBounds:Pathfinding", false);

}  // namespace
