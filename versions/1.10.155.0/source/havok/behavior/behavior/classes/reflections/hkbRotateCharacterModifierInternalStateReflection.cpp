#include "havok/behavior/behavior/modifier/rotatecharacter/hkbrotatecharactermodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbRotateCharacterModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbRotateCharacterModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbRotateCharacterModifierInternalStateClass_Members[] = {
    {"angle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRotateCharacterModifierInternalState, m_angle), 0},
};

const hkClass hkbRotateCharacterModifierInternalStateClass(
    "hkbRotateCharacterModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbRotateCharacterModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbRotateCharacterModifierInternalStateClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbRotateCharacterModifierInternalState::staticClass() {
    return hkbRotateCharacterModifierInternalStateClass;
}

static void finishLoadedObjecthkbRotateCharacterModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbRotateCharacterModifierInternalState(f);
}

static void cleanupLoadedObjecthkbRotateCharacterModifierInternalState(void *p) {
    static_cast<hkbRotateCharacterModifierInternalState *>(p)->~hkbRotateCharacterModifierInternalState();
}

static const void *getVtablehkbRotateCharacterModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbRotateCharacterModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbRotateCharacterModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbRotateCharacterModifierInternalStateTypeInfo(
    "hkbRotateCharacterModifierInternalState",
    "!hkbRotateCharacterModifierInternalState",
    finishLoadedObjecthkbRotateCharacterModifierInternalState,
    cleanupLoadedObjecthkbRotateCharacterModifierInternalState,
    getVtablehkbRotateCharacterModifierInternalState(),
    sizeof(hkbRotateCharacterModifierInternalState));
