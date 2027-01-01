#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/setup/setupmesh/named/hclnamedsetupmesh.h"

extern const hkClass hclNamedSetupMeshClass;
extern const hkClass hclSetupMeshClass;
extern const hkTypeInfo hclNamedSetupMeshTypeInfo;

const hkInternalClassMember hclNamedSetupMesh::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclNamedSetupMesh, m_name), 0},
    {"meshName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclNamedSetupMesh, m_meshName), 0},
    {"setupMesh", &hclSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hclNamedSetupMesh, m_setupMesh), 0},
};

const hkClass hclNamedSetupMeshClass(
    "hclNamedSetupMesh",
    &hclSetupMeshClass,
    sizeof(hclNamedSetupMesh),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclNamedSetupMesh::Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclNamedSetupMesh::staticClass() {
    return hclNamedSetupMeshClass;
}

static void cleanupLoadedObjecthclNamedSetupMesh(void *p) {
    static_cast<hclNamedSetupMesh *>(p)->~hclNamedSetupMesh();
}

static const void *getVtablehclNamedSetupMesh() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclNamedSetupMesh)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclNamedSetupMesh(f);
    return u.pointer;
}

static void finishLoadedObjecthclNamedSetupMesh(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclNamedSetupMesh(f);
}

const hkTypeInfo hclNamedSetupMeshTypeInfo(
    "hclNamedSetupMesh",
    "!hclNamedSetupMesh",
    finishLoadedObjecthclNamedSetupMesh,
    cleanupLoadedObjecthclNamedSetupMesh,
    getVtablehclNamedSetupMesh(),
    sizeof(hclNamedSetupMesh));
