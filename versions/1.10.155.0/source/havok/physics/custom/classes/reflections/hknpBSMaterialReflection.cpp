#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/custom/collide/shape/material/hknpbsmaterial.h"

extern const hkClass hknpBSMaterialClass;
extern const hkClass hknpBSMaterialPropertiesClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpBSMaterialTypeInfo;
extern const hkTypeInfo hknpBSMaterialPropertiesTypeInfo;

static const hkInternalClassMember hknpBSMaterialClass_Members[] = {
    {"uiFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBSMaterial, m_uiFilterInfo), 0},
    {"uiMaterialCRC", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBSMaterial, m_uiMaterialCRC), 0},
};

const hkClass hknpBSMaterialClass(
    "hknpBSMaterial",
    &hkReferencedObjectClass,
    sizeof(hknpBSMaterial),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpBSMaterialClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpBSMaterial::staticClass() {
    return hknpBSMaterialClass;
}

static void finishLoadedObjecthknpBSMaterial(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpBSMaterial(f);
}

static void cleanupLoadedObjecthknpBSMaterial(void *p) {
    static_cast<hknpBSMaterial *>(p)->~hknpBSMaterial();
}

static const void *getVtablehknpBSMaterial() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpBSMaterial)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpBSMaterial(f);
    return u.pointer;
}

const hkTypeInfo hknpBSMaterialTypeInfo(
    "hknpBSMaterial",
    "!hknpBSMaterial",
    finishLoadedObjecthknpBSMaterial,
    cleanupLoadedObjecthknpBSMaterial,
    getVtablehknpBSMaterial(),
    sizeof(hknpBSMaterial));

const hkClass &hknpBSMaterialProperties::staticClass() {
    return hknpBSMaterialPropertiesClass;
}

static void finishLoadedObjecthknpBSMaterialProperties(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpBSMaterialProperties(f);
}

static void cleanupLoadedObjecthknpBSMaterialProperties(void *p) {
    static_cast<hknpBSMaterialProperties *>(p)->~hknpBSMaterialProperties();
}

static const void *getVtablehknpBSMaterialProperties() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpBSMaterialProperties)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpBSMaterialProperties(f);
    return u.pointer;
}

const hkTypeInfo hknpBSMaterialPropertiesTypeInfo(
    "hknpBSMaterialProperties",
    "!hknpBSMaterialProperties",
    finishLoadedObjecthknpBSMaterialProperties,
    cleanupLoadedObjecthknpBSMaterialProperties,
    getVtablehknpBSMaterialProperties(),
    sizeof(hknpBSMaterialProperties));
