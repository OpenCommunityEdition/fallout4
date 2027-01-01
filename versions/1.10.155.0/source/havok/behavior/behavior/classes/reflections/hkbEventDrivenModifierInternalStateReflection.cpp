#include "havok/behavior/behavior/modifier/eventdriven/hkbeventdrivenmodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbEventDrivenModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbEventDrivenModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbEventDrivenModifierInternalStateClass_Members[] = {
    {"isActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventDrivenModifierInternalState, m_isActive), 0},
};

const hkClass hkbEventDrivenModifierInternalStateClass(
    "hkbEventDrivenModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbEventDrivenModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEventDrivenModifierInternalStateClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbEventDrivenModifierInternalState::staticClass() {
    return hkbEventDrivenModifierInternalStateClass;
}

static void finishLoadedObjecthkbEventDrivenModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventDrivenModifierInternalState(f);
}

static void cleanupLoadedObjecthkbEventDrivenModifierInternalState(void *p) {
    static_cast<hkbEventDrivenModifierInternalState *>(p)->~hkbEventDrivenModifierInternalState();
}

static const void *getVtablehkbEventDrivenModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbEventDrivenModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbEventDrivenModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbEventDrivenModifierInternalStateTypeInfo(
    "hkbEventDrivenModifierInternalState",
    "!hkbEventDrivenModifierInternalState",
    finishLoadedObjecthkbEventDrivenModifierInternalState,
    cleanupLoadedObjecthkbEventDrivenModifierInternalState,
    getVtablehkbEventDrivenModifierInternalState(),
    sizeof(hkbEventDrivenModifierInternalState));
