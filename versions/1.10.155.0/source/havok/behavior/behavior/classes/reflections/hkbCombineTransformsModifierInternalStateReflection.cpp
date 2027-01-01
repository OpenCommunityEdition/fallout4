#include "havok/behavior/behavior/modifier/combinetransforms/hkbcombinetransformsmodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbCombineTransformsModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbCombineTransformsModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbCombineTransformsModifierInternalStateClass_Members[] = {
    {"translationOut", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCombineTransformsModifierInternalState, m_translationOut), 0},
    {"rotationOut", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCombineTransformsModifierInternalState, m_rotationOut), 0},
};

const hkClass hkbCombineTransformsModifierInternalStateClass(
    "hkbCombineTransformsModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbCombineTransformsModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCombineTransformsModifierInternalStateClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbCombineTransformsModifierInternalState::staticClass() {
    return hkbCombineTransformsModifierInternalStateClass;
}

static void finishLoadedObjecthkbCombineTransformsModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCombineTransformsModifierInternalState(f);
}

static void cleanupLoadedObjecthkbCombineTransformsModifierInternalState(void *p) {
    static_cast<hkbCombineTransformsModifierInternalState *>(p)->~hkbCombineTransformsModifierInternalState();
}

static const void *getVtablehkbCombineTransformsModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCombineTransformsModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCombineTransformsModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbCombineTransformsModifierInternalStateTypeInfo(
    "hkbCombineTransformsModifierInternalState",
    "!hkbCombineTransformsModifierInternalState",
    finishLoadedObjecthkbCombineTransformsModifierInternalState,
    cleanupLoadedObjecthkbCombineTransformsModifierInternalState,
    getVtablehkbCombineTransformsModifierInternalState(),
    sizeof(hkbCombineTransformsModifierInternalState));
