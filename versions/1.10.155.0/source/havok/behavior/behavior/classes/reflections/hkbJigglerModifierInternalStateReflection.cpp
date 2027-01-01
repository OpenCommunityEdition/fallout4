#include "havok/behavior/behavior/modifier/jiggler/hkbjigglermodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbJigglerModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbJigglerModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbJigglerModifierInternalStateClass_Members[] = {
    {"currentVelocitiesWS", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hkbJigglerModifierInternalState, m_currentVelocitiesWS), 0},
    {"currentPositions", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hkbJigglerModifierInternalState, m_currentPositions), 0},
    {"timeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbJigglerModifierInternalState, m_timeStep), 0},
    {"initNextModify", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbJigglerModifierInternalState, m_initNextModify), 0},
};

const hkClass hkbJigglerModifierInternalStateClass(
    "hkbJigglerModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbJigglerModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbJigglerModifierInternalStateClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkbJigglerModifierInternalState::staticClass() {
    return hkbJigglerModifierInternalStateClass;
}

static void finishLoadedObjecthkbJigglerModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbJigglerModifierInternalState(f);
}

static void cleanupLoadedObjecthkbJigglerModifierInternalState(void *p) {
    static_cast<hkbJigglerModifierInternalState *>(p)->~hkbJigglerModifierInternalState();
}

static const void *getVtablehkbJigglerModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbJigglerModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbJigglerModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbJigglerModifierInternalStateTypeInfo(
    "hkbJigglerModifierInternalState",
    "!hkbJigglerModifierInternalState",
    finishLoadedObjecthkbJigglerModifierInternalState,
    cleanupLoadedObjecthkbJigglerModifierInternalState,
    getVtablehkbJigglerModifierInternalState(),
    sizeof(hkbJigglerModifierInternalState));
