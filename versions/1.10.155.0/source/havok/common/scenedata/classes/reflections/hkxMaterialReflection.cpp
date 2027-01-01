#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/material/hkxmaterial.h"

extern const hkClass hkxMaterialClass;
extern const hkClass hkxMaterialTextureStageClass;
extern const hkClass hkxMaterialPropertyClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxMaterialTextureStageTypeInfo;
extern const hkTypeInfo hkxMaterialPropertyTypeInfo;
extern const hkClassEnum *hkxMaterialUVMappingAlgorithmEnum;
extern const hkClassEnum *hkxMaterialTransparencyEnum;
extern const hkClass hkxAttributeHolderClass;
extern const hkTypeInfo hkxMaterialTypeInfo;

static const hkInternalClassMember hkxMaterial_TextureStageClass_Members[] = {
    {"texture", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxMaterial::TextureStage, m_texture), 0},
    {"usageHint", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkxMaterial::TextureStage, m_usageHint), 0},
    {"tcoordChannel", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterial::TextureStage, m_tcoordChannel), 0},
};

namespace {
struct hkxMaterialTextureStage_DefaultStruct {
    int s_defaultOffsets[3];
    int m_tcoordChannel;
};
const hkxMaterialTextureStage_DefaultStruct hkxMaterialTextureStage_Default = {
    {-1, -1, HK_OFFSET_OF(hkxMaterialTextureStage_DefaultStruct, m_tcoordChannel)},
    -1,
};
}  // namespace

const hkClass hkxMaterialTextureStageClass(
    "hkxMaterialTextureStage",
    0,
    sizeof(hkxMaterial::TextureStage),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxMaterial_TextureStageClass_Members),
    3,
    &hkxMaterialTextureStage_Default,
    0,
    0,
    1);

const hkClass &hkxMaterial::TextureStage::staticClass() {
    return hkxMaterialTextureStageClass;
}

static void finishLoadedObjecthkxMaterialTextureStage(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxMaterial::TextureStage(f);
}

static void cleanupLoadedObjecthkxMaterialTextureStage(void *p) {
    static_cast<hkxMaterial::TextureStage *>(p)->~TextureStage();
}

const hkTypeInfo hkxMaterialTextureStageTypeInfo(
    "hkxMaterialTextureStage",
    "!hkxMaterial::TextureStage",
    finishLoadedObjecthkxMaterialTextureStage,
    cleanupLoadedObjecthkxMaterialTextureStage,
    0,
    sizeof(hkxMaterial::TextureStage));

static const hkInternalClassMember hkxMaterial_PropertyClass_Members[] = {
    {"key", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterial::Property, m_key), 0},
    {"value", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterial::Property, m_value), 0},
};

const hkClass hkxMaterialPropertyClass(
    "hkxMaterialProperty",
    0,
    sizeof(hkxMaterial::Property),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxMaterial_PropertyClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkxMaterial::Property::staticClass() {
    return hkxMaterialPropertyClass;
}

static void finishLoadedObjecthkxMaterialProperty(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxMaterial::Property(f);
}

static void cleanupLoadedObjecthkxMaterialProperty(void *p) {
    static_cast<hkxMaterial::Property *>(p)->~Property();
}

const hkTypeInfo hkxMaterialPropertyTypeInfo(
    "hkxMaterialProperty",
    "!hkxMaterial::Property",
    finishLoadedObjecthkxMaterialProperty,
    cleanupLoadedObjecthkxMaterialProperty,
    0,
    sizeof(hkxMaterial::Property));

static const hkInternalClassEnumItem hkxMaterialTextureTypeEnumItems[] = {
    {0, "TEX_UNKNOWN"},
    {1, "TEX_DIFFUSE"},
    {2, "TEX_REFLECTION"},
    {3, "TEX_BUMP"},
    {4, "TEX_NORMAL"},
    {5, "TEX_DISPLACEMENT"},
    {6, "TEX_SPECULAR"},
    {7, "TEX_SPECULARANDGLOSS"},
    {8, "TEX_OPACITY"},
    {9, "TEX_EMISSIVE"},
    {10, "TEX_REFRACTION"},
    {11, "TEX_GLOSS"},
    {12, "TEX_DOMINANTS"},
    {13, "TEX_NOTEXPORTED"},
};

static const hkInternalClassEnumItem hkxMaterialPropertyKeyEnumItems[] = {
    {1, "PROPERTY_MTL_TYPE_BLEND"},
    {256, "PROPERTY_MTL_UV_ID_STAGE0"},
    {257, "PROPERTY_MTL_UV_ID_STAGE1"},
    {258, "PROPERTY_MTL_UV_ID_STAGE2"},
    {259, "PROPERTY_MTL_UV_ID_STAGE3"},
    {260, "PROPERTY_MTL_UV_ID_STAGE4"},
    {261, "PROPERTY_MTL_UV_ID_STAGE5"},
    {262, "PROPERTY_MTL_UV_ID_STAGE6"},
    {263, "PROPERTY_MTL_UV_ID_STAGE7"},
    {264, "PROPERTY_MTL_UV_ID_STAGE8"},
    {265, "PROPERTY_MTL_UV_ID_STAGE9"},
    {266, "PROPERTY_MTL_UV_ID_STAGE10"},
    {267, "PROPERTY_MTL_UV_ID_STAGE11"},
    {268, "PROPERTY_MTL_UV_ID_STAGE12"},
    {269, "PROPERTY_MTL_UV_ID_STAGE13"},
    {270, "PROPERTY_MTL_UV_ID_STAGE14"},
    {271, "PROPERTY_MTL_UV_ID_STAGE15"},
    {272, "PROPERTY_MTL_UV_ID_STAGE_MAX"},
};

static const hkInternalClassEnumItem hkxMaterialUVMappingAlgorithmEnumItems[] = {
    {0, "UVMA_SRT"},
    {1, "UVMA_TRS"},
    {2, "UVMA_3DSMAX_STYLE"},
    {3, "UVMA_MAYA_STYLE"},
};

static const hkInternalClassEnumItem hkxMaterialTransparencyEnumItems[] = {
    {0, "transp_none"},
    {2, "transp_alpha"},
    {3, "transp_additive"},
    {4, "transp_colorkey"},
    {9, "transp_subtractive"},
};

static const hkInternalClassEnum hkxMaterialEnums[] = {
    {"TextureType", hkxMaterialTextureTypeEnumItems, 14, 0, 0},
    {"PropertyKey", hkxMaterialPropertyKeyEnumItems, 18, 0, 0},
    {"UVMappingAlgorithm", hkxMaterialUVMappingAlgorithmEnumItems, 4, 0, 0},
    {"Transparency", hkxMaterialTransparencyEnumItems, 5, 0, 0},
};

const hkClassEnum *hkxMaterialTextureTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkxMaterialEnums[0]);
const hkClassEnum *hkxMaterialPropertyKeyEnum = reinterpret_cast<const hkClassEnum *>(&hkxMaterialEnums[1]);
const hkClassEnum *hkxMaterialUVMappingAlgorithmEnum = reinterpret_cast<const hkClassEnum *>(&hkxMaterialEnums[2]);
const hkClassEnum *hkxMaterialTransparencyEnum = reinterpret_cast<const hkClassEnum *>(&hkxMaterialEnums[3]);

