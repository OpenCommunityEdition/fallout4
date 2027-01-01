#include "havok/behavior/behavior/modifier/delayed/hkbdelayedmodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbDelayedModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbDelayedModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbDelayedModifierInternalStateClass_Members[] = {
    {"secondsElapsed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDelayedModifierInternalState, m_secondsElapsed), 0},
    {"isActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDelayedModifierInternalState, m_isActive), 0},
};

const hkClass hkbDelayedModifierInternalStateClass(
    "hkbDelayedModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbDelayedModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbDelayedModifierInternalStateClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbDelayedModifierInternalState::staticClass() {
    return hkbDelayedModifierInternalStateClass;
}

static void finishLoadedObjecthkbDelayedModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbDelayedModifierInternalState(f);
}

static void cleanupLoadedObjecthkbDelayedModifierInternalState(void *p) {
    static_cast<hkbDelayedModifierInternalState *>(p)->~hkbDelayedModifierInternalState();
}

static const void *getVtablehkbDelayedModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbDelayedModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbDelayedModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbDelayedModifierInternalStateTypeInfo(
    "hkbDelayedModifierInternalState",
    "!hkbDelayedModifierInternalState",
    finishLoadedObjecthkbDelayedModifierInternalState,
    cleanupLoadedObjecthkbDelayedModifierInternalState,
    getVtablehkbDelayedModifierInternalState(),
    sizeof(hkbDelayedModifierInternalState));
