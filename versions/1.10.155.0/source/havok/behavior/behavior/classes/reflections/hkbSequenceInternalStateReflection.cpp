#include "havok/behavior/behavior/sequence/hkbsequenceinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbSequenceInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbSequenceInternalStateTypeInfo;

static const hkInternalClassMember hkbSequenceInternalStateClass_Members[] = {
    {"nextSampleEvents", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkbSequenceInternalState, m_nextSampleEvents), 0},
    {"nextSampleReals", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkbSequenceInternalState, m_nextSampleReals), 0},
    {"nextSampleBools", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkbSequenceInternalState, m_nextSampleBools), 0},
    {"nextSampleInts", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkbSequenceInternalState, m_nextSampleInts), 0},
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSequenceInternalState, m_time), 0},
    {"isEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSequenceInternalState, m_isEnabled), 0},
};

const hkClass hkbSequenceInternalStateClass(
    "hkbSequenceInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbSequenceInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbSequenceInternalStateClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hkbSequenceInternalState::staticClass() {
    return hkbSequenceInternalStateClass;
}

static void finishLoadedObjecthkbSequenceInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSequenceInternalState(f);
}

static void cleanupLoadedObjecthkbSequenceInternalState(void *p) {
    static_cast<hkbSequenceInternalState *>(p)->~hkbSequenceInternalState();
}

static const void *getVtablehkbSequenceInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbSequenceInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbSequenceInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbSequenceInternalStateTypeInfo(
    "hkbSequenceInternalState",
    "!hkbSequenceInternalState",
    finishLoadedObjecthkbSequenceInternalState,
    cleanupLoadedObjecthkbSequenceInternalState,
    getVtablehkbSequenceInternalState(),
    sizeof(hkbSequenceInternalState));
