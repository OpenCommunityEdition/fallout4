#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"

extern hkClass hkxMeshClass;
extern hkClass hkxMeshUserChannelInfoClass;

const hkClass &hkxMesh::UserChannelInfo::staticClass() {
    return hkxMeshUserChannelInfoClass;
}

const hkClass &hkxMesh::staticClass() {
    return hkxMeshClass;
}
