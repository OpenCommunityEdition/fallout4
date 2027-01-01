#include "havok/behavior/behavior/modifier/timer/hkbtimermodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbTimerModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbTimerModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbTimerModifierInternalStateClass_Members[] = {
    {"secondsElapsed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTimerModifierInternalState, m_secondsElapsed), 0},
};

const hkClass hkbTimerModifierInternalStateClass(
    "hkbTimerModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbTimerModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbTimerModifierInternalStateClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbTimerModifierInternalState::staticClass() {
    return hkbTimerModifierInternalStateClass;
}

static void finishLoadedObjecthkbTimerModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbTimerModifierInternalState(f);
}

static void cleanupLoadedObjecthkbTimerModifierInternalState(void *p) {
    static_cast<hkbTimerModifierInternalState *>(p)->~hkbTimerModifierInternalState();
}

static const void *getVtablehkbTimerModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbTimerModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbTimerModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbTimerModifierInternalStateTypeInfo(
    "hkbTimerModifierInternalState",
    "!hkbTimerModifierInternalState",
    finishLoadedObjecthkbTimerModifierInternalState,
    cleanupLoadedObjecthkbTimerModifierInternalState,
    getVtablehkbTimerModifierInternalState(),
    sizeof(hkbTimerModifierInternalState));
