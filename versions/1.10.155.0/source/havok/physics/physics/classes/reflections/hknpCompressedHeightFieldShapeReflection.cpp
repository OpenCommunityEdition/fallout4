#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpcompressedheightfieldshape.h"

extern const hkClass hknpCompressedHeightFieldShapeClass;
extern const hkClass hknpHeightFieldShapeClass;
extern const hkTypeInfo hknpCompressedHeightFieldShapeTypeInfo;

static const hkInternalClassMember hknpCompressedHeightFieldShapeClass_Members[] = {
    {"storage", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hknpCompressedHeightFieldShape, m_storage), 0},
    {"shapeTags", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hknpCompressedHeightFieldShape, m_shapeTags), 0},
    {"triangleFlip", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCompressedHeightFieldShape, m_triangleFlip), 0},
    {"offset", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCompressedHeightFieldShape, m_offset), 0},
    {"scale", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCompressedHeightFieldShape, m_scale), 0},
};

const hkClass hknpCompressedHeightFieldShapeClass(
    "hknpCompressedHeightFieldShape",
    &hknpHeightFieldShapeClass,
    sizeof(hknpCompressedHeightFieldShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpCompressedHeightFieldShapeClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hknpCompressedHeightFieldShape::staticClass() {
    return hknpCompressedHeightFieldShapeClass;
}

static void finishLoadedObjecthknpCompressedHeightFieldShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpCompressedHeightFieldShape(f);
}

static void cleanupLoadedObjecthknpCompressedHeightFieldShape(void *p) {
    static_cast<hknpCompressedHeightFieldShape *>(p)->~hknpCompressedHeightFieldShape();
}

static const void *getVtablehknpCompressedHeightFieldShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpCompressedHeightFieldShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpCompressedHeightFieldShape(f);
    return u.pointer;
}

const hkTypeInfo hknpCompressedHeightFieldShapeTypeInfo(
    "hknpCompressedHeightFieldShape",
    "!hknpCompressedHeightFieldShape",
    finishLoadedObjecthknpCompressedHeightFieldShape,
    cleanupLoadedObjecthknpCompressedHeightFieldShape,
    getVtablehknpCompressedHeightFieldShape(),
    sizeof(hknpCompressedHeightFieldShape));
