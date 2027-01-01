#include "havok/behavior/behavior/modifier/getworldfrommodel/hkbgetworldfrommodelmodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbGetWorldFromModelModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbGetWorldFromModelModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbGetWorldFromModelModifierInternalStateClass_Members[] = {
    {"translationOut", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetWorldFromModelModifierInternalState, m_translationOut), 0},
    {"rotationOut", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetWorldFromModelModifierInternalState, m_rotationOut), 0},
};

const hkClass hkbGetWorldFromModelModifierInternalStateClass(
    "hkbGetWorldFromModelModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbGetWorldFromModelModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbGetWorldFromModelModifierInternalStateClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbGetWorldFromModelModifierInternalState::staticClass() {
    return hkbGetWorldFromModelModifierInternalStateClass;
}

static void finishLoadedObjecthkbGetWorldFromModelModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbGetWorldFromModelModifierInternalState(f);
}

static void cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState(void *p) {
    static_cast<hkbGetWorldFromModelModifierInternalState *>(p)->~hkbGetWorldFromModelModifierInternalState();
}

static const void *getVtablehkbGetWorldFromModelModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbGetWorldFromModelModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbGetWorldFromModelModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbGetWorldFromModelModifierInternalStateTypeInfo(
    "hkbGetWorldFromModelModifierInternalState",
    "!hkbGetWorldFromModelModifierInternalState",
    finishLoadedObjecthkbGetWorldFromModelModifierInternalState,
    cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState,
    getVtablehkbGetWorldFromModelModifierInternalState(),
    sizeof(hkbGetWorldFromModelModifierInternalState));
