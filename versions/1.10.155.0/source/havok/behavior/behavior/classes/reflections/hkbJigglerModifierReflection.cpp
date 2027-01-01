#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/modifier/jiggler/hkbjigglermodifier.h"

extern const hkClass hkbJigglerModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbJigglerGroupClass;
extern const hkClassEnum *hkbJigglerModifierJiggleCoordinatesEnum;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbJigglerModifierTypeInfo;

static const hkInternalClassEnumItem hkbJigglerModifierJiggleCoordinatesEnumItems[] = {
    {0, "JIGGLE_IN_WORLD_COORDINATES"},
    {1, "JIGGLE_IN_MODEL_COORDINATES"},
};

static const hkInternalClassEnum hkbJigglerModifierEnums[] = {
    {"JiggleCoordinates", hkbJigglerModifierJiggleCoordinatesEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbJigglerModifierJiggleCoordinatesEnum = reinterpret_cast<const hkClassEnum *>(&hkbJigglerModifierEnums[0]);

static const hkbRoleAttribute hkbJigglerModifier_jigglerGroups_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute hkbJigglerModifier_jigglerGroups_hkDescription = {"The groups of bones for which the same jiggler settings will be applied."};
static const hkInternalCustomAttributes::Attribute hkbJigglerModifier_jigglerGroups_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbJigglerModifier_jigglerGroups_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbJigglerModifier_jigglerGroups_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbJigglerModifier_jigglerGroups_Attributes = {hkbJigglerModifier_jigglerGroups_AttributesList, 2};

static const hkDescriptionAttribute hkbJigglerModifier_jiggleCoordinates_hkDescription = {"Whether to jiggle in world space or model space."};
static const hkInternalCustomAttributes::Attribute hkbJigglerModifier_jiggleCoordinates_AttributesList[] = {
    {"hk.Description", &hkbJigglerModifier_jiggleCoordinates_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbJigglerModifier_jiggleCoordinates_Attributes = {hkbJigglerModifier_jiggleCoordinates_AttributesList, 1};

const hkInternalClassMember hkbJigglerModifier::Members[] = {
    {"jigglerGroups", &hkbJigglerGroupClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbJigglerModifier, m_jigglerGroups), &hkbJigglerModifier_jigglerGroups_Attributes},
    {"jiggleCoordinates", 0, hkbJigglerModifierJiggleCoordinatesEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbJigglerModifier, m_jiggleCoordinates), &hkbJigglerModifier_jiggleCoordinates_Attributes},
    {"currentVelocitiesWS", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbJigglerModifier, m_currentVelocitiesWS), 0},
    {"currentPositions", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbJigglerModifier, m_currentPositions), 0},
    {"timeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbJigglerModifier, m_timeStep), 0},
    {"initNextModify", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbJigglerModifier, m_initNextModify), 0},
};

namespace {
struct hkbJigglerModifier_DefaultStruct {
    int s_defaultOffsets[6];
    signed char m_jiggleCoordinates;
};
const hkbJigglerModifier_DefaultStruct hkbJigglerModifier_Default = {
    {-1, HK_OFFSET_OF(hkbJigglerModifier_DefaultStruct, m_jiggleCoordinates), -1, -1, -1, -1},
    0,
};
}  // namespace

const hkClass hkbJigglerModifierClass(
    "hkbJigglerModifier",
    &hkbModifierClass,
    sizeof(hkbJigglerModifier),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbJigglerModifierEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbJigglerModifier::Members),
    6,
    &hkbJigglerModifier_Default,
    0,
    0,
    1);

const hkClass &hkbJigglerModifier::staticClass() {
    return hkbJigglerModifierClass;
}

static void finishLoadedObjecthkbJigglerModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbJigglerModifier(f);
}

static void cleanupLoadedObjecthkbJigglerModifier(void *p) {
    static_cast<hkbJigglerModifier *>(p)->~hkbJigglerModifier();
}

static const void *getVtablehkbJigglerModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbJigglerModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbJigglerModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbJigglerModifierTypeInfo(
    "hkbJigglerModifier",
    "!hkbJigglerModifier",
    finishLoadedObjecthkbJigglerModifier,
    cleanupLoadedObjecthkbJigglerModifier,
    getVtablehkbJigglerModifier(),
    sizeof(hkbJigglerModifier));
