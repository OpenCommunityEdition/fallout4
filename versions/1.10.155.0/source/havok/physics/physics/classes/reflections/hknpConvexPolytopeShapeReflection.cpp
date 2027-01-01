#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"

extern const hkClass hknpConvexPolytopeShapeFaceClass;
extern const hkClass hknpConvexPolytopeShapeClass;
extern const hkTypeInfo hknpConvexPolytopeShapeFaceTypeInfo;
extern const hkClass hknpConvexShapeClass;
extern const hkTypeInfo hknpConvexPolytopeShapeTypeInfo;

static const hkInternalClassMember hknpConvexPolytopeShape_FaceClass_Members[] = {
    {"firstIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConvexPolytopeShape::Face, m_firstIndex), 0},
    {"numIndices", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConvexPolytopeShape::Face, m_numIndices), 0},
    {"minHalfAngle", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConvexPolytopeShape::Face, m_minHalfAngle), 0},
};

const hkClass hknpConvexPolytopeShapeFaceClass(
    "hknpConvexPolytopeShapeFace",
    0,
    sizeof(hknpConvexPolytopeShape::Face),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpConvexPolytopeShape_FaceClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpConvexPolytopeShape::Face::staticClass() {
    return hknpConvexPolytopeShapeFaceClass;
}

static void cleanupLoadedObjecthknpConvexPolytopeShapeFace(void *p) {
    static_cast<hknpConvexPolytopeShape::Face *>(p)->~Face();
}

const hkTypeInfo hknpConvexPolytopeShapeFaceTypeInfo(
    "hknpConvexPolytopeShapeFace",
    "!hknpConvexPolytopeShape::Face",
    0,
    cleanupLoadedObjecthknpConvexPolytopeShapeFace,
    0,
    sizeof(hknpConvexPolytopeShape::Face));

const hkInternalClassMember hknpConvexPolytopeShape::Members[] = {
    {"planes", 0, 0, hkClassMember::TYPE_RELARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hknpConvexPolytopeShape, m_planes), 0},
    {"faces", &hknpConvexPolytopeShapeFaceClass, 0, hkClassMember::TYPE_RELARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpConvexPolytopeShape, m_faces), 0},
    {"indices", 0, 0, hkClassMember::TYPE_RELARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpConvexPolytopeShape, m_indices), 0},
};

const hkClass hknpConvexPolytopeShapeClass(
    "hknpConvexPolytopeShape",
    &hknpConvexShapeClass,
    sizeof(hknpConvexPolytopeShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpConvexPolytopeShape::Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hknpConvexPolytopeShape::staticClass() {
    return hknpConvexPolytopeShapeClass;
}

static void finishLoadedObjecthknpConvexPolytopeShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpConvexPolytopeShape(f);
}

static void cleanupLoadedObjecthknpConvexPolytopeShape(void *p) {
    static_cast<hknpConvexPolytopeShape *>(p)->~hknpConvexPolytopeShape();
}

static const void *getVtablehknpConvexPolytopeShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpConvexPolytopeShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpConvexPolytopeShape(f);
    return u.pointer;
}

const hkTypeInfo hknpConvexPolytopeShapeTypeInfo(
    "hknpConvexPolytopeShape",
    "!hknpConvexPolytopeShape",
    finishLoadedObjecthknpConvexPolytopeShape,
    cleanupLoadedObjecthknpConvexPolytopeShape,
    getVtablehknpConvexPolytopeShape(),
    sizeof(hknpConvexPolytopeShape));
