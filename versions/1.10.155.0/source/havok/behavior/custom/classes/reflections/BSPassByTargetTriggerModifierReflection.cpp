#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/custom/modifier/bspassbytargettrigger/bspassbytargettriggermodifier.h"

extern const hkClass BSPassByTargetTriggerModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSPassByTargetTriggerModifierTypeInfo;

static const hkDescriptionAttribute BSPassByTargetTriggerModifier_targetPosition_hkDescription = {"The target position."};
static const hkInternalCustomAttributes::Attribute BSPassByTargetTriggerModifier_targetPosition_AttributesList[] = {
    {"hk.Description", &BSPassByTargetTriggerModifier_targetPosition_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSPassByTargetTriggerModifier_targetPosition_Attributes = {BSPassByTargetTriggerModifier_targetPosition_AttributesList, 1};

static const hkRangeRealAttribute BSPassByTargetTriggerModifier_radius_hkRangeReal(0.0f, 999999.0f, 0.0f, 999999.0f);
static const hkDescriptionAttribute BSPassByTargetTriggerModifier_radius_hkDescription = {"The radius at which the pass by can trigger"};
static const hkInternalCustomAttributes::Attribute BSPassByTargetTriggerModifier_radius_AttributesList[] = {
    {"hk.RangeReal", &BSPassByTargetTriggerModifier_radius_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSPassByTargetTriggerModifier_radius_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSPassByTargetTriggerModifier_radius_Attributes = {BSPassByTargetTriggerModifier_radius_AttributesList, 2};

static const hkDescriptionAttribute BSPassByTargetTriggerModifier_movementDirection_hkDescription = {"The movement direction."};
static const hkInternalCustomAttributes::Attribute BSPassByTargetTriggerModifier_movementDirection_AttributesList[] = {
    {"hk.Description", &BSPassByTargetTriggerModifier_movementDirection_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSPassByTargetTriggerModifier_movementDirection_Attributes = {BSPassByTargetTriggerModifier_movementDirection_AttributesList, 1};

static const hkDescriptionAttribute BSPassByTargetTriggerModifier_triggerEvent_hkDescription = {"Event that is raised when the target is passed by."};
static const hkInternalCustomAttributes::Attribute BSPassByTargetTriggerModifier_triggerEvent_AttributesList[] = {
    {"hk.Description", &BSPassByTargetTriggerModifier_triggerEvent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSPassByTargetTriggerModifier_triggerEvent_Attributes = {BSPassByTargetTriggerModifier_triggerEvent_AttributesList, 1};

static const hkInternalClassMember BSPassByTargetTriggerModifierClass_Members[] = {
    {"targetPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSPassByTargetTriggerModifier, m_targetPosition), &BSPassByTargetTriggerModifier_targetPosition_Attributes},
    {"radius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSPassByTargetTriggerModifier, m_radius), &BSPassByTargetTriggerModifier_radius_Attributes},
    {"movementDirection", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSPassByTargetTriggerModifier, m_movementDirection), &BSPassByTargetTriggerModifier_movementDirection_Attributes},
    {"triggerEvent", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSPassByTargetTriggerModifier, m_triggerEvent), &BSPassByTargetTriggerModifier_triggerEvent_Attributes},
    {"targetPassed", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSPassByTargetTriggerModifier, m_targetPassed), 0},
};

namespace {
struct BSPassByTargetTriggerModifier_DefaultStruct {
    int s_defaultOffsets[5];
    float m_targetPosition[4];
    float m_movementDirection[4];
};
const BSPassByTargetTriggerModifier_DefaultStruct BSPassByTargetTriggerModifier_Default = {
    {
        HK_OFFSET_OF(BSPassByTargetTriggerModifier_DefaultStruct, m_targetPosition), -2,
        HK_OFFSET_OF(BSPassByTargetTriggerModifier_DefaultStruct, m_movementDirection), -1, -1
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass BSPassByTargetTriggerModifierClass(
    "BSPassByTargetTriggerModifier",
    &hkbModifierClass,
    sizeof(BSPassByTargetTriggerModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSPassByTargetTriggerModifierClass_Members),
    5,
    &BSPassByTargetTriggerModifier_Default,
    0,
    0,
    1);

const hkClass &BSPassByTargetTriggerModifier::staticClass() {
    return BSPassByTargetTriggerModifierClass;
}

static void finishLoadedObjectBSPassByTargetTriggerModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSPassByTargetTriggerModifier(f);
}

static void cleanupLoadedObjectBSPassByTargetTriggerModifier(void *p) {
    static_cast<BSPassByTargetTriggerModifier *>(p)->~BSPassByTargetTriggerModifier();
}

static const void *getVtableBSPassByTargetTriggerModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSPassByTargetTriggerModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSPassByTargetTriggerModifier(f);
    return u.pointer;
}

const hkTypeInfo BSPassByTargetTriggerModifierTypeInfo(
    "BSPassByTargetTriggerModifier",
    "!BSPassByTargetTriggerModifier",
    finishLoadedObjectBSPassByTargetTriggerModifier,
    cleanupLoadedObjectBSPassByTargetTriggerModifier,
    getVtableBSPassByTargetTriggerModifier(),
    sizeof(BSPassByTargetTriggerModifier));
