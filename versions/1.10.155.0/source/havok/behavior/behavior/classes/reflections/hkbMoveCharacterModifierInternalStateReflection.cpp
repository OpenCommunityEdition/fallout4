#include "havok/behavior/behavior/modifier/movecharacter/hkbmovecharactermodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbMoveCharacterModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbMoveCharacterModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbMoveCharacterModifierInternalStateClass_Members[] = {
    {"timeSinceLastModify", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbMoveCharacterModifierInternalState, m_timeSinceLastModify), 0},
};

const hkClass hkbMoveCharacterModifierInternalStateClass(
    "hkbMoveCharacterModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbMoveCharacterModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbMoveCharacterModifierInternalStateClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbMoveCharacterModifierInternalState::staticClass() {
    return hkbMoveCharacterModifierInternalStateClass;
}

static void finishLoadedObjecthkbMoveCharacterModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbMoveCharacterModifierInternalState(f);
}

static void cleanupLoadedObjecthkbMoveCharacterModifierInternalState(void *p) {
    static_cast<hkbMoveCharacterModifierInternalState *>(p)->~hkbMoveCharacterModifierInternalState();
}

static const void *getVtablehkbMoveCharacterModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbMoveCharacterModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbMoveCharacterModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbMoveCharacterModifierInternalStateTypeInfo(
    "hkbMoveCharacterModifierInternalState",
    "!hkbMoveCharacterModifierInternalState",
    finishLoadedObjecthkbMoveCharacterModifierInternalState,
    cleanupLoadedObjecthkbMoveCharacterModifierInternalState,
    getVtablehkbMoveCharacterModifierInternalState(),
    sizeof(hkbMoveCharacterModifierInternalState));
