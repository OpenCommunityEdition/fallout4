#include "havok/behavior/behavior/modifier/transformvector/hkbtransformvectormodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbTransformVectorModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbTransformVectorModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbTransformVectorModifierInternalStateClass_Members[] = {
    {"vectorOut", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTransformVectorModifierInternalState, m_vectorOut), 0},
};

const hkClass hkbTransformVectorModifierInternalStateClass(
    "hkbTransformVectorModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbTransformVectorModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbTransformVectorModifierInternalStateClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbTransformVectorModifierInternalState::staticClass() {
    return hkbTransformVectorModifierInternalStateClass;
}

static void finishLoadedObjecthkbTransformVectorModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbTransformVectorModifierInternalState(f);
}

static void cleanupLoadedObjecthkbTransformVectorModifierInternalState(void *p) {
    static_cast<hkbTransformVectorModifierInternalState *>(p)->~hkbTransformVectorModifierInternalState();
}

static const void *getVtablehkbTransformVectorModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbTransformVectorModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbTransformVectorModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbTransformVectorModifierInternalStateTypeInfo(
    "hkbTransformVectorModifierInternalState",
    "!hkbTransformVectorModifierInternalState",
    finishLoadedObjecthkbTransformVectorModifierInternalState,
    cleanupLoadedObjecthkbTransformVectorModifierInternalState,
    getVtablehkbTransformVectorModifierInternalState(),
    sizeof(hkbTransformVectorModifierInternalState));
