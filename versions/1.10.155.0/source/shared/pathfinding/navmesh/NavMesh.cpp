#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bFixPortalEdgeindices("bFixPortalEdgeindices:NavMeshGeneration", false);

namespace {

SettingT<INISettingCollection> uNavmeshTriangleCountWarnThreshold("uNavmeshTriangleCountWarnThreshold:NavMeshGeneration", 3500u);

SettingT<INISettingCollection> uNavmeshTriangleCountInteriorWarnThreshold("uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration",
    5000u);

}  // namespace
