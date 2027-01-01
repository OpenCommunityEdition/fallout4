#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/generator/posematching/hkbposematchinggeneratorinternalstate.h"

extern const hkClass hkbPoseMatchingGeneratorInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbPoseMatchingGeneratorInternalStateTypeInfo;

static const hkInternalClassMember hkbPoseMatchingGeneratorInternalStateClass_Members[] = {
    {"currentMatch", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGeneratorInternalState, m_currentMatch), 0},
    {"bestMatch", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGeneratorInternalState, m_bestMatch), 0},
    {"timeSinceBetterMatch", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGeneratorInternalState, m_timeSinceBetterMatch), 0},
    {"error", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGeneratorInternalState, m_error), 0},
    {"resetCurrentMatchLocalTime", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGeneratorInternalState, m_resetCurrentMatchLocalTime), 0},
};

const hkClass hkbPoseMatchingGeneratorInternalStateClass(
    "hkbPoseMatchingGeneratorInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbPoseMatchingGeneratorInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbPoseMatchingGeneratorInternalStateClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hkbPoseMatchingGeneratorInternalState::staticClass() {
    return hkbPoseMatchingGeneratorInternalStateClass;
}

static void finishLoadedObjecthkbPoseMatchingGeneratorInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbPoseMatchingGeneratorInternalState(f);
}

static void cleanupLoadedObjecthkbPoseMatchingGeneratorInternalState(void *p) {
    static_cast<hkbPoseMatchingGeneratorInternalState *>(p)->~hkbPoseMatchingGeneratorInternalState();
}

static const void *getVtablehkbPoseMatchingGeneratorInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbPoseMatchingGeneratorInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbPoseMatchingGeneratorInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbPoseMatchingGeneratorInternalStateTypeInfo(
    "hkbPoseMatchingGeneratorInternalState",
    "!hkbPoseMatchingGeneratorInternalState",
    finishLoadedObjecthkbPoseMatchingGeneratorInternalState,
    cleanupLoadedObjecthkbPoseMatchingGeneratorInternalState,
    getVtablehkbPoseMatchingGeneratorInternalState(),
    sizeof(hkbPoseMatchingGeneratorInternalState));
