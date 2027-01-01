#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/attributes/hkxanimatedmatrix.h"

extern const hkClass hkxAnimatedMatrixClass;
extern const hkClassEnum *hkxAttributeHintEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxAnimatedMatrixTypeInfo;

static const hkInternalClassMember hkxAnimatedMatrixClass_Members[] = {
    {"matrices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkxAnimatedMatrix, m_matrices), 0},
    {"hint", 0, hkxAttributeHintEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxAnimatedMatrix, m_hint), 0},
};

const hkClass hkxAnimatedMatrixClass(
    "hkxAnimatedMatrix",
    &hkReferencedObjectClass,
    sizeof(hkxAnimatedMatrix),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxAnimatedMatrixClass_Members),
    2,
    0,
    0,
    0,
    2);

const hkClass &hkxAnimatedMatrix::staticClass() {
    return hkxAnimatedMatrixClass;
}

static void finishLoadedObjecthkxAnimatedMatrix(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxAnimatedMatrix(f);
}

static void cleanupLoadedObjecthkxAnimatedMatrix(void *p) {
    static_cast<hkxAnimatedMatrix *>(p)->~hkxAnimatedMatrix();
}

static const void *getVtablehkxAnimatedMatrix() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxAnimatedMatrix)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxAnimatedMatrix(f);
    return u.pointer;
}

const hkTypeInfo hkxAnimatedMatrixTypeInfo(
    "hkxAnimatedMatrix",
    "!hkxAnimatedMatrix",
    finishLoadedObjecthkxAnimatedMatrix,
    cleanupLoadedObjecthkxAnimatedMatrix,
    getVtablehkxAnimatedMatrix(),
    sizeof(hkxAnimatedMatrix));
