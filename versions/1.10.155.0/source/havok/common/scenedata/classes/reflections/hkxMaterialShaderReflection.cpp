#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/material/hkxmaterialshader.h"

extern const hkClass hkxMaterialShaderClass;
extern const hkClassEnum *hkxMaterialShaderShaderTypeEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxMaterialShaderTypeInfo;

static const hkInternalClassEnumItem hkxMaterialShaderShaderTypeEnumItems[] = {
    {0, "EFFECT_TYPE_INVALID"},
    {1, "EFFECT_TYPE_UNKNOWN"},
    {2, "EFFECT_TYPE_HLSL_INLINE"},
    {3, "EFFECT_TYPE_CG_INLINE"},
    {4, "EFFECT_TYPE_HLSL_FILENAME"},
    {5, "EFFECT_TYPE_CG_FILENAME"},
    {6, "EFFECT_TYPE_MAX_ID"},
};

static const hkInternalClassEnum hkxMaterialShaderEnums[] = {
    {"ShaderType", hkxMaterialShaderShaderTypeEnumItems, 7, 0, 0},
};

const hkClassEnum *hkxMaterialShaderShaderTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkxMaterialShaderEnums[0]);

static const hkInternalClassMember hkxMaterialShaderClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterialShader, m_name), 0},
    {"type", 0, hkxMaterialShaderShaderTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxMaterialShader, m_type), 0},
    {"vertexEntryName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterialShader, m_vertexEntryName), 0},
    {"geomEntryName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterialShader, m_geomEntryName), 0},
    {"pixelEntryName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterialShader, m_pixelEntryName), 0},
    {"data", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxMaterialShader, m_data), 0},
};

const hkClass hkxMaterialShaderClass(
    "hkxMaterialShader",
    &hkReferencedObjectClass,
    sizeof(hkxMaterialShader),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkxMaterialShaderEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkxMaterialShaderClass_Members),
    6,
    0,
    0,
    0,
    1);

const hkClass &hkxMaterialShader::staticClass() {
    return hkxMaterialShaderClass;
}

static void finishLoadedObjecthkxMaterialShader(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxMaterialShader(f);
}

static void cleanupLoadedObjecthkxMaterialShader(void *p) {
    static_cast<hkxMaterialShader *>(p)->~hkxMaterialShader();
}

static const void *getVtablehkxMaterialShader() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxMaterialShader)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxMaterialShader(f);
    return u.pointer;
}

const hkTypeInfo hkxMaterialShaderTypeInfo(
    "hkxMaterialShader",
    "!hkxMaterialShader",
    finishLoadedObjecthkxMaterialShader,
    cleanupLoadedObjecthkxMaterialShader,
    getVtablehkxMaterialShader(),
    sizeof(hkxMaterialShader));
