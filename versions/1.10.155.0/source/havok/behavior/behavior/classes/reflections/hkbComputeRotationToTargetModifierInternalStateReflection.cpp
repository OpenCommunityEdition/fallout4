#include "havok/behavior/behavior/modifier/computerotationtotarget/hkbcomputerotationtotargetmodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbComputeRotationToTargetModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbComputeRotationToTargetModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbComputeRotationToTargetModifierInternalStateClass_Members[] = {
    {"rotationOut", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeRotationToTargetModifierInternalState, m_rotationOut), 0},
};

const hkClass hkbComputeRotationToTargetModifierInternalStateClass(
    "hkbComputeRotationToTargetModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbComputeRotationToTargetModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbComputeRotationToTargetModifierInternalStateClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbComputeRotationToTargetModifierInternalState::staticClass() {
    return hkbComputeRotationToTargetModifierInternalStateClass;
}

static void finishLoadedObjecthkbComputeRotationToTargetModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbComputeRotationToTargetModifierInternalState(f);
}

static void cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState(void *p) {
    static_cast<hkbComputeRotationToTargetModifierInternalState *>(p)->~hkbComputeRotationToTargetModifierInternalState();
}

static const void *getVtablehkbComputeRotationToTargetModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbComputeRotationToTargetModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbComputeRotationToTargetModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbComputeRotationToTargetModifierInternalStateTypeInfo(
    "hkbComputeRotationToTargetModifierInternalState",
    "!hkbComputeRotationToTargetModifierInternalState",
    finishLoadedObjecthkbComputeRotationToTargetModifierInternalState,
    cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState,
    getVtablehkbComputeRotationToTargetModifierInternalState(),
    sizeof(hkbComputeRotationToTargetModifierInternalState));
