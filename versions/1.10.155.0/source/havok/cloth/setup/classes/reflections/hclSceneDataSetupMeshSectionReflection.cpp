#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/setup/setupmesh/scenedata/hclscenedatasetupmeshsection.h"

extern hkClass hclSceneDataSetupMeshSectionClass;

const hkClass &hclSceneDataSetupMeshSection::staticClass() {
    return hclSceneDataSetupMeshSectionClass;
}
