#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"

extern const hkClass hkbVariableValueSetClass;
extern const hkClass hkbVariableValueClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbVariableValueSetTypeInfo;

const hkInternalClassMember hkbVariableValueSet::Members[] = {
    {"wordVariableValues", &hkbVariableValueClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbVariableValueSet, m_wordVariableValues), 0},
    {"quadVariableValues", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hkbVariableValueSet, m_quadVariableValues), 0},
    {"variantVariableValues", &hkReferencedObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbVariableValueSet, m_variantVariableValues), 0},
};

const hkClass hkbVariableValueSetClass(
    "hkbVariableValueSet",
    &hkReferencedObjectClass,
    sizeof(hkbVariableValueSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbVariableValueSet::Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkbVariableValueSet::staticClass() {
    return hkbVariableValueSetClass;
}

static void finishLoadedObjecthkbVariableValueSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbVariableValueSet(f);
}

static void cleanupLoadedObjecthkbVariableValueSet(void *p) {
    static_cast<hkbVariableValueSet *>(p)->~hkbVariableValueSet();
}

static const void *getVtablehkbVariableValueSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbVariableValueSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbVariableValueSet(f);
    return u.pointer;
}

const hkTypeInfo hkbVariableValueSetTypeInfo(
    "hkbVariableValueSet",
    "!hkbVariableValueSet",
    finishLoadedObjecthkbVariableValueSet,
    cleanupLoadedObjecthkbVariableValueSet,
    getVtablehkbVariableValueSet(),
    sizeof(hkbVariableValueSet));
