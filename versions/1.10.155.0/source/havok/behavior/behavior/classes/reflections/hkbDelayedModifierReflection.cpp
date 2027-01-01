#include "havok/behavior/behavior/modifier/delayed/hkbdelayedmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbDelayedModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierWrapperClass;
extern const hkTypeInfo hkbDelayedModifierTypeInfo;

static const hkbRoleAttribute hkbDelayedModifier_delaySeconds_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbDelayedModifier_delaySeconds_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbDelayedModifier_delaySeconds_hkDescription = {"The number of seconds to delay before applying the modifier."};
static const hkInternalCustomAttributes::Attribute hkbDelayedModifier_delaySeconds_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbDelayedModifier_delaySeconds_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbDelayedModifier_delaySeconds_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbDelayedModifier_delaySeconds_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDelayedModifier_delaySeconds_Attributes = {hkbDelayedModifier_delaySeconds_AttributesList, 3};

static const hkbRoleAttribute hkbDelayedModifier_durationSeconds_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbDelayedModifier_durationSeconds_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbDelayedModifier_durationSeconds_hkDescription = {"The number of seconds to apply the modifier after the delay.  Set this to zero to apply the modifier indefinitely."};
static const hkInternalCustomAttributes::Attribute hkbDelayedModifier_durationSeconds_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbDelayedModifier_durationSeconds_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbDelayedModifier_durationSeconds_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbDelayedModifier_durationSeconds_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDelayedModifier_durationSeconds_Attributes = {hkbDelayedModifier_durationSeconds_AttributesList, 3};

const hkInternalClassMember hkbDelayedModifier::Members[] = {
    {"delaySeconds", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDelayedModifier, m_delaySeconds), &hkbDelayedModifier_delaySeconds_Attributes},
    {"durationSeconds", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDelayedModifier, m_durationSeconds), &hkbDelayedModifier_durationSeconds_Attributes},
    {"secondsElapsed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbDelayedModifier, m_secondsElapsed), 0},
    {"isActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbDelayedModifier, m_isActive), 0},
};

namespace {
struct hkbDelayedModifier_DefaultStruct {
    int s_defaultOffsets[4];
};
const hkbDelayedModifier_DefaultStruct hkbDelayedModifier_Default = {
    {-2, -2, -1, -1},
};
}  // namespace

const hkClass hkbDelayedModifierClass(
    "hkbDelayedModifier",
    &hkbModifierWrapperClass,
    sizeof(hkbDelayedModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbDelayedModifier::Members),
    4,
    &hkbDelayedModifier_Default,
    0,
    0,
    0);

const hkClass &hkbDelayedModifier::staticClass() {
    return hkbDelayedModifierClass;
}

static void finishLoadedObjecthkbDelayedModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbDelayedModifier(f);
}

static void cleanupLoadedObjecthkbDelayedModifier(void *p) {
    static_cast<hkbDelayedModifier *>(p)->~hkbDelayedModifier();
}

static const void *getVtablehkbDelayedModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbDelayedModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbDelayedModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbDelayedModifierTypeInfo(
    "hkbDelayedModifier",
    "!hkbDelayedModifier",
    finishLoadedObjecthkbDelayedModifier,
    cleanupLoadedObjecthkbDelayedModifier,
    getVtablehkbDelayedModifier(),
    sizeof(hkbDelayedModifier));
