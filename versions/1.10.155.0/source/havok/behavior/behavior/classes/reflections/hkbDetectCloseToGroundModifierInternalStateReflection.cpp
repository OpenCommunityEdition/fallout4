#include "havok/behavior/behavior/modifier/detectclosetoground/hkbdetectclosetogroundmodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbDetectCloseToGroundModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbDetectCloseToGroundModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbDetectCloseToGroundModifierInternalStateClass_Members[] = {
    {"isCloseToGround", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDetectCloseToGroundModifierInternalState, m_isCloseToGround), 0},
};

const hkClass hkbDetectCloseToGroundModifierInternalStateClass(
    "hkbDetectCloseToGroundModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbDetectCloseToGroundModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbDetectCloseToGroundModifierInternalStateClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbDetectCloseToGroundModifierInternalState::staticClass() {
    return hkbDetectCloseToGroundModifierInternalStateClass;
}

static void finishLoadedObjecthkbDetectCloseToGroundModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbDetectCloseToGroundModifierInternalState(f);
}

static void cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState(void *p) {
    static_cast<hkbDetectCloseToGroundModifierInternalState *>(p)->~hkbDetectCloseToGroundModifierInternalState();
}

static const void *getVtablehkbDetectCloseToGroundModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbDetectCloseToGroundModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbDetectCloseToGroundModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbDetectCloseToGroundModifierInternalStateTypeInfo(
    "hkbDetectCloseToGroundModifierInternalState",
    "!hkbDetectCloseToGroundModifierInternalState",
    finishLoadedObjecthkbDetectCloseToGroundModifierInternalState,
    cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState,
    getVtablehkbDetectCloseToGroundModifierInternalState(),
    sizeof(hkbDetectCloseToGroundModifierInternalState));
