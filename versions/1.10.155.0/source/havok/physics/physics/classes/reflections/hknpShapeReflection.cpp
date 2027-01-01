#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"

extern const hkClass hknpShapeClass;
extern const hkClass hknpShapeMassPropertiesClass;
extern const hkClassEnum *hknpShapeFlagsEnumEnum;
extern const hkClassEnum *hknpCollisionDispatchTypeEnumEnum;
extern const hkClass hkRefCountedPropertiesClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpShapeTypeInfo;
extern const hkClass hkCompressedMassPropertiesClass;
extern const hkTypeInfo hknpShapeMassPropertiesTypeInfo;

static const hkInternalClassEnumItem hknpShapeFlagsEnumEnumItems[] = {
    {1, "IS_CONVEX_SHAPE"},
    {2, "IS_CONVEX_POLYTOPE_SHAPE"},
    {4, "IS_COMPOSITE_SHAPE"},
    {8, "IS_HEIGHT_FIELD_SHAPE"},
    {16, "USE_SINGLE_POINT_MANIFOLD"},
    {32, "IS_INTERIOR_TRIANGLE"},
    {64, "SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES"},
    {128, "USE_NORMAL_TO_FIND_SUPPORT_PLANE"},
    {256, "USE_SMALL_FACE_INDICES"},
    {512, "NO_GET_SHAPE_KEYS_ON_SPU"},
    {1024, "SHAPE_NOT_SUPPORTED_ON_SPU"},
    {2048, "IS_TRIANGLE_OR_QUAD_SHAPE"},
    {4096, "IS_QUAD_SHAPE"},
};

static const hkInternalClassEnumItem hknpShapeScaleModeEnumItems[] = {
    {0, "SCALE_SURFACE"},
    {1, "SCALE_VERTICES"},
};

static const hkInternalClassEnumItem hknpShapeConvexRadiusDisplayModeEnumItems[] = {
    {0, "CONVEX_RADIUS_DISPLAY_NONE"},
    {1, "CONVEX_RADIUS_DISPLAY_PLANAR"},
    {2, "CONVEX_RADIUS_DISPLAY_ROUNDED"},
};

static const hkInternalClassEnum hknpShapeEnums[] = {
    {"FlagsEnum", hknpShapeFlagsEnumEnumItems, 13, 0, 0},
    {"ScaleMode", hknpShapeScaleModeEnumItems, 2, 0, 0},
    {"ConvexRadiusDisplayMode", hknpShapeConvexRadiusDisplayModeEnumItems, 3, 0, 0},
};

const hkClassEnum *hknpShapeFlagsEnumEnum = reinterpret_cast<const hkClassEnum *>(&hknpShapeEnums[0]);
const hkClassEnum *hknpShapeScaleModeEnum = reinterpret_cast<const hkClassEnum *>(&hknpShapeEnums[1]);
const hkClassEnum *hknpShapeConvexRadiusDisplayModeEnum = reinterpret_cast<const hkClassEnum *>(&hknpShapeEnums[2]);

const hkInternalClassMember hknpShape::Members[] = {
    {"flags", 0, hknpShapeFlagsEnumEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT16, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hknpShape, m_flags), 0},
    {"numShapeKeyBits", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpShape, m_numShapeKeyBits), 0},
    {"dispatchType", 0, hknpCollisionDispatchTypeEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpShape, m_dispatchType), 0},
    {"convexRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpShape, m_convexRadius), 0},
    {"userData", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpShape, m_userData), 0},
    {"properties", &hkRefCountedPropertiesClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpShape, m_properties), 0},
};

const hkClass hknpShapeClass(
    "hknpShape",
    &hkReferencedObjectClass,
    sizeof(hknpShape),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpShapeEnums),
    3,
    reinterpret_cast<const hkClassMember *>(hknpShape::Members),
    6,
    0,
    0,
    0,
    2);

const hkClass &hknpShape::staticClass() {
    return hknpShapeClass;
}

static void finishLoadedObjecthknpShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpShape(f);
}

static void cleanupLoadedObjecthknpShape(void *p) {
    static_cast<hknpShape *>(p)->~hknpShape();
}

static const void *getVtablehknpShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpShape(f);
    return u.pointer;
}

const hkTypeInfo hknpShapeTypeInfo(
    "hknpShape",
    "!hknpShape",
    finishLoadedObjecthknpShape,
    cleanupLoadedObjecthknpShape,
    getVtablehknpShape(),
    sizeof(hknpShape));

static const hkInternalClassMember hknpShapeMassPropertiesClass_Members[] = {
    {"compressedMassProperties", &hkCompressedMassPropertiesClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_8, HK_OFFSET_OF(hknpShapeMassProperties, m_compressedMassProperties), 0},
};

const hkClass hknpShapeMassPropertiesClass(
    "hknpShapeMassProperties",
    &hkReferencedObjectClass,
    sizeof(hknpShapeMassProperties),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpShapeMassPropertiesClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpShapeMassProperties::staticClass() {
    return hknpShapeMassPropertiesClass;
}

static void finishLoadedObjecthknpShapeMassProperties(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpShapeMassProperties(f);
}

static void cleanupLoadedObjecthknpShapeMassProperties(void *p) {
    static_cast<hknpShapeMassProperties *>(p)->~hknpShapeMassProperties();
}

static const void *getVtablehknpShapeMassProperties() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpShapeMassProperties)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpShapeMassProperties(f);
    return u.pointer;
}

const hkTypeInfo hknpShapeMassPropertiesTypeInfo(
    "hknpShapeMassProperties",
    "!hknpShapeMassProperties",
    finishLoadedObjecthknpShapeMassProperties,
    cleanupLoadedObjecthknpShapeMassProperties,
    getVtablehknpShapeMassProperties(),
    sizeof(hknpShapeMassProperties));
