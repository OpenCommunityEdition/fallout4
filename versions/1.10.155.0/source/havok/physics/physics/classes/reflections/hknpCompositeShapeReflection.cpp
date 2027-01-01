#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/hknpcompositeshape.h"

extern const hkClass hknpCompositeShapeClass;
extern const hkClass hknpSparseCompactMapunsignedshortClass;
extern const hkClass hknpShapeClass;
extern const hkTypeInfo hknpCompositeShapeTypeInfo;

const hkInternalClassMember hknpCompositeShape::Members[] = {
    {"edgeWeldingMap", &hknpSparseCompactMapunsignedshortClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCompositeShape, m_edgeWeldingMap), 0},
    {"shapeTagCodecInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCompositeShape, m_shapeTagCodecInfo), 0},
};

const hkClass hknpCompositeShapeClass(
    "hknpCompositeShape",
    &hknpShapeClass,
    sizeof(hknpCompositeShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpCompositeShape::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpCompositeShape::staticClass() {
    return hknpCompositeShapeClass;
}

static void cleanupLoadedObjecthknpCompositeShape(void *p) {
    static_cast<hknpCompositeShape *>(p)->~hknpCompositeShape();
}

static const void *getVtablehknpCompositeShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpCompositeShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpCompositeShape(f);
    return u.pointer;
}

static void finishLoadedObjecthknpCompositeShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpCompositeShape(f);
}

const hkTypeInfo hknpCompositeShapeTypeInfo(
    "hknpCompositeShape",
    "!hknpCompositeShape",
    finishLoadedObjecthknpCompositeShape,
    cleanupLoadedObjecthknpCompositeShape,
    getVtablehknpCompositeShape(),
    sizeof(hknpCompositeShape));
