#include "havok/behavior/behavior/generator/blender/hkbblendergeneratorinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbBlenderGeneratorInternalStateClass;
extern const hkClass hkbBlenderGeneratorChildInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbBlenderGeneratorInternalStateTypeInfo;

static const hkInternalClassMember hkbBlenderGeneratorInternalStateClass_Members[] = {
    {"childrenInternalStates", &hkbBlenderGeneratorChildInternalStateClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBlenderGeneratorInternalState, m_childrenInternalStates), 0},
    {"sortedChildren", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbBlenderGeneratorInternalState, m_sortedChildren), 0},
    {"endIntervalWeight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGeneratorInternalState, m_endIntervalWeight), 0},
    {"numActiveChildren", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGeneratorInternalState, m_numActiveChildren), 0},
    {"beginIntervalIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGeneratorInternalState, m_beginIntervalIndex), 0},
    {"endIntervalIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGeneratorInternalState, m_endIntervalIndex), 0},
    {"initSync", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGeneratorInternalState, m_initSync), 0},
    {"doSubtractiveBlend", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGeneratorInternalState, m_doSubtractiveBlend), 0},
};

const hkClass hkbBlenderGeneratorInternalStateClass(
    "hkbBlenderGeneratorInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbBlenderGeneratorInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBlenderGeneratorInternalStateClass_Members),
    8,
    0,
    0,
    0,
    0);

const hkClass &hkbBlenderGeneratorInternalState::staticClass() {
    return hkbBlenderGeneratorInternalStateClass;
}

static void finishLoadedObjecthkbBlenderGeneratorInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBlenderGeneratorInternalState(f);
}

static void cleanupLoadedObjecthkbBlenderGeneratorInternalState(void *p) {
    static_cast<hkbBlenderGeneratorInternalState *>(p)->~hkbBlenderGeneratorInternalState();
}

static const void *getVtablehkbBlenderGeneratorInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBlenderGeneratorInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBlenderGeneratorInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbBlenderGeneratorInternalStateTypeInfo(
    "hkbBlenderGeneratorInternalState",
    "!hkbBlenderGeneratorInternalState",
    finishLoadedObjecthkbBlenderGeneratorInternalState,
    cleanupLoadedObjecthkbBlenderGeneratorInternalState,
    getVtablehkbBlenderGeneratorInternalState(),
    sizeof(hkbBlenderGeneratorInternalState));
