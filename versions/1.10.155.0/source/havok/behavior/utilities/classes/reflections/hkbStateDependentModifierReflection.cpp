#include "havok/behavior/utilities/modifier/statedependent/hkbstatedependentmodifier.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbStateDependentModifierClass;
extern const hkClass hkbModifierClass;
extern const hkClass hkbStateMachineClass;
extern const hkTypeInfo hkbStateDependentModifierTypeInfo;

const hkInternalClassMember hkbStateDependentModifier::Members[] = {
    {"applyModifierDuringTransition", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateDependentModifier, m_applyModifierDuringTransition), 0},
    {"stateIds", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkbStateDependentModifier, m_stateIds), 0},
    {"modifier", &hkbModifierClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateDependentModifier, m_modifier), 0},
    {"isActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateDependentModifier, m_isActive), 0},
    {"stateMachine", &hkbStateMachineClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateDependentModifier, m_stateMachine), 0},
};

const hkClass hkbStateDependentModifierClass(
    "hkbStateDependentModifier",
    &hkbModifierClass,
    sizeof(hkbStateDependentModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStateDependentModifier::Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hkbStateDependentModifier::staticClass() {
    return hkbStateDependentModifierClass;
}

static void finishLoadedObjecthkbStateDependentModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStateDependentModifier(f);
}

static void cleanupLoadedObjecthkbStateDependentModifier(void *p) {
    static_cast<hkbStateDependentModifier *>(p)->~hkbStateDependentModifier();
}

static const void *getVtablehkbStateDependentModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbStateDependentModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbStateDependentModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbStateDependentModifierTypeInfo(
    "hkbStateDependentModifier",
    "!hkbStateDependentModifier",
    finishLoadedObjecthkbStateDependentModifier,
    cleanupLoadedObjecthkbStateDependentModifier,
    getVtablehkbStateDependentModifier(),
    sizeof(hkbStateDependentModifier));
