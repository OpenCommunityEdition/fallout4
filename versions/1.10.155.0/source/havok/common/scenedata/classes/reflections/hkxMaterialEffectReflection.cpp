#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/material/hkxmaterialeffect.h"

extern const hkClass hkxMaterialEffectClass;
extern const hkClassEnum *hkxMaterialEffectEffectTypeEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxMaterialEffectTypeInfo;

static const hkInternalClassEnumItem hkxMaterialEffectEffectTypeEnumItems[] = {
    {0, "EFFECT_TYPE_INVALID"},
    {1, "EFFECT_TYPE_UNKNOWN"},
    {2, "EFFECT_TYPE_HLSL_FX_INLINE"},
    {3, "EFFECT_TYPE_CG_FX_INLINE"},
    {4, "EFFECT_TYPE_HLSL_FX_FILENAME"},
    {5, "EFFECT_TYPE_CG_FX_FILENAME"},
    {6, "EFFECT_TYPE_MAX_ID"},
};

static const hkInternalClassEnum hkxMaterialEffectEnums[] = {
    {"EffectType", hkxMaterialEffectEffectTypeEnumItems, 7, 0, 0},
};

const hkClassEnum *hkxMaterialEffectEffectTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkxMaterialEffectEnums[0]);

static const hkInternalClassMember hkxMaterialEffectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMaterialEffect, m_name), 0},
    {"type", 0, hkxMaterialEffectEffectTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxMaterialEffect, m_type), 0},
    {"data", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxMaterialEffect, m_data), 0},
};

const hkClass hkxMaterialEffectClass(
    "hkxMaterialEffect",
    &hkReferencedObjectClass,
    sizeof(hkxMaterialEffect),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkxMaterialEffectEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkxMaterialEffectClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkxMaterialEffect::staticClass() {
    return hkxMaterialEffectClass;
}

static void finishLoadedObjecthkxMaterialEffect(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxMaterialEffect(f);
}

static void cleanupLoadedObjecthkxMaterialEffect(void *p) {
    static_cast<hkxMaterialEffect *>(p)->~hkxMaterialEffect();
}

static const void *getVtablehkxMaterialEffect() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxMaterialEffect)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxMaterialEffect(f);
    return u.pointer;
}

const hkTypeInfo hkxMaterialEffectTypeInfo(
    "hkxMaterialEffect",
    "!hkxMaterialEffect",
    finishLoadedObjecthkxMaterialEffect,
    cleanupLoadedObjecthkxMaterialEffect,
    getVtablehkxMaterialEffect(),
    sizeof(hkxMaterialEffect));
