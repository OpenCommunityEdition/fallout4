#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpballgun.h"

extern const hkClass hknpBallGunClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkClass hkSemanticsAttributeClass;
extern const hkClass hkRangeInt32AttributeClass;
extern const hkClass hknpFirstPersonGunClass;
extern const hkTypeInfo hknpBallGunTypeInfo;

static const hkRangeRealAttribute hknpBallGun_bulletRadius_hkRangeReal(0.0f, 100.0f, 0.0f, 1.0f);
static const hkUiAttribute hknpBallGun_bulletRadius_hkUi = {true, true, hkUiAttribute::NONE, "Radius", "Bullet", "", false, false, false};
static const hkSemanticsAttribute hknpBallGun_bulletRadius_hkSemantics = {hkSemanticsAttribute::DISTANCE};
static const hkInternalCustomAttributes::Attribute hknpBallGun_bulletRadius_AttributesList[] = {
    {"hk.RangeReal", &hknpBallGun_bulletRadius_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Ui", &hknpBallGun_bulletRadius_hkUi, &hkUiAttributeClass},
    {"hk.Semantics", &hknpBallGun_bulletRadius_hkSemantics, &hkSemanticsAttributeClass},
};
static const hkInternalCustomAttributes hknpBallGun_bulletRadius_Attributes = {hknpBallGun_bulletRadius_AttributesList, 3};

static const hkRangeRealAttribute hknpBallGun_bulletVelocity_hkRangeReal(0.0f, 10000.0f, 0.0f, 100.0f);
static const hkInternalCustomAttributes::Attribute hknpBallGun_bulletVelocity_AttributesList[] = {
    {"hk.RangeReal", &hknpBallGun_bulletVelocity_hkRangeReal, &hkRangeRealAttributeClass},
};
static const hkInternalCustomAttributes hknpBallGun_bulletVelocity_Attributes = {hknpBallGun_bulletVelocity_AttributesList, 1};

static const hkRangeRealAttribute hknpBallGun_bulletMass_hkRangeReal(0.0f, 1000000.0f, 0.0f, 100.0f);
static const hkUiAttribute hknpBallGun_bulletMass_hkUi = {true, true, hkUiAttribute::NONE, "Mass", "", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hknpBallGun_bulletMass_AttributesList[] = {
    {"hk.RangeReal", &hknpBallGun_bulletMass_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Ui", &hknpBallGun_bulletMass_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hknpBallGun_bulletMass_Attributes = {hknpBallGun_bulletMass_AttributesList, 2};

static const hkRangeRealAttribute hknpBallGun_damageMultiplier_hkRangeReal(0.0f, 10000.0f, 0.0f, 10.0f);
static const hkUiAttribute hknpBallGun_damageMultiplier_hkUi = {true, true, hkUiAttribute::NONE, "", "", "", true, false, false};
static const hkInternalCustomAttributes::Attribute hknpBallGun_damageMultiplier_AttributesList[] = {
    {"hk.RangeReal", &hknpBallGun_damageMultiplier_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Ui", &hknpBallGun_damageMultiplier_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hknpBallGun_damageMultiplier_Attributes = {hknpBallGun_damageMultiplier_AttributesList, 2};

static const hkUiAttribute hknpBallGun_maxBulletsInWorld_hkUi = {true, true, hkUiAttribute::NONE, "", "", "", false, false, false};
static const hkRangeInt32Attribute hknpBallGun_maxBulletsInWorld_hkRangeInt32(0, 100, 0, 100);
static const hkInternalCustomAttributes::Attribute hknpBallGun_maxBulletsInWorld_AttributesList[] = {
    {"hk.Ui", &hknpBallGun_maxBulletsInWorld_hkUi, &hkUiAttributeClass},
    {"hk.RangeInt32", &hknpBallGun_maxBulletsInWorld_hkRangeInt32, &hkRangeInt32AttributeClass},
};
static const hkInternalCustomAttributes hknpBallGun_maxBulletsInWorld_Attributes = {hknpBallGun_maxBulletsInWorld_AttributesList, 2};

static const hkRangeRealAttribute hknpBallGun_bulletOffsetFromCenter_hkRangeReal(-10000.0f, 100000.0f, -10000.0f, 100000.0f);
static const hkUiAttribute hknpBallGun_bulletOffsetFromCenter_hkUi = {true, true, hkUiAttribute::NONE, "Center Offset", "", "", false, false, false};
static const hkSemanticsAttribute hknpBallGun_bulletOffsetFromCenter_hkSemantics = {hkSemanticsAttribute::POSITION};
static const hkInternalCustomAttributes::Attribute hknpBallGun_bulletOffsetFromCenter_AttributesList[] = {
    {"hk.RangeReal", &hknpBallGun_bulletOffsetFromCenter_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Ui", &hknpBallGun_bulletOffsetFromCenter_hkUi, &hkUiAttributeClass},
    {"hk.Semantics", &hknpBallGun_bulletOffsetFromCenter_hkSemantics, &hkSemanticsAttributeClass},
};
static const hkInternalCustomAttributes hknpBallGun_bulletOffsetFromCenter_Attributes = {hknpBallGun_bulletOffsetFromCenter_AttributesList, 3};

const hkInternalClassMember hknpBallGun::Members[] = {
    {"bulletRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBallGun, m_bulletRadius), &hknpBallGun_bulletRadius_Attributes},
    {"bulletVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBallGun, m_bulletVelocity), &hknpBallGun_bulletVelocity_Attributes},
    {"bulletMass", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBallGun, m_bulletMass), &hknpBallGun_bulletMass_Attributes},
    {"damageMultiplier", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBallGun, m_damageMultiplier), &hknpBallGun_damageMultiplier_Attributes},
    {"maxBulletsInWorld", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBallGun, m_maxBulletsInWorld), &hknpBallGun_maxBulletsInWorld_Attributes},
    {"bulletOffsetFromCenter", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBallGun, m_bulletOffsetFromCenter), &hknpBallGun_bulletOffsetFromCenter_Attributes},
    {"addedBodyIds", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpBallGun, m_addedBodyIds), 0},
    {"materialId", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpBallGun, m_materialId), 0},
    {"motionPropertiesId", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpBallGun, m_motionPropertiesId), 0},
    {"bulletShape", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpBallGun, m_bulletShape), 0},
    {"raiseContactEvents", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpBallGun, m_raiseContactEvents), 0},
};

