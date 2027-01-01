#include "havok/behavior/custom/modifier/bsrandomalarm/bsrandomalarmmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSRandomAlarmModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSRandomAlarmModifierTypeInfo;

static const hkbRoleAttribute BSRandomAlarmModifier_alarmTimeSecondsMin_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute BSRandomAlarmModifier_alarmTimeSecondsMin_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute BSRandomAlarmModifier_alarmTimeSecondsMin_hkDescription = {"The minimum amount of time before the timer goes off."};
static const hkInternalCustomAttributes::Attribute BSRandomAlarmModifier_alarmTimeSecondsMin_AttributesList[] = {
    {"hkb.RoleAttribute", &BSRandomAlarmModifier_alarmTimeSecondsMin_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &BSRandomAlarmModifier_alarmTimeSecondsMin_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSRandomAlarmModifier_alarmTimeSecondsMin_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSRandomAlarmModifier_alarmTimeSecondsMin_Attributes = {BSRandomAlarmModifier_alarmTimeSecondsMin_AttributesList, 3};

static const hkbRoleAttribute BSRandomAlarmModifier_alarmTimeSecondsMax_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute BSRandomAlarmModifier_alarmTimeSecondsMax_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute BSRandomAlarmModifier_alarmTimeSecondsMax_hkDescription = {"The maximum amount of time before the timer goes off."};
static const hkInternalCustomAttributes::Attribute BSRandomAlarmModifier_alarmTimeSecondsMax_AttributesList[] = {
    {"hkb.RoleAttribute", &BSRandomAlarmModifier_alarmTimeSecondsMax_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &BSRandomAlarmModifier_alarmTimeSecondsMax_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSRandomAlarmModifier_alarmTimeSecondsMax_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSRandomAlarmModifier_alarmTimeSecondsMax_Attributes = {BSRandomAlarmModifier_alarmTimeSecondsMax_AttributesList, 3};

static const hkDescriptionAttribute BSRandomAlarmModifier_alarmEvent_hkDescription = {"The event to send when the timer goes off."};
static const hkInternalCustomAttributes::Attribute BSRandomAlarmModifier_alarmEvent_AttributesList[] = {
    {"hk.Description", &BSRandomAlarmModifier_alarmEvent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSRandomAlarmModifier_alarmEvent_Attributes = {BSRandomAlarmModifier_alarmEvent_AttributesList, 1};

static const hkDescriptionAttribute BSRandomAlarmModifier_resetAlarm_hkDescription = {"Whether or not to reset the alarm when the timer expires."};
static const hkInternalCustomAttributes::Attribute BSRandomAlarmModifier_resetAlarm_AttributesList[] = {
    {"hk.Description", &BSRandomAlarmModifier_resetAlarm_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSRandomAlarmModifier_resetAlarm_Attributes = {BSRandomAlarmModifier_resetAlarm_AttributesList, 1};

const hkInternalClassMember BSRandomAlarmModifier::Members[] = {
    {"alarmTimeSecondsMin", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSRandomAlarmModifier, m_alarmTimeSecondsMin), &BSRandomAlarmModifier_alarmTimeSecondsMin_Attributes},
    {"alarmTimeSecondsMax", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSRandomAlarmModifier, m_alarmTimeSecondsMax), &BSRandomAlarmModifier_alarmTimeSecondsMax_Attributes},
    {"alarmEvent", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSRandomAlarmModifier, m_alarmEvent), &BSRandomAlarmModifier_alarmEvent_Attributes},
    {"resetAlarm", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSRandomAlarmModifier, m_resetAlarm), &BSRandomAlarmModifier_resetAlarm_Attributes},
    {"secondsRemaining", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSRandomAlarmModifier, m_secondsRemaining), 0},
};

namespace {
struct BSRandomAlarmModifier_DefaultStruct {
    int s_defaultOffsets[5];
    float m_alarmTimeSecondsMax;
};
const BSRandomAlarmModifier_DefaultStruct BSRandomAlarmModifier_Default = {
    {-2, HK_OFFSET_OF(BSRandomAlarmModifier_DefaultStruct, m_alarmTimeSecondsMax), -1, -2, -1},
    1.0f,
};
}  // namespace

const hkClass BSRandomAlarmModifierClass(
    "BSRandomAlarmModifier",
    &hkbModifierClass,
    sizeof(BSRandomAlarmModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSRandomAlarmModifier::Members),
    5,
    &BSRandomAlarmModifier_Default,
    0,
    0,
    0);

const hkClass &BSRandomAlarmModifier::staticClass() {
    return BSRandomAlarmModifierClass;
}

static void finishLoadedObjectBSRandomAlarmModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSRandomAlarmModifier(f);
}

static void cleanupLoadedObjectBSRandomAlarmModifier(void *p) {
    static_cast<BSRandomAlarmModifier *>(p)->~BSRandomAlarmModifier();
}

static const void *getVtableBSRandomAlarmModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSRandomAlarmModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSRandomAlarmModifier(f);
    return u.pointer;
}

const hkTypeInfo BSRandomAlarmModifierTypeInfo(
    "BSRandomAlarmModifier",
    "!BSRandomAlarmModifier",
    finishLoadedObjectBSRandomAlarmModifier,
    cleanupLoadedObjectBSRandomAlarmModifier,
    getVtableBSRandomAlarmModifier(),
    sizeof(BSRandomAlarmModifier));
