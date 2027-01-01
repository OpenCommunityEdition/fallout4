#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpprojectilegun.h"

extern const hkClass hknpProjectileGunClass;
extern const hkClass hkUiAttributeClass;
extern const hkClass hkRangeInt32AttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hknpFirstPersonGunClass;
extern const hkTypeInfo hknpProjectileGunTypeInfo;

static const hkUiAttribute hknpProjectileGun_maxProjectiles_hkUi = {true, true, hkUiAttribute::NONE, "Max Projectiles in World", "", "", false, false, false};
static const hkRangeInt32Attribute hknpProjectileGun_maxProjectiles_hkRangeInt32(0, 1000, 0, 1000);
static const hkInternalCustomAttributes::Attribute hknpProjectileGun_maxProjectiles_AttributesList[] = {
    {"hk.Ui", &hknpProjectileGun_maxProjectiles_hkUi, &hkUiAttributeClass},
    {"hk.RangeInt32", &hknpProjectileGun_maxProjectiles_hkRangeInt32, &hkRangeInt32AttributeClass},
};
static const hkInternalCustomAttributes hknpProjectileGun_maxProjectiles_Attributes = {hknpProjectileGun_maxProjectiles_AttributesList, 2};

static const hkRangeRealAttribute hknpProjectileGun_reloadTime_hkRangeReal(0.0f, 100.0f, 0.0f, 100.0f);
static const hkUiAttribute hknpProjectileGun_reloadTime_hkUi = {true, true, hkUiAttribute::NONE, "Reload delay", "", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hknpProjectileGun_reloadTime_AttributesList[] = {
    {"hk.RangeReal", &hknpProjectileGun_reloadTime_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Ui", &hknpProjectileGun_reloadTime_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hknpProjectileGun_reloadTime_Attributes = {hknpProjectileGun_reloadTime_AttributesList, 2};

static const hkInternalClassMember hknpProjectileGunClass_Members[] = {
    {"maxProjectiles", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpProjectileGun, m_maxProjectiles), &hknpProjectileGun_maxProjectiles_Attributes},
    {"reloadTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpProjectileGun, m_reloadTime), &hknpProjectileGun_reloadTime_Attributes},
    {"reload", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpProjectileGun, m_reload), 0},
    {"projectiles", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpProjectileGun, m_projectiles), 0},
    {"npWorld", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpProjectileGun, m_npWorld), 0},
};

namespace {
struct hknpProjectileGun_DefaultStruct {
    int s_defaultOffsets[5];
    int m_maxProjectiles;
    float m_reloadTime;
};
const hknpProjectileGun_DefaultStruct hknpProjectileGun_Default = {
    {
        HK_OFFSET_OF(hknpProjectileGun_DefaultStruct, m_maxProjectiles), HK_OFFSET_OF(hknpProjectileGun_DefaultStruct,
        m_reloadTime), -1, -1, -1
    },
    5,
    0.3f,
};
}  // namespace

const hkClass hknpProjectileGunClass(
    "hknpProjectileGun",
    &hknpFirstPersonGunClass,
    sizeof(hknpProjectileGun),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpProjectileGunClass_Members),
    5,
    &hknpProjectileGun_Default,
    0,
    0,
    0);

const hkClass &hknpProjectileGun::staticClass() {
    return hknpProjectileGunClass;
}

static void finishLoadedObjecthknpProjectileGun(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpProjectileGun(f);
}

static void cleanupLoadedObjecthknpProjectileGun(void *p) {
    static_cast<hknpProjectileGun *>(p)->~hknpProjectileGun();
}

static const void *getVtablehknpProjectileGun() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpProjectileGun)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpProjectileGun(f);
    return u.pointer;
}

const hkTypeInfo hknpProjectileGunTypeInfo(
    "hknpProjectileGun",
    "!hknpProjectileGun",
    finishLoadedObjecthknpProjectileGun,
    cleanupLoadedObjecthknpProjectileGun,
    getVtablehknpProjectileGun(),
    sizeof(hknpProjectileGun));
