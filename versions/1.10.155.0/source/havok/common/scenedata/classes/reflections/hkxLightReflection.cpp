#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/light/hkxlight.h"

extern const hkClass hkxLightClass;
extern const hkClassEnum *hkxLightLightTypeEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxLightTypeInfo;

static const hkInternalClassEnumItem hkxLightLightTypeEnumItems[] = {
    {0, "POINT_LIGHT"},
    {1, "DIRECTIONAL_LIGHT"},
    {2, "SPOT_LIGHT"},
};

static const hkInternalClassEnum hkxLightEnums[] = {
    {"LightType", hkxLightLightTypeEnumItems, 3, 0, 0},
};

const hkClassEnum *hkxLightLightTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkxLightEnums[0]);

static const hkInternalClassMember hkxLightClass_Members[] = {
    {"type", 0, hkxLightLightTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkxLight, m_type), 0},
    {"position", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxLight, m_position), 0},
    {"direction", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxLight, m_direction), 0},
    {"color", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxLight, m_color), 0},
    {"angle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxLight, m_angle), 0},
    {"range", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxLight, m_range), 0},
    {"fadeStart", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxLight, m_fadeStart), 0},
    {"fadeEnd", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxLight, m_fadeEnd), 0},
    {"decayRate", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxLight, m_decayRate), 0},
    {"intensity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxLight, m_intensity), 0},
    {"shadowCaster", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxLight, m_shadowCaster), 0},
};

const hkClass hkxLightClass(
    "hkxLight",
    &hkReferencedObjectClass,
    sizeof(hkxLight),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkxLightEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkxLightClass_Members),
    11,
    0,
    0,
    0,
    3);

const hkClass &hkxLight::staticClass() {
    return hkxLightClass;
}

static void finishLoadedObjecthkxLight(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxLight(f);
}

static void cleanupLoadedObjecthkxLight(void *p) {
    static_cast<hkxLight *>(p)->~hkxLight();
}

static const void *getVtablehkxLight() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxLight)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxLight(f);
    return u.pointer;
}

const hkTypeInfo hkxLightTypeInfo(
    "hkxLight",
    "!hkxLight",
    finishLoadedObjecthkxLight,
    cleanupLoadedObjecthkxLight,
    getVtablehkxLight(),
    sizeof(hkxLight));
