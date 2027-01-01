#include "havok/behavior/custom/modifier/bsdisttrigger/bsdisttriggermodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSDistTriggerModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSDistTriggerModifierTypeInfo;

static const hkDescriptionAttribute BSDistTriggerModifier_targetPosition_hkDescription = {"The world space position from which the distance is calculated."};
static const hkInternalCustomAttributes::Attribute BSDistTriggerModifier_targetPosition_AttributesList[] = {
    {"hk.Description", &BSDistTriggerModifier_targetPosition_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDistTriggerModifier_targetPosition_Attributes = {BSDistTriggerModifier_targetPosition_AttributesList, 1};

static const hkbRoleAttribute BSDistTriggerModifier_distance_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSDistTriggerModifier_distance_hkDescription = {"The distance to the target position."};
static const hkInternalCustomAttributes::Attribute BSDistTriggerModifier_distance_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDistTriggerModifier_distance_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDistTriggerModifier_distance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDistTriggerModifier_distance_Attributes = {BSDistTriggerModifier_distance_AttributesList, 2};

static const hkRangeRealAttribute BSDistTriggerModifier_distanceTrigger_hkRangeReal(0.0f, 1000000.0f, 0.0f, 1000000.0f);
static const hkDescriptionAttribute BSDistTriggerModifier_distanceTrigger_hkDescription = {"The distance at which the event will be triggered."};
static const hkInternalCustomAttributes::Attribute BSDistTriggerModifier_distanceTrigger_AttributesList[] = {
    {"hk.RangeReal", &BSDistTriggerModifier_distanceTrigger_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDistTriggerModifier_distanceTrigger_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDistTriggerModifier_distanceTrigger_Attributes = {BSDistTriggerModifier_distanceTrigger_AttributesList, 2};

static const hkDescriptionAttribute BSDistTriggerModifier_triggerEvent_hkDescription = {"Event that is raised when the the distance is within the range of the trigger distance."};
static const hkInternalCustomAttributes::Attribute BSDistTriggerModifier_triggerEvent_AttributesList[] = {
    {"hk.Description", &BSDistTriggerModifier_triggerEvent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDistTriggerModifier_triggerEvent_Attributes = {BSDistTriggerModifier_triggerEvent_AttributesList, 1};

static const hkInternalClassMember BSDistTriggerModifierClass_Members[] = {
    {"targetPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDistTriggerModifier, m_targetPosition), &BSDistTriggerModifier_targetPosition_Attributes},
    {"distance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDistTriggerModifier, m_distance), &BSDistTriggerModifier_distance_Attributes},
    {"distanceTrigger", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDistTriggerModifier, m_distanceTrigger), &BSDistTriggerModifier_distanceTrigger_Attributes},
    {"triggerEvent", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDistTriggerModifier, m_triggerEvent), &BSDistTriggerModifier_triggerEvent_Attributes},
};

namespace {
struct BSDistTriggerModifier_DefaultStruct {
    int s_defaultOffsets[4];
    float m_targetPosition[4];
};
const BSDistTriggerModifier_DefaultStruct BSDistTriggerModifier_Default = {
    {HK_OFFSET_OF(BSDistTriggerModifier_DefaultStruct, m_targetPosition), -2, -2, -1},
    {0.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass BSDistTriggerModifierClass(
    "BSDistTriggerModifier",
    &hkbModifierClass,
    sizeof(BSDistTriggerModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSDistTriggerModifierClass_Members),
    4,
    &BSDistTriggerModifier_Default,
    0,
    0,
    1);

const hkClass &BSDistTriggerModifier::staticClass() {
    return BSDistTriggerModifierClass;
}

static void finishLoadedObjectBSDistTriggerModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSDistTriggerModifier(f);
}

static void cleanupLoadedObjectBSDistTriggerModifier(void *p) {
    static_cast<BSDistTriggerModifier *>(p)->~BSDistTriggerModifier();
}

static const void *getVtableBSDistTriggerModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSDistTriggerModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSDistTriggerModifier(f);
    return u.pointer;
}

const hkTypeInfo BSDistTriggerModifierTypeInfo(
    "BSDistTriggerModifier",
    "!BSDistTriggerModifier",
    finishLoadedObjectBSDistTriggerModifier,
    cleanupLoadedObjectBSDistTriggerModifier,
    getVtableBSDistTriggerModifier(),
    sizeof(BSDistTriggerModifier));
