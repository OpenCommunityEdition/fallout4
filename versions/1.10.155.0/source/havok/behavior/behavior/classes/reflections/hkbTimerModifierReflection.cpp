#include "havok/behavior/behavior/modifier/timer/hkbtimermodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbTimerModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbTimerModifierTypeInfo;

static const hkbRoleAttribute hkbTimerModifier_alarmTimeSeconds_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbTimerModifier_alarmTimeSeconds_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbTimerModifier_alarmTimeSeconds_hkDescription = {"An event is sent at this time."};
static const hkInternalCustomAttributes::Attribute hkbTimerModifier_alarmTimeSeconds_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbTimerModifier_alarmTimeSeconds_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbTimerModifier_alarmTimeSeconds_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbTimerModifier_alarmTimeSeconds_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTimerModifier_alarmTimeSeconds_Attributes = {hkbTimerModifier_alarmTimeSeconds_AttributesList, 3};

static const hkDescriptionAttribute hkbTimerModifier_alarmEvent_hkDescription = {"The event to send when the timer goes off."};
static const hkInternalCustomAttributes::Attribute hkbTimerModifier_alarmEvent_AttributesList[] = {
    {"hk.Description", &hkbTimerModifier_alarmEvent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTimerModifier_alarmEvent_Attributes = {hkbTimerModifier_alarmEvent_AttributesList, 1};

const hkInternalClassMember hkbTimerModifier::Members[] = {
    {"alarmTimeSeconds", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTimerModifier, m_alarmTimeSeconds), &hkbTimerModifier_alarmTimeSeconds_Attributes},
    {"alarmEvent", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTimerModifier, m_alarmEvent), &hkbTimerModifier_alarmEvent_Attributes},
    {"secondsElapsed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbTimerModifier, m_secondsElapsed), 0},
};

namespace {
struct hkbTimerModifier_DefaultStruct {
    int s_defaultOffsets[3];
};
const hkbTimerModifier_DefaultStruct hkbTimerModifier_Default = {
    {-2, -1, -1},
};
}  // namespace

const hkClass hkbTimerModifierClass(
    "hkbTimerModifier",
    &hkbModifierClass,
    sizeof(hkbTimerModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbTimerModifier::Members),
    3,
    &hkbTimerModifier_Default,
    0,
    0,
    1);

const hkClass &hkbTimerModifier::staticClass() {
    return hkbTimerModifierClass;
}

static void finishLoadedObjecthkbTimerModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbTimerModifier(f);
}

static void cleanupLoadedObjecthkbTimerModifier(void *p) {
    static_cast<hkbTimerModifier *>(p)->~hkbTimerModifier();
}

static const void *getVtablehkbTimerModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbTimerModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbTimerModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbTimerModifierTypeInfo(
    "hkbTimerModifier",
    "!hkbTimerModifier",
    finishLoadedObjecthkbTimerModifier,
    cleanupLoadedObjecthkbTimerModifier,
    getVtablehkbTimerModifier(),
    sizeof(hkbTimerModifier));
