#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshtexture.h"

extern const hkClass hkMemoryMeshTextureClass;
extern const hkClassEnum *hkMeshTextureFormatEnum;
extern const hkClassEnum *hkMeshTextureFilterModeEnum;
extern const hkClassEnum *hkMeshTextureTextureUsageTypeEnum;
extern const hkClass hkMeshTextureClass;
extern const hkTypeInfo hkMemoryMeshTextureTypeInfo;

const hkInternalClassMember hkMemoryMeshTexture::Members[] = {
    {"filename", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshTexture, m_filename), 0},
    {"data", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkMemoryMeshTexture, m_data), 0},
    {"format", 0, hkMeshTextureFormatEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkMemoryMeshTexture, m_format), 0},
    {"hasMipMaps", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshTexture, m_hasMipMaps), 0},
    {"filterMode", 0, hkMeshTextureFilterModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkMemoryMeshTexture, m_filterMode), 0},
    {"usageHint", 0, hkMeshTextureTextureUsageTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkMemoryMeshTexture, m_usageHint), 0},
    {"textureCoordChannel", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshTexture, m_textureCoordChannel), 0},
};

const hkClass hkMemoryMeshTextureClass(
    "hkMemoryMeshTexture",
    &hkMeshTextureClass,
    sizeof(hkMemoryMeshTexture),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMemoryMeshTexture::Members),
    7,
    0,
    0,
    0,
    2);

const hkClass &hkMemoryMeshTexture::staticClass() {
    return hkMemoryMeshTextureClass;
}

static void finishLoadedObjecthkMemoryMeshTexture(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMemoryMeshTexture(f);
}

static void cleanupLoadedObjecthkMemoryMeshTexture(void *p) {
    static_cast<hkMemoryMeshTexture *>(p)->~hkMemoryMeshTexture();
}

static const void *getVtablehkMemoryMeshTexture() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkMemoryMeshTexture)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkMemoryMeshTexture(f);
    return u.pointer;
}

const hkTypeInfo hkMemoryMeshTextureTypeInfo(
    "hkMemoryMeshTexture",
    "!hkMemoryMeshTexture",
    finishLoadedObjecthkMemoryMeshTexture,
    cleanupLoadedObjecthkMemoryMeshTexture,
    getVtablehkMemoryMeshTexture(),
    sizeof(hkMemoryMeshTexture));
