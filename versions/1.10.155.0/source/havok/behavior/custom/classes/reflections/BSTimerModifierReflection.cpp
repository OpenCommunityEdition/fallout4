#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/modifier/bstimer/bstimermodifier.h"

extern const hkClass BSTimerModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSTimerModifierTypeInfo;

static const hkbRoleAttribute BSTimerModifier_alarmTimeSeconds_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute BSTimerModifier_alarmTimeSeconds_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute BSTimerModifier_alarmTimeSeconds_hkDescription = {"An event is sent at this time."};
static const hkInternalCustomAttributes::Attribute BSTimerModifier_alarmTimeSeconds_AttributesList[] = {
    {"hkb.RoleAttribute", &BSTimerModifier_alarmTimeSeconds_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &BSTimerModifier_alarmTimeSeconds_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSTimerModifier_alarmTimeSeconds_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSTimerModifier_alarmTimeSeconds_Attributes = {BSTimerModifier_alarmTimeSeconds_AttributesList, 3};

static const hkDescriptionAttribute BSTimerModifier_alarmEvent_hkDescription = {"The event to send when the timer goes off."};
static const hkInternalCustomAttributes::Attribute BSTimerModifier_alarmEvent_AttributesList[] = {
    {"hk.Description", &BSTimerModifier_alarmEvent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSTimerModifier_alarmEvent_Attributes = {BSTimerModifier_alarmEvent_AttributesList, 1};

static const hkDescriptionAttribute BSTimerModifier_resetAlarm_hkDescription = {"Whether or not to reset the alarm when the timer expires."};
static const hkInternalCustomAttributes::Attribute BSTimerModifier_resetAlarm_AttributesList[] = {
    {"hk.Description", &BSTimerModifier_resetAlarm_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSTimerModifier_resetAlarm_Attributes = {BSTimerModifier_resetAlarm_AttributesList, 1};

static const hkInternalClassMember BSTimerModifierClass_Members[] = {
    {"alarmTimeSeconds", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSTimerModifier, m_alarmTimeSeconds), &BSTimerModifier_alarmTimeSeconds_Attributes},
    {"alarmEvent", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSTimerModifier, m_alarmEvent), &BSTimerModifier_alarmEvent_Attributes},
    {"resetAlarm", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSTimerModifier, m_resetAlarm), &BSTimerModifier_resetAlarm_Attributes},
    {"secondsElapsed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSTimerModifier, m_secondsElapsed), 0},
};

namespace {
struct BSTimerModifier_DefaultStruct {
    int s_defaultOffsets[4];
};
const BSTimerModifier_DefaultStruct BSTimerModifier_Default = {
    {-2, -1, -2, -1},
};
}  // namespace

const hkClass BSTimerModifierClass(
    "BSTimerModifier",
    &hkbModifierClass,
    sizeof(BSTimerModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSTimerModifierClass_Members),
    4,
    &BSTimerModifier_Default,
    0,
    0,
    0);

const hkClass &BSTimerModifier::staticClass() {
    return BSTimerModifierClass;
}

static void finishLoadedObjectBSTimerModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSTimerModifier(f);
}

static void cleanupLoadedObjectBSTimerModifier(void *p) {
    static_cast<BSTimerModifier *>(p)->~BSTimerModifier();
}

static const void *getVtableBSTimerModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSTimerModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSTimerModifier(f);
    return u.pointer;
}

const hkTypeInfo BSTimerModifierTypeInfo(
    "BSTimerModifier",
    "!BSTimerModifier",
    finishLoadedObjectBSTimerModifier,
    cleanupLoadedObjectBSTimerModifier,
    getVtableBSTimerModifier(),
    sizeof(BSTimerModifier));
