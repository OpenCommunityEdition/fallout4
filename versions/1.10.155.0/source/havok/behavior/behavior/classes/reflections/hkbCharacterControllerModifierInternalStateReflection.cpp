#include "havok/behavior/behavior/modifier/charactercontroller/hkbcharactercontrollermodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbCharacterControllerModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbCharacterControllerModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbCharacterControllerModifierInternalStateClass_Members[] = {
    {"gravity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifierInternalState, m_gravity), 0},
    {"isInitialVelocityAdded", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifierInternalState, m_isInitialVelocityAdded), 0},
    {"isTouchingGround", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifierInternalState, m_isTouchingGround), 0},
};

const hkClass hkbCharacterControllerModifierInternalStateClass(
    "hkbCharacterControllerModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbCharacterControllerModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCharacterControllerModifierInternalStateClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbCharacterControllerModifierInternalState::staticClass() {
    return hkbCharacterControllerModifierInternalStateClass;
}

static void finishLoadedObjecthkbCharacterControllerModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterControllerModifierInternalState(f);
}

static void cleanupLoadedObjecthkbCharacterControllerModifierInternalState(void *p) {
    static_cast<hkbCharacterControllerModifierInternalState *>(p)->~hkbCharacterControllerModifierInternalState();
}

static const void *getVtablehkbCharacterControllerModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCharacterControllerModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCharacterControllerModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbCharacterControllerModifierInternalStateTypeInfo(
    "hkbCharacterControllerModifierInternalState",
    "!hkbCharacterControllerModifierInternalState",
    finishLoadedObjecthkbCharacterControllerModifierInternalState,
    cleanupLoadedObjecthkbCharacterControllerModifierInternalState,
    getVtablehkbCharacterControllerModifierInternalState(),
    sizeof(hkbCharacterControllerModifierInternalState));
