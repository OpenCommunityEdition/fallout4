#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/shape/compound/collection/mesh/hkpmeshmaterial.h"

extern const hkClass hkpMeshMaterialClass;
extern const hkTypeInfo hkpMeshMaterialTypeInfo;

static const hkInternalClassMember hkpMeshMaterialClass_Members[] = {
    {"filterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMeshMaterial, m_filterInfo), 0},
};

const hkClass hkpMeshMaterialClass(
    "hkpMeshMaterial",
    0,
    sizeof(hkpMeshMaterial),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpMeshMaterialClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpMeshMaterial::staticClass() {
    return hkpMeshMaterialClass;
}

static void cleanupLoadedObjecthkpMeshMaterial(void *p) {
    static_cast<hkpMeshMaterial *>(p)->~hkpMeshMaterial();
}

const hkTypeInfo hkpMeshMaterialTypeInfo(
    "hkpMeshMaterial",
    "!hkpMeshMaterial",
    0,
    cleanupLoadedObjecthkpMeshMaterial,
    0,
    sizeof(hkpMeshMaterial));
