#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshmaterial.h"

extern const hkClass hkMemoryMeshMaterialClass;
extern const hkClass hkMeshTextureClass;
extern const hkClass hkMeshMaterialClass;
extern const hkTypeInfo hkMemoryMeshMaterialTypeInfo;

static const hkInternalClassMember hkMemoryMeshMaterialClass_Members[] = {
    {"materialName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshMaterial, m_materialName), 0},
    {"textures", &hkMeshTextureClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkMemoryMeshMaterial, m_textures), 0},
    {"diffuseColor", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshMaterial, m_diffuseColor), 0},
    {"ambientColor", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshMaterial, m_ambientColor), 0},
    {"specularColor", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshMaterial, m_specularColor), 0},
    {"emissiveColor", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshMaterial, m_emissiveColor), 0},
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshMaterial, m_userData), 0},
    {"tesselationFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshMaterial, m_tesselationFactor), 0},
    {"displacementAmount", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshMaterial, m_displacementAmount), 0},
};

const hkClass hkMemoryMeshMaterialClass(
    "hkMemoryMeshMaterial",
    &hkMeshMaterialClass,
    sizeof(hkMemoryMeshMaterial),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMemoryMeshMaterialClass_Members),
    9,
    0,
    0,
    0,
    2);

const hkClass &hkMemoryMeshMaterial::staticClass() {
    return hkMemoryMeshMaterialClass;
}

static void finishLoadedObjecthkMemoryMeshMaterial(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMemoryMeshMaterial(f);
}

static void cleanupLoadedObjecthkMemoryMeshMaterial(void *p) {
    static_cast<hkMemoryMeshMaterial *>(p)->~hkMemoryMeshMaterial();
}

static const void *getVtablehkMemoryMeshMaterial() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkMemoryMeshMaterial)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkMemoryMeshMaterial(f);
    return u.pointer;
}

const hkTypeInfo hkMemoryMeshMaterialTypeInfo(
    "hkMemoryMeshMaterial",
    "!hkMemoryMeshMaterial",
    finishLoadedObjecthkMemoryMeshMaterial,
    cleanupLoadedObjecthkMemoryMeshMaterial,
    getVtablehkMemoryMeshMaterial(),
    sizeof(hkMemoryMeshMaterial));
