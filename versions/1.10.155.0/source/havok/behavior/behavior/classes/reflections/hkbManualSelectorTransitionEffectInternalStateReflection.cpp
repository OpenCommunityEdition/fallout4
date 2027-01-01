#include "havok/behavior/behavior/transitioneffect/manualselector/hkbmanualselectortransitioneffectinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbManualSelectorTransitionEffectInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbManualSelectorTransitionEffectInternalStateTypeInfo;

static const hkInternalClassMember hkbManualSelectorTransitionEffectInternalStateClass_Members[] = {
    {"currentTransitionEffectIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbManualSelectorTransitionEffectInternalState, m_currentTransitionEffectIndex), 0},
};

const hkClass hkbManualSelectorTransitionEffectInternalStateClass(
    "hkbManualSelectorTransitionEffectInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbManualSelectorTransitionEffectInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbManualSelectorTransitionEffectInternalStateClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbManualSelectorTransitionEffectInternalState::staticClass() {
    return hkbManualSelectorTransitionEffectInternalStateClass;
}

static void finishLoadedObjecthkbManualSelectorTransitionEffectInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbManualSelectorTransitionEffectInternalState(f);
}

static void cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState(void *p) {
    static_cast<hkbManualSelectorTransitionEffectInternalState *>(p)->~hkbManualSelectorTransitionEffectInternalState();
}

static const void *getVtablehkbManualSelectorTransitionEffectInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbManualSelectorTransitionEffectInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbManualSelectorTransitionEffectInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbManualSelectorTransitionEffectInternalStateTypeInfo(
    "hkbManualSelectorTransitionEffectInternalState",
    "!hkbManualSelectorTransitionEffectInternalState",
    finishLoadedObjecthkbManualSelectorTransitionEffectInternalState,
    cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState,
    getVtablehkbManualSelectorTransitionEffectInternalState(),
    sizeof(hkbManualSelectorTransitionEffectInternalState));
