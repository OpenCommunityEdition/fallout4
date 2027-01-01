#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/material/hkxmaterialshaderset.h"

extern const hkClass hkxMaterialShaderSetClass;
extern const hkClass hkxMaterialShaderClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxMaterialShaderSetTypeInfo;

static const hkInternalClassMember hkxMaterialShaderSetClass_Members[] = {
    {"shaders", &hkxMaterialShaderClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxMaterialShaderSet, m_shaders), 0},
};

const hkClass hkxMaterialShaderSetClass(
    "hkxMaterialShaderSet",
    &hkReferencedObjectClass,
    sizeof(hkxMaterialShaderSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxMaterialShaderSetClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkxMaterialShaderSet::staticClass() {
    return hkxMaterialShaderSetClass;
}

static void finishLoadedObjecthkxMaterialShaderSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxMaterialShaderSet(f);
}

static void cleanupLoadedObjecthkxMaterialShaderSet(void *p) {
    static_cast<hkxMaterialShaderSet *>(p)->~hkxMaterialShaderSet();
}

static const void *getVtablehkxMaterialShaderSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxMaterialShaderSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxMaterialShaderSet(f);
    return u.pointer;
}

const hkTypeInfo hkxMaterialShaderSetTypeInfo(
    "hkxMaterialShaderSet",
    "!hkxMaterialShaderSet",
    finishLoadedObjecthkxMaterialShaderSet,
    cleanupLoadedObjecthkxMaterialShaderSet,
    getVtablehkxMaterialShaderSet(),
    sizeof(hkxMaterialShaderSet));
