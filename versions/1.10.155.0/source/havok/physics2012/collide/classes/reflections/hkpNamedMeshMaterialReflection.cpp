#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/shape/compound/collection/mesh/hkpnamedmeshmaterial.h"

extern const hkClass hkpNamedMeshMaterialClass;
extern const hkClass hkpMeshMaterialClass;
extern const hkTypeInfo hkpNamedMeshMaterialTypeInfo;

static const hkInternalClassMember hkpNamedMeshMaterialClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpNamedMeshMaterial, m_name), 0},
};

const hkClass hkpNamedMeshMaterialClass(
    "hkpNamedMeshMaterial",
    &hkpMeshMaterialClass,
    sizeof(hkpNamedMeshMaterial),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpNamedMeshMaterialClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpNamedMeshMaterial::staticClass() {
    return hkpNamedMeshMaterialClass;
}

static void finishLoadedObjecthkpNamedMeshMaterial(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpNamedMeshMaterial(f);
}

static void cleanupLoadedObjecthkpNamedMeshMaterial(void *p) {
    static_cast<hkpNamedMeshMaterial *>(p)->~hkpNamedMeshMaterial();
}

const hkTypeInfo hkpNamedMeshMaterialTypeInfo(
    "hkpNamedMeshMaterial",
    "!hkpNamedMeshMaterial",
    finishLoadedObjecthkpNamedMeshMaterial,
    cleanupLoadedObjecthkpNamedMeshMaterial,
    0,
    sizeof(hkpNamedMeshMaterial));
