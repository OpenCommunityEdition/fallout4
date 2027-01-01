#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/setup/setupmesh/scenedata/hclscenedatasetupmesh.h"

extern const hkClass hclSceneDataSetupMeshClass;
extern const hkClass hkxNodeClass;
extern const hkClass hkxMeshClass;
extern const hkClass hkxSkinBindingClass;
extern const hkClass hclSceneDataSetupMeshSectionClass;
extern const hkClass hclSetupMeshClass;
extern const hkTypeInfo hclSceneDataSetupMeshTypeInfo;

const hkInternalClassMember hclSceneDataSetupMesh::Members[] = {
    {"node", &hkxNodeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSceneDataSetupMesh, m_node), 0},
    {"worldFromMesh", 0, 0, hkClassMember::TYPE_MATRIX4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSceneDataSetupMesh, m_worldFromMesh), 0},
    {"mesh", &hkxMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSceneDataSetupMesh, m_mesh), 0},
    {"skinBinding", &hkxSkinBindingClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSceneDataSetupMesh, m_skinBinding), 0},
    {"vertexChannels", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclSceneDataSetupMesh, m_vertexChannels), 0},
    {"triangleChannels", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclSceneDataSetupMesh, m_triangleChannels), 0},
    {"edgeChannels", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclSceneDataSetupMesh, m_edgeChannels), 0},
    {"meshBufferInterfaces", &hclSceneDataSetupMeshSectionClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclSceneDataSetupMesh, m_meshBufferInterfaces), 0},
};

const hkClass hclSceneDataSetupMeshClass(
    "hclSceneDataSetupMesh",
    &hclSetupMeshClass,
    sizeof(hclSceneDataSetupMesh),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSceneDataSetupMesh::Members),
    8,
    0,
    0,
    0,
    2);

const hkClass &hclSceneDataSetupMesh::staticClass() {
    return hclSceneDataSetupMeshClass;
}

static void cleanupLoadedObjecthclSceneDataSetupMesh(void *p) {
    static_cast<hclSceneDataSetupMesh *>(p)->~hclSceneDataSetupMesh();
}

static const void *getVtablehclSceneDataSetupMesh() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclSceneDataSetupMesh)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclSceneDataSetupMesh(f);
    return u.pointer;
}

static void finishLoadedObjecthclSceneDataSetupMesh(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSceneDataSetupMesh(f);
}

const hkTypeInfo hclSceneDataSetupMeshTypeInfo(
    "hclSceneDataSetupMesh",
    "!hclSceneDataSetupMesh",
    finishLoadedObjecthclSceneDataSetupMesh,
    cleanupLoadedObjecthclSceneDataSetupMesh,
    getVtablehclSceneDataSetupMesh(),
    sizeof(hclSceneDataSetupMesh));