const hkInternalClassMember hkxMaterial::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterial, m_name), 0},
    {"stages", &hkxMaterialTextureStageClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxMaterial, m_stages), 0},
    {"diffuseColor", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterial, m_diffuseColor), 0},
    {"ambientColor", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterial, m_ambientColor), 0},
    {"specularColor", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterial, m_specularColor), 0},
    {"emissiveColor", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterial, m_emissiveColor), 0},
    {"subMaterials", &hkxMaterialClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxMaterial, m_subMaterials), 0},
    {"extraData", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxMaterial, m_extraData), 0},
    {"uvMapScale", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkxMaterial, m_uvMapScale), 0},
    {"uvMapOffset", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkxMaterial, m_uvMapOffset), 0},
    {"uvMapRotation", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterial, m_uvMapRotation), 0},
    {"uvMapAlgorithm", 0, hkxMaterialUVMappingAlgorithmEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkxMaterial, m_uvMapAlgorithm), 0},
    {"specularMultiplier", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterial, m_specularMultiplier), 0},
    {"specularExponent", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterial, m_specularExponent), 0},
    {"transparency", 0, hkxMaterialTransparencyEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxMaterial, m_transparency), 0},
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterial, m_userData), 0},
    {"properties", &hkxMaterialPropertyClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxMaterial, m_properties), 0},
};

namespace {
struct hkxMaterial_DefaultStruct {
    int s_defaultOffsets[17];
    float m_uvMapScale[2];
    float m_uvMapOffset[2];
    float m_uvMapRotation;
    unsigned int m_uvMapAlgorithm;
};
const hkxMaterial_DefaultStruct hkxMaterial_Default = {
    {
        -1, -1, -1, -1, -1, -1, -1, -1, HK_OFFSET_OF(hkxMaterial_DefaultStruct, m_uvMapScale),
        HK_OFFSET_OF(hkxMaterial_DefaultStruct, m_uvMapOffset), HK_OFFSET_OF(hkxMaterial_DefaultStruct, m_uvMapRotation),
        HK_OFFSET_OF(hkxMaterial_DefaultStruct, m_uvMapAlgorithm), -1, -1, -1, -2, -1
    },
    {1.0f, 1.0f},
    {0.0f, 0.0f},
    0.0f,
    2,
};
}  // namespace

const hkClass hkxMaterialClass(
    "hkxMaterial",
    &hkxAttributeHolderClass,
    sizeof(hkxMaterial),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkxMaterialEnums),
    4,
    reinterpret_cast<const hkClassMember *>(hkxMaterial::Members),
    17,
    &hkxMaterial_Default,
    0,
    0,
    5);

const hkClass &hkxMaterial::staticClass() {
    return hkxMaterialClass;
}

static void finishLoadedObjecthkxMaterial(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxMaterial(f);
}

static void cleanupLoadedObjecthkxMaterial(void *p) {
    static_cast<hkxMaterial *>(p)->~hkxMaterial();
}

static const void *getVtablehkxMaterial() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxMaterial)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxMaterial(f);
    return u.pointer;
}

const hkTypeInfo hkxMaterialTypeInfo(
    "hkxMaterial",
    "!hkxMaterial",
    finishLoadedObjecthkxMaterial,
    cleanupLoadedObjecthkxMaterial,
    getVtablehkxMaterial(),
    sizeof(hkxMaterial));
