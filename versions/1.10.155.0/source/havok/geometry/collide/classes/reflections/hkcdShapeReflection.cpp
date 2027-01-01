#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"

extern const hkClass hkcdShapeTypeClass;
extern const hkClass hkcdShapeDispatchTypeClass;
extern const hkClass hkcdShapeInfoCodecTypeClass;
extern const hkClass hkcdShapeClass;
extern const hkClassEnum *hkcdShapeDispatchTypeShapeDispatchTypeEnumEnum;
extern const hkClassEnum *hkcdShapeInfoCodecTypeShapeInfoCodecTypeEnumEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkcdShapeTypeInfo;
extern const hkTypeInfo hkcdShapeDispatchTypeTypeInfo;
extern const hkTypeInfo hkcdShapeInfoCodecTypeTypeInfo;
extern const hkTypeInfo hkcdShapeTypeTypeInfo;

static const hkInternalClassMember hkcdShapeClass_Members[] = {
    {"type", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkcdShape, m_type), 0},
    {"dispatchType", 0, hkcdShapeDispatchTypeShapeDispatchTypeEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkcdShape, m_dispatchType), 0},
    {"bitsPerKey", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdShape, m_bitsPerKey), 0},
    {"shapeInfoCodecType", 0, hkcdShapeInfoCodecTypeShapeInfoCodecTypeEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkcdShape, m_shapeInfoCodecType), 0},
};

const hkClass hkcdShapeClass(
    "hkcdShape",
    &hkReferencedObjectClass,
    sizeof(hkcdShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkcdShapeClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkcdShape::staticClass() {
    return hkcdShapeClass;
}

static void finishLoadedObjecthkcdShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkcdShape(f);
}

static void cleanupLoadedObjecthkcdShape(void *p) {
    static_cast<hkcdShape *>(p)->~hkcdShape();
}

static const void *getVtablehkcdShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkcdShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkcdShape(f);
    return u.pointer;
}

const hkTypeInfo hkcdShapeTypeInfo(
    "hkcdShape",
    "!hkcdShape",
    finishLoadedObjecthkcdShape,
    cleanupLoadedObjecthkcdShape,
    getVtablehkcdShape(),
    sizeof(hkcdShape));

static const hkInternalClassEnumItem hkcdShapeDispatchTypeShapeDispatchTypeEnumEnumItems[] = {
    {0, "CONVEX_IMPLICIT"},
    {1, "CONVEX"},
    {2, "HEIGHT_FIELD"},
    {3, "COMPOSITE"},
    {4, "USER"},
    {5, "NUM_DISPATCH_TYPES"},
};

static const hkInternalClassEnum hkcdShapeDispatchTypeEnums[] = {
    {"ShapeDispatchTypeEnum", hkcdShapeDispatchTypeShapeDispatchTypeEnumEnumItems, 6, 0, 0},
};

const hkClassEnum *hkcdShapeDispatchTypeShapeDispatchTypeEnumEnum = reinterpret_cast<const hkClassEnum *>(&hkcdShapeDispatchTypeEnums[0]);

const hkClass hkcdShapeDispatchTypeClass(
    "hkcdShapeDispatchType",
    0,
    sizeof(hkcdShapeDispatchType),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkcdShapeDispatchTypeEnums),
    1,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkcdShapeDispatchType::staticClass() {
    return hkcdShapeDispatchTypeClass;
}

static void cleanupLoadedObjecthkcdShapeDispatchType(void *p) {
    static_cast<hkcdShapeDispatchType *>(p)->~hkcdShapeDispatchType();
}

const hkTypeInfo hkcdShapeDispatchTypeTypeInfo(
    "hkcdShapeDispatchType",
    "!hkcdShapeDispatchType",
    0,
    cleanupLoadedObjecthkcdShapeDispatchType,
    0,
    sizeof(hkcdShapeDispatchType));

static const hkInternalClassEnumItem hkcdShapeInfoCodecTypeShapeInfoCodecTypeEnumEnumItems[] = {
    {0, "NULL_CODEC"},
    {1, "UFM358"},
    {16, "MAX_NUM_CODECS"},
};

