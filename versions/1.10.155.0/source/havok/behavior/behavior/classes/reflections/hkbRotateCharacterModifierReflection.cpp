#include "havok/behavior/behavior/modifier/rotatecharacter/hkbrotatecharactermodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbRotateCharacterModifierClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbRotateCharacterModifierTypeInfo;

static const hkRangeRealAttribute hkbRotateCharacterModifier_degreesPerSecond_hkRangeReal(-720.0f, 720.0f, -360.0f, 360.0f);
static const hkDescriptionAttribute hkbRotateCharacterModifier_degreesPerSecond_hkDescription = {"The speed of rotation."};
static const hkInternalCustomAttributes::Attribute hkbRotateCharacterModifier_degreesPerSecond_AttributesList[] = {
    {"hk.RangeReal", &hkbRotateCharacterModifier_degreesPerSecond_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbRotateCharacterModifier_degreesPerSecond_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbRotateCharacterModifier_degreesPerSecond_Attributes = {hkbRotateCharacterModifier_degreesPerSecond_AttributesList, 2};

static const hkRangeRealAttribute hkbRotateCharacterModifier_speedMultiplier_hkRangeReal(-1000.0f, 1000.0f, -100.0f, 100.0f);
static const hkDescriptionAttribute hkbRotateCharacterModifier_speedMultiplier_hkDescription = {"The speed of rotation multiplier.  The speed of rotation is multiplied by this factor."};
static const hkInternalCustomAttributes::Attribute hkbRotateCharacterModifier_speedMultiplier_AttributesList[] = {
    {"hk.RangeReal", &hkbRotateCharacterModifier_speedMultiplier_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbRotateCharacterModifier_speedMultiplier_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbRotateCharacterModifier_speedMultiplier_Attributes = {hkbRotateCharacterModifier_speedMultiplier_AttributesList, 2};

static const hkbRoleAttribute hkbRotateCharacterModifier_axisOfRotation_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbRotateCharacterModifier_axisOfRotation_hkDescription = {"The axis of rotation."};
static const hkInternalCustomAttributes::Attribute hkbRotateCharacterModifier_axisOfRotation_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbRotateCharacterModifier_axisOfRotation_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbRotateCharacterModifier_axisOfRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbRotateCharacterModifier_axisOfRotation_Attributes = {hkbRotateCharacterModifier_axisOfRotation_AttributesList, 2};

const hkInternalClassMember hkbRotateCharacterModifier::Members[] = {
    {"degreesPerSecond", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRotateCharacterModifier, m_degreesPerSecond), &hkbRotateCharacterModifier_degreesPerSecond_Attributes},
    {"speedMultiplier", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRotateCharacterModifier, m_speedMultiplier), &hkbRotateCharacterModifier_speedMultiplier_Attributes},
    {"axisOfRotation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRotateCharacterModifier, m_axisOfRotation), &hkbRotateCharacterModifier_axisOfRotation_Attributes},
    {"angle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbRotateCharacterModifier, m_angle), 0},
};

namespace {
struct hkbRotateCharacterModifier_DefaultStruct {
    int s_defaultOffsets[4];
    float m_degreesPerSecond;
    float m_speedMultiplier;
    float m_axisOfRotation[4];
};
const hkbRotateCharacterModifier_DefaultStruct hkbRotateCharacterModifier_Default = {
    {
        HK_OFFSET_OF(hkbRotateCharacterModifier_DefaultStruct, m_degreesPerSecond),
        HK_OFFSET_OF(hkbRotateCharacterModifier_DefaultStruct, m_speedMultiplier),
        HK_OFFSET_OF(hkbRotateCharacterModifier_DefaultStruct, m_axisOfRotation), -1
    },
    1.0f,
    1.0f,
    {1.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass hkbRotateCharacterModifierClass(
    "hkbRotateCharacterModifier",
    &hkbModifierClass,
    sizeof(hkbRotateCharacterModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbRotateCharacterModifier::Members),
    4,
    &hkbRotateCharacterModifier_Default,
    0,
    0,
    1);

const hkClass &hkbRotateCharacterModifier::staticClass() {
    return hkbRotateCharacterModifierClass;
}

static void finishLoadedObjecthkbRotateCharacterModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbRotateCharacterModifier(f);
}

static void cleanupLoadedObjecthkbRotateCharacterModifier(void *p) {
    static_cast<hkbRotateCharacterModifier *>(p)->~hkbRotateCharacterModifier();
}

static const void *getVtablehkbRotateCharacterModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbRotateCharacterModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbRotateCharacterModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbRotateCharacterModifierTypeInfo(
    "hkbRotateCharacterModifier",
    "!hkbRotateCharacterModifier",
    finishLoadedObjecthkbRotateCharacterModifier,
    cleanupLoadedObjecthkbRotateCharacterModifier,
    getVtablehkbRotateCharacterModifier(),
    sizeof(hkbRotateCharacterModifier));
