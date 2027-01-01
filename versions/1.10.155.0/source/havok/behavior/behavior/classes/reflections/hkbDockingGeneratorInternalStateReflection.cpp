#include "havok/behavior/behavior/generator/docking/hkbdockinggeneratorinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbDockingGeneratorInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbDockingGeneratorInternalStateTypeInfo;

static const hkInternalClassMember hkbDockingGeneratorInternalStateClass_Members[] = {
    {"localTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDockingGeneratorInternalState, m_localTime), 0},
    {"previousLocalTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDockingGeneratorInternalState, m_previousLocalTime), 0},
    {"intervalStartLocalTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDockingGeneratorInternalState, m_intervalStartLocalTime), 0},
    {"intervalEndLocalTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDockingGeneratorInternalState, m_intervalEndLocalTime), 0},
};

const hkClass hkbDockingGeneratorInternalStateClass(
    "hkbDockingGeneratorInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbDockingGeneratorInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbDockingGeneratorInternalStateClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkbDockingGeneratorInternalState::staticClass() {
    return hkbDockingGeneratorInternalStateClass;
}

static void finishLoadedObjecthkbDockingGeneratorInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbDockingGeneratorInternalState(f);
}

static void cleanupLoadedObjecthkbDockingGeneratorInternalState(void *p) {
    static_cast<hkbDockingGeneratorInternalState *>(p)->~hkbDockingGeneratorInternalState();
}

static const void *getVtablehkbDockingGeneratorInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbDockingGeneratorInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbDockingGeneratorInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbDockingGeneratorInternalStateTypeInfo(
    "hkbDockingGeneratorInternalState",
    "!hkbDockingGeneratorInternalState",
    finishLoadedObjecthkbDockingGeneratorInternalState,
    cleanupLoadedObjecthkbDockingGeneratorInternalState,
    getVtablehkbDockingGeneratorInternalState(),
    sizeof(hkbDockingGeneratorInternalState));