static const hkInternalClassEnum hkcdShapeInfoCodecTypeEnums[] = {
    {"ShapeInfoCodecTypeEnum", hkcdShapeInfoCodecTypeShapeInfoCodecTypeEnumEnumItems, 3, 0, 0},
};

const hkClassEnum *hkcdShapeInfoCodecTypeShapeInfoCodecTypeEnumEnum = reinterpret_cast<const hkClassEnum *>(&hkcdShapeInfoCodecTypeEnums[0]);

const hkClass hkcdShapeInfoCodecTypeClass(
    "hkcdShapeInfoCodecType",
    0,
    sizeof(hkcdShapeInfoCodecType),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkcdShapeInfoCodecTypeEnums),
    1,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkcdShapeInfoCodecType::staticClass() {
    return hkcdShapeInfoCodecTypeClass;
}

static void cleanupLoadedObjecthkcdShapeInfoCodecType(void *p) {
    static_cast<hkcdShapeInfoCodecType *>(p)->~hkcdShapeInfoCodecType();
}

const hkTypeInfo hkcdShapeInfoCodecTypeTypeInfo(
    "hkcdShapeInfoCodecType",
    "!hkcdShapeInfoCodecType",
    0,
    cleanupLoadedObjecthkcdShapeInfoCodecType,
    0,
    sizeof(hkcdShapeInfoCodecType));

static const hkInternalClassEnumItem hkcdShapeTypeShapeTypeEnumEnumItems[] = {
    {0, "SPHERE"},
    {1, "CYLINDER"},
    {2, "TRIANGLE"},
    {3, "BOX"},
    {4, "CAPSULE"},
    {5, "CONVEX_VERTICES"},
    {6, "TRI_SAMPLED_HEIGHT_FIELD_COLLECTION"},
    {7, "TRI_SAMPLED_HEIGHT_FIELD_BV_TREE"},
    {8, "LIST"},
    {9, "MOPP"},
    {10, "CONVEX_TRANSLATE"},
    {11, "CONVEX_TRANSFORM"},
    {12, "SAMPLED_HEIGHT_FIELD"},
    {13, "EXTENDED_MESH"},
    {14, "TRANSFORM"},
    {15, "COMPRESSED_MESH"},
    {16, "STATIC_COMPOUND"},
    {17, "BV_COMPRESSED_MESH"},
    {18, "COLLECTION"},
    {19, "USER0"},
    {20, "USER1"},
    {21, "USER2"},
    {22, "BV_TREE"},
    {23, "CONVEX"},
    {24, "CONVEX_PIECE"},
    {25, "MULTI_SPHERE"},
    {26, "CONVEX_LIST"},
    {27, "TRIANGLE_COLLECTION"},
    {28, "HEIGHT_FIELD"},
    {29, "SPHERE_REP"},
    {30, "BV"},
    {31, "PLANE"},
    {32, "PHANTOM_CALLBACK"},
    {33, "MULTI_RAY"},
    {34, "INVALID"},
    {0, "FIRST_SHAPE_TYPE"},
    {22, "MAX_SPU_SHAPE_TYPE"},
    {35, "MAX_PPU_SHAPE_TYPE"},
    {-1, "ALL_SHAPE_TYPES"},
};

static const hkInternalClassEnum hkcdShapeTypeEnums[] = {
    {"ShapeTypeEnum", hkcdShapeTypeShapeTypeEnumEnumItems, 39, 0, 0},
};

const hkClassEnum *hkcdShapeTypeShapeTypeEnumEnum = reinterpret_cast<const hkClassEnum *>(&hkcdShapeTypeEnums[0]);

const hkClass hkcdShapeTypeClass(
    "hkcdShapeType",
    0,
    sizeof(hkcdShapeType),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkcdShapeTypeEnums),
    1,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkcdShapeType::staticClass() {
    return hkcdShapeTypeClass;
}

static void cleanupLoadedObjecthkcdShapeType(void *p) {
    static_cast<hkcdShapeType *>(p)->~hkcdShapeType();
}

const hkTypeInfo hkcdShapeTypeTypeInfo(
    "hkcdShapeType",
    "!hkcdShapeType",
    0,
    cleanupLoadedObjecthkcdShapeType,
    0,
    sizeof(hkcdShapeType));
