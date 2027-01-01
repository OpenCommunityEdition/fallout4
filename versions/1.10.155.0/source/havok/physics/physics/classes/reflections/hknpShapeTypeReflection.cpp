#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

extern const hkClass hknpCollisionDispatchTypeClass;
extern const hkClass hknpShapeTypeClass;
extern const hkTypeInfo hknpCollisionDispatchTypeTypeInfo;
extern const hkTypeInfo hknpShapeTypeTypeInfo;

static const hkInternalClassEnumItem hknpCollisionDispatchTypeEnumEnumItems[] = {
    {0, "NONE"},
    {1, "CONVEX"},
    {2, "COMPOSITE"},
    {3, "DISTANCE_FIELD"},
    {4, "USER"},
    {5, "NUM_TYPES"},
};

static const hkInternalClassEnum hknpCollisionDispatchTypeEnums[] = {
    {"Enum", hknpCollisionDispatchTypeEnumEnumItems, 6, 0, 0},
};

const hkClassEnum *hknpCollisionDispatchTypeEnumEnum = reinterpret_cast<const hkClassEnum *>(&hknpCollisionDispatchTypeEnums[0]);

const hkClass hknpCollisionDispatchTypeClass(
    "hknpCollisionDispatchType",
    0,
    sizeof(hknpCollisionDispatchType),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpCollisionDispatchTypeEnums),
    1,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hknpCollisionDispatchType::staticClass() {
    return hknpCollisionDispatchTypeClass;
}

static void cleanupLoadedObjecthknpCollisionDispatchType(void *p) {
    static_cast<hknpCollisionDispatchType *>(p)->~hknpCollisionDispatchType();
}

const hkTypeInfo hknpCollisionDispatchTypeTypeInfo(
    "hknpCollisionDispatchType",
    "!hknpCollisionDispatchType",
    0,
    cleanupLoadedObjecthknpCollisionDispatchType,
    0,
    sizeof(hknpCollisionDispatchType));

static const hkInternalClassEnumItem hknpShapeTypeEnumEnumItems[] = {
    {0, "CONVEX"},
    {1, "CONVEX_POLYTOPE"},
    {2, "SPHERE"},
    {3, "CAPSULE"},
    {4, "TRIANGLE"},
    {5, "COMPRESSED_MESH"},
    {6, "EXTERN_MESH"},
    {7, "STATIC_COMPOUND"},
    {8, "DYNAMIC_COMPOUND"},
    {9, "HEIGHT_FIELD"},
    {10, "COMPRESSED_HEIGHT_FIELD"},
    {11, "SCALED_CONVEX"},
    {12, "MASKED"},
    {13, "MASKED_COMPOUND"},
    {14, "LOD"},
    {15, "DUMMY"},
    {16, "USER_0"},
    {17, "USER_1"},
    {18, "USER_2"},
    {19, "USER_3"},
    {20, "NUM_SHAPE_TYPES"},
    {21, "INVALID"},
};

static const hkInternalClassEnum hknpShapeTypeEnums[] = {
    {"Enum", hknpShapeTypeEnumEnumItems, 22, 0, 0},
};

const hkClassEnum *hknpShapeTypeEnumEnum = reinterpret_cast<const hkClassEnum *>(&hknpShapeTypeEnums[0]);

const hkClass hknpShapeTypeClass(
    "hknpShapeType",
    0,
    sizeof(hknpShapeType),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpShapeTypeEnums),
    1,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hknpShapeType::staticClass() {
    return hknpShapeTypeClass;
}

static void cleanupLoadedObjecthknpShapeType(void *p) {
    static_cast<hknpShapeType *>(p)->~hknpShapeType();
}

const hkTypeInfo hknpShapeTypeTypeInfo(
    "hknpShapeType",
    "!hknpShapeType",
    0,
    cleanupLoadedObjecthknpShapeType,
    0,
    sizeof(hknpShapeType));