namespace {
struct hknpBallGun_DefaultStruct {
    int s_defaultOffsets[11];
    float m_bulletRadius;
    float m_bulletVelocity;
    float m_bulletMass;
    float m_damageMultiplier;
    int m_maxBulletsInWorld;
    float m_bulletOffsetFromCenter[4];
};
const hknpBallGun_DefaultStruct hknpBallGun_Default = {
    {
        HK_OFFSET_OF(hknpBallGun_DefaultStruct, m_bulletRadius), HK_OFFSET_OF(hknpBallGun_DefaultStruct, m_bulletVelocity),
        HK_OFFSET_OF(hknpBallGun_DefaultStruct, m_bulletMass), HK_OFFSET_OF(hknpBallGun_DefaultStruct, m_damageMultiplier),
        HK_OFFSET_OF(hknpBallGun_DefaultStruct, m_maxBulletsInWorld), HK_OFFSET_OF(hknpBallGun_DefaultStruct,
        m_bulletOffsetFromCenter), -1, -1, -1, -1, -1
    },
    0.2f,
    40.0f,
    50.0f,
    50.0f,
    100,
    {0.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass hknpBallGunClass(
    "hknpBallGun",
    &hknpFirstPersonGunClass,
    sizeof(hknpBallGun),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpBallGun::Members),
    11,
    &hknpBallGun_Default,
    0,
    0,
    0);

const hkClass &hknpBallGun::staticClass() {
    return hknpBallGunClass;
}

static void finishLoadedObjecthknpBallGun(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpBallGun(f);
}

static void cleanupLoadedObjecthknpBallGun(void *p) {
    static_cast<hknpBallGun *>(p)->~hknpBallGun();
}

static const void *getVtablehknpBallGun() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpBallGun)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpBallGun(f);
    return u.pointer;
}

const hkTypeInfo hknpBallGunTypeInfo(
    "hknpBallGun",
    "!hknpBallGun",
    finishLoadedObjecthknpBallGun,
    cleanupLoadedObjecthknpBallGun,
    getVtablehknpBallGun(),
    sizeof(hknpBallGun));
