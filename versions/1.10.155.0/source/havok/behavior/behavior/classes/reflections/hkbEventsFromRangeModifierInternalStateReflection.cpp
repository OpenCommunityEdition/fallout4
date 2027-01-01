#include "havok/behavior/behavior/modifier/eventsfromrange/hkbeventsfromrangemodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbEventsFromRangeModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbEventsFromRangeModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbEventsFromRangeModifierInternalStateClass_Members[] = {
    {"wasActiveInPreviousFrame", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_BOOL, 0, 0, HK_OFFSET_OF(hkbEventsFromRangeModifierInternalState, m_wasActiveInPreviousFrame), 0},
};

const hkClass hkbEventsFromRangeModifierInternalStateClass(
    "hkbEventsFromRangeModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbEventsFromRangeModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEventsFromRangeModifierInternalStateClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbEventsFromRangeModifierInternalState::staticClass() {
    return hkbEventsFromRangeModifierInternalStateClass;
}

static void finishLoadedObjecthkbEventsFromRangeModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventsFromRangeModifierInternalState(f);
}

static void cleanupLoadedObjecthkbEventsFromRangeModifierInternalState(void *p) {
    static_cast<hkbEventsFromRangeModifierInternalState *>(p)->~hkbEventsFromRangeModifierInternalState();
}

static const void *getVtablehkbEventsFromRangeModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbEventsFromRangeModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbEventsFromRangeModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbEventsFromRangeModifierInternalStateTypeInfo(
    "hkbEventsFromRangeModifierInternalState",
    "!hkbEventsFromRangeModifierInternalState",
    finishLoadedObjecthkbEventsFromRangeModifierInternalState,
    cleanupLoadedObjecthkbEventsFromRangeModifierInternalState,
    getVtablehkbEventsFromRangeModifierInternalState(),
    sizeof(hkbEventsFromRangeModifierInternalState));
