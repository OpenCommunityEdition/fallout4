#include "havok/behavior/custom/modifier/bsgettimestep/bsgettimestepmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSGetTimeStepModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSGetTimeStepModifierTypeInfo;

static const hkbRoleAttribute BSGetTimeStepModifier_timeStep_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSGetTimeStepModifier_timeStep_hkDescription = {"The current time step."};
static const hkInternalCustomAttributes::Attribute BSGetTimeStepModifier_timeStep_AttributesList[] = {
    {"hkb.RoleAttribute", &BSGetTimeStepModifier_timeStep_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSGetTimeStepModifier_timeStep_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSGetTimeStepModifier_timeStep_Attributes = {BSGetTimeStepModifier_timeStep_AttributesList, 2};

static const hkInternalClassMember BSGetTimeStepModifierClass_Members[] = {
    {"timeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSGetTimeStepModifier, m_timeStep), &BSGetTimeStepModifier_timeStep_Attributes},
};

namespace {
struct BSGetTimeStepModifier_DefaultStruct {
    int s_defaultOffsets[1];
};
const BSGetTimeStepModifier_DefaultStruct BSGetTimeStepModifier_Default = {
    {-2},
};
}  // namespace

const hkClass BSGetTimeStepModifierClass(
    "BSGetTimeStepModifier",
    &hkbModifierClass,
    sizeof(BSGetTimeStepModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSGetTimeStepModifierClass_Members),
    1,
    &BSGetTimeStepModifier_Default,
    0,
    0,
    0);

const hkClass &BSGetTimeStepModifier::staticClass() {
    return BSGetTimeStepModifierClass;
}

static void finishLoadedObjectBSGetTimeStepModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSGetTimeStepModifier(f);
}

static void cleanupLoadedObjectBSGetTimeStepModifier(void *p) {
    static_cast<BSGetTimeStepModifier *>(p)->~BSGetTimeStepModifier();
}

static const void *getVtableBSGetTimeStepModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSGetTimeStepModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSGetTimeStepModifier(f);
    return u.pointer;
}

const hkTypeInfo BSGetTimeStepModifierTypeInfo(
    "BSGetTimeStepModifier",
    "!BSGetTimeStepModifier",
    finishLoadedObjectBSGetTimeStepModifier,
    cleanupLoadedObjectBSGetTimeStepModifier,
    getVtableBSGetTimeStepModifier(),
    sizeof(BSGetTimeStepModifier));
