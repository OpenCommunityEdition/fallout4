#include "havok/behavior/behavior/modifier/getup/hkbgetupmodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbGetUpModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbGetUpModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbGetUpModifierInternalStateClass_Members[] = {
    {"timeSinceBegin", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetUpModifierInternalState, m_timeSinceBegin), 0},
    {"timeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetUpModifierInternalState, m_timeStep), 0},
    {"initNextModify", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetUpModifierInternalState, m_initNextModify), 0},
};

const hkClass hkbGetUpModifierInternalStateClass(
    "hkbGetUpModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbGetUpModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbGetUpModifierInternalStateClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbGetUpModifierInternalState::staticClass() {
    return hkbGetUpModifierInternalStateClass;
}

static void finishLoadedObjecthkbGetUpModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbGetUpModifierInternalState(f);
}

static void cleanupLoadedObjecthkbGetUpModifierInternalState(void *p) {
    static_cast<hkbGetUpModifierInternalState *>(p)->~hkbGetUpModifierInternalState();
}

static const void *getVtablehkbGetUpModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbGetUpModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbGetUpModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbGetUpModifierInternalStateTypeInfo(
    "hkbGetUpModifierInternalState",
    "!hkbGetUpModifierInternalState",
    finishLoadedObjecthkbGetUpModifierInternalState,
    cleanupLoadedObjecthkbGetUpModifierInternalState,
    getVtablehkbGetUpModifierInternalState(),
    sizeof(hkbGetUpModifierInternalState));
