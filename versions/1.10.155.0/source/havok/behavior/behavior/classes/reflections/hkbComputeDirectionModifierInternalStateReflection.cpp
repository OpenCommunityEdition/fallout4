#include "havok/behavior/behavior/modifier/computedirection/hkbcomputedirectionmodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbComputeDirectionModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbComputeDirectionModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbComputeDirectionModifierInternalStateClass_Members[] = {
    {"pointOut", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifierInternalState, m_pointOut), 0},
    {"groundAngleOut", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifierInternalState, m_groundAngleOut), 0},
    {"upAngleOut", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifierInternalState, m_upAngleOut), 0},
    {"computedOutput", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifierInternalState, m_computedOutput), 0},
};

const hkClass hkbComputeDirectionModifierInternalStateClass(
    "hkbComputeDirectionModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbComputeDirectionModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbComputeDirectionModifierInternalStateClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkbComputeDirectionModifierInternalState::staticClass() {
    return hkbComputeDirectionModifierInternalStateClass;
}

static void finishLoadedObjecthkbComputeDirectionModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbComputeDirectionModifierInternalState(f);
}

static void cleanupLoadedObjecthkbComputeDirectionModifierInternalState(void *p) {
    static_cast<hkbComputeDirectionModifierInternalState *>(p)->~hkbComputeDirectionModifierInternalState();
}

static const void *getVtablehkbComputeDirectionModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbComputeDirectionModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbComputeDirectionModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbComputeDirectionModifierInternalStateTypeInfo(
    "hkbComputeDirectionModifierInternalState",
    "!hkbComputeDirectionModifierInternalState",
    finishLoadedObjecthkbComputeDirectionModifierInternalState,
    cleanupLoadedObjecthkbComputeDirectionModifierInternalState,
    getVtablehkbComputeDirectionModifierInternalState(),
    sizeof(hkbComputeDirectionModifierInternalState));
