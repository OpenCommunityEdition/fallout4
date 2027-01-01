#include "havok/behavior/behavior/modifier/lookat/hkblookatmodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbLookAtModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbLookAtModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbLookAtModifierInternalStateClass_Members[] = {
    {"lookAtLastTargetWS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifierInternalState, m_lookAtLastTargetWS), 0},
    {"lookAtWeight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifierInternalState, m_lookAtWeight), 0},
    {"isTargetInsideLimitCone", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifierInternalState, m_isTargetInsideLimitCone), 0},
};

const hkClass hkbLookAtModifierInternalStateClass(
    "hkbLookAtModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbLookAtModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbLookAtModifierInternalStateClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbLookAtModifierInternalState::staticClass() {
    return hkbLookAtModifierInternalStateClass;
}

static void finishLoadedObjecthkbLookAtModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbLookAtModifierInternalState(f);
}

static void cleanupLoadedObjecthkbLookAtModifierInternalState(void *p) {
    static_cast<hkbLookAtModifierInternalState *>(p)->~hkbLookAtModifierInternalState();
}

static const void *getVtablehkbLookAtModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbLookAtModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbLookAtModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbLookAtModifierInternalStateTypeInfo(
    "hkbLookAtModifierInternalState",
    "!hkbLookAtModifierInternalState",
    finishLoadedObjecthkbLookAtModifierInternalState,
    cleanupLoadedObjecthkbLookAtModifierInternalState,
    getVtablehkbLookAtModifierInternalState(),
    sizeof(hkbLookAtModifierInternalState));
