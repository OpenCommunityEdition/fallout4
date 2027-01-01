#include "havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbcomputerotationfromaxisanglemodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbComputeRotationFromAxisAngleModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbComputeRotationFromAxisAngleModifierInternalStateClass_Members[] = {
    {"rotationOut", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeRotationFromAxisAngleModifierInternalState, m_rotationOut), 0},
};

const hkClass hkbComputeRotationFromAxisAngleModifierInternalStateClass(
    "hkbComputeRotationFromAxisAngleModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbComputeRotationFromAxisAngleModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbComputeRotationFromAxisAngleModifierInternalStateClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbComputeRotationFromAxisAngleModifierInternalState::staticClass() {
    return hkbComputeRotationFromAxisAngleModifierInternalStateClass;
}

static void finishLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbComputeRotationFromAxisAngleModifierInternalState(f);
}

static void cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState(void *p) {
    static_cast<hkbComputeRotationFromAxisAngleModifierInternalState *>(p)->~hkbComputeRotationFromAxisAngleModifierInternalState();
}

static const void *getVtablehkbComputeRotationFromAxisAngleModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbComputeRotationFromAxisAngleModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbComputeRotationFromAxisAngleModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo(
    "hkbComputeRotationFromAxisAngleModifierInternalState",
    "!hkbComputeRotationFromAxisAngleModifierInternalState",
    finishLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState,
    cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState,
    getVtablehkbComputeRotationFromAxisAngleModifierInternalState(),
    sizeof(hkbComputeRotationFromAxisAngleModifierInternalState));
