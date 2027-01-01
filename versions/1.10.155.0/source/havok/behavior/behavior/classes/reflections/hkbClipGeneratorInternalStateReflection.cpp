#include "havok/behavior/behavior/generator/clip/hkbclipgeneratorinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbClipGeneratorInternalStateClass;
extern const hkClass hkbClipGeneratorEchoClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbClipGeneratorInternalStateTypeInfo;

static const hkInternalClassMember hkbClipGeneratorInternalStateClass_Members[] = {
    {"extractedMotion", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGeneratorInternalState, m_extractedMotion), 0},
    {"echos", &hkbClipGeneratorEchoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbClipGeneratorInternalState, m_echos), 0},
    {"localTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGeneratorInternalState, m_localTime), 0},
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGeneratorInternalState, m_time), 0},
    {"previousUserControlledTimeFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGeneratorInternalState, m_previousUserControlledTimeFraction), 0},
    {"bufferSize", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGeneratorInternalState, m_bufferSize), 0},
    {"atEnd", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGeneratorInternalState, m_atEnd), 0},
    {"ignoreStartTime", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGeneratorInternalState, m_ignoreStartTime), 0},
    {"pingPongBackward", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGeneratorInternalState, m_pingPongBackward), 0},
};

const hkClass hkbClipGeneratorInternalStateClass(
    "hkbClipGeneratorInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbClipGeneratorInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbClipGeneratorInternalStateClass_Members),
    9,
    0,
    0,
    0,
    0);

const hkClass &hkbClipGeneratorInternalState::staticClass() {
    return hkbClipGeneratorInternalStateClass;
}

static void finishLoadedObjecthkbClipGeneratorInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbClipGeneratorInternalState(f);
}

static void cleanupLoadedObjecthkbClipGeneratorInternalState(void *p) {
    static_cast<hkbClipGeneratorInternalState *>(p)->~hkbClipGeneratorInternalState();
}

static const void *getVtablehkbClipGeneratorInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbClipGeneratorInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbClipGeneratorInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbClipGeneratorInternalStateTypeInfo(
    "hkbClipGeneratorInternalState",
    "!hkbClipGeneratorInternalState",
    finishLoadedObjecthkbClipGeneratorInternalState,
    cleanupLoadedObjecthkbClipGeneratorInternalState,
    getVtablehkbClipGeneratorInternalState(),
    sizeof(hkbClipGeneratorInternalState));
