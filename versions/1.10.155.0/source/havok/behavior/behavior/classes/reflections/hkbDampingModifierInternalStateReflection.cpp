#include "havok/behavior/behavior/modifier/damping/hkbdampingmodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbDampingModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbDampingModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbDampingModifierInternalStateClass_Members[] = {
    {"dampedVector", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifierInternalState, m_dampedVector), 0},
    {"vecErrorSum", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifierInternalState, m_vecErrorSum), 0},
    {"vecPreviousError", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifierInternalState, m_vecPreviousError), 0},
    {"dampedValue", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifierInternalState, m_dampedValue), 0},
    {"errorSum", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifierInternalState, m_errorSum), 0},
    {"previousError", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifierInternalState, m_previousError), 0},
};

const hkClass hkbDampingModifierInternalStateClass(
    "hkbDampingModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbDampingModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbDampingModifierInternalStateClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hkbDampingModifierInternalState::staticClass() {
    return hkbDampingModifierInternalStateClass;
}

static void finishLoadedObjecthkbDampingModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbDampingModifierInternalState(f);
}

static void cleanupLoadedObjecthkbDampingModifierInternalState(void *p) {
    static_cast<hkbDampingModifierInternalState *>(p)->~hkbDampingModifierInternalState();
}

static const void *getVtablehkbDampingModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbDampingModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbDampingModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbDampingModifierInternalStateTypeInfo(
    "hkbDampingModifierInternalState",
    "!hkbDampingModifierInternalState",
    finishLoadedObjecthkbDampingModifierInternalState,
    cleanupLoadedObjecthkbDampingModifierInternalState,
    getVtablehkbDampingModifierInternalState(),
    sizeof(hkbDampingModifierInternalState));
