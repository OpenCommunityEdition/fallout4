#include "havok/behavior/behavior/generator/manualselector/hkbmanualselectorgeneratorinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbManualSelectorGeneratorInternalStateClass;
extern const hkClass hkbStateMachineActiveTransitionInfoClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbManualSelectorGeneratorInternalStateTypeInfo;

static const hkInternalClassMember hkbManualSelectorGeneratorInternalStateClass_Members[] = {
    {"currentGeneratorIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbManualSelectorGeneratorInternalState, m_currentGeneratorIndex), 0},
    {"generatorIndexAtActivate", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbManualSelectorGeneratorInternalState, m_generatorIndexAtActivate), 0},
    {"activeTransitions", &hkbStateMachineActiveTransitionInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbManualSelectorGeneratorInternalState, m_activeTransitions), 0},
};

const hkClass hkbManualSelectorGeneratorInternalStateClass(
    "hkbManualSelectorGeneratorInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbManualSelectorGeneratorInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbManualSelectorGeneratorInternalStateClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbManualSelectorGeneratorInternalState::staticClass() {
    return hkbManualSelectorGeneratorInternalStateClass;
}

static void finishLoadedObjecthkbManualSelectorGeneratorInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbManualSelectorGeneratorInternalState(f);
}

static void cleanupLoadedObjecthkbManualSelectorGeneratorInternalState(void *p) {
    static_cast<hkbManualSelectorGeneratorInternalState *>(p)->~hkbManualSelectorGeneratorInternalState();
}

static const void *getVtablehkbManualSelectorGeneratorInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbManualSelectorGeneratorInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbManualSelectorGeneratorInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbManualSelectorGeneratorInternalStateTypeInfo(
    "hkbManualSelectorGeneratorInternalState",
    "!hkbManualSelectorGeneratorInternalState",
    finishLoadedObjecthkbManualSelectorGeneratorInternalState,
    cleanupLoadedObjecthkbManualSelectorGeneratorInternalState,
    getVtablehkbManualSelectorGeneratorInternalState(),
    sizeof(hkbManualSelectorGeneratorInternalState));
