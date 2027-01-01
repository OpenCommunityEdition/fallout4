#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/dynamics/common/hkpmaterial.h"

extern const hkClass hkpMaterialClass;
extern const hkClassEnum *hkpMaterialResponseTypeEnum;
extern const hkTypeInfo hkpMaterialTypeInfo;

static const hkInternalClassEnumItem hkpMaterialResponseTypeEnumItems[] = {
    {0, "RESPONSE_INVALID"},
    {1, "RESPONSE_SIMPLE_CONTACT"},
    {2, "RESPONSE_REPORTING"},
    {3, "RESPONSE_NONE"},
    {4, "RESPONSE_MAX_ID"},
};

static const hkInternalClassEnum hkpMaterialEnums[] = {
    {"ResponseType", hkpMaterialResponseTypeEnumItems, 5, 0, 0},
};

const hkClassEnum *hkpMaterialResponseTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpMaterialEnums[0]);

const hkInternalClassMember hkpMaterial::Members[] = {
    {"responseType", 0, hkpMaterialResponseTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkpMaterial, m_responseType), 0},
    {"rollingFrictionMultiplier", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMaterial, m_rollingFrictionMultiplier), 0},
    {"friction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMaterial, m_friction), 0},
    {"restitution", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMaterial, m_restitution), 0},
};

namespace {
struct hkpMaterial_DefaultStruct {
    int s_defaultOffsets[4];
};
const hkpMaterial_DefaultStruct hkpMaterial_Default = {
    {-1, -2, -1, -1},
};
}  // namespace

const hkClass hkpMaterialClass(
    "hkpMaterial",
    0,
    sizeof(hkpMaterial),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpMaterialEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpMaterial::Members),
    4,
    &hkpMaterial_Default,
    0,
    0,
    2);

const hkClass &hkpMaterial::staticClass() {
    return hkpMaterialClass;
}

static void finishLoadedObjecthkpMaterial(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpMaterial(f);
}

static void cleanupLoadedObjecthkpMaterial(void *p) {
    static_cast<hkpMaterial *>(p)->~hkpMaterial();
}

const hkTypeInfo hkpMaterialTypeInfo(
    "hkpMaterial",
    "!hkpMaterial",
    finishLoadedObjecthkpMaterial,
    cleanupLoadedObjecthkpMaterial,
    0,
    sizeof(hkpMaterial));
