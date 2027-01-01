#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/attributes/hkxanimatedvector.h"

extern const hkClass hkxAnimatedVectorClass;
extern const hkClassEnum *hkxAttributeHintEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxAnimatedVectorTypeInfo;

static const hkInternalClassMember hkxAnimatedVectorClass_Members[] = {
    {"vectors", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkxAnimatedVector, m_vectors), 0},
    {"hint", 0, hkxAttributeHintEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxAnimatedVector, m_hint), 0},
};

const hkClass hkxAnimatedVectorClass(
    "hkxAnimatedVector",
    &hkReferencedObjectClass,
    sizeof(hkxAnimatedVector),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxAnimatedVectorClass_Members),
    2,
    0,
    0,
    0,
    2);

const hkClass &hkxAnimatedVector::staticClass() {
    return hkxAnimatedVectorClass;
}

static void finishLoadedObjecthkxAnimatedVector(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxAnimatedVector(f);
}

static void cleanupLoadedObjecthkxAnimatedVector(void *p) {
    static_cast<hkxAnimatedVector *>(p)->~hkxAnimatedVector();
}

static const void *getVtablehkxAnimatedVector() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxAnimatedVector)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxAnimatedVector(f);
    return u.pointer;
}

const hkTypeInfo hkxAnimatedVectorTypeInfo(
    "hkxAnimatedVector",
    "!hkxAnimatedVector",
    finishLoadedObjecthkxAnimatedVector,
    cleanupLoadedObjecthkxAnimatedVector,
    getVtablehkxAnimatedVector(),
    sizeof(hkxAnimatedVector));
