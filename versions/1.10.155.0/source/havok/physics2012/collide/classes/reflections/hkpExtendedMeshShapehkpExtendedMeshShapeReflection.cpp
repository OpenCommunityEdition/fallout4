#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/shape/compound/collection/extendedmeshshape/hkpextendedmeshshape.h"

extern const hkClass hkpExtendedMeshShapeSubpartClass;
extern const hkClass hkpExtendedMeshShapeTrianglesSubpartClass;
extern const hkClass hkpExtendedMeshShapeShapesSubpartClass;
extern const hkClass hkpExtendedMeshShapeClass;
extern const hkTypeInfo hkpExtendedMeshShapeSubpartTypeInfo;
extern const hkTypeInfo hkpExtendedMeshShapeTrianglesSubpartTypeInfo;
extern const hkClass hkpConvexShapeClass;
extern const hkTypeInfo hkpExtendedMeshShapeShapesSubpartTypeInfo;
extern const hkClassEnum *hkpWeldingUtilityWeldingTypeEnum;
extern const hkClass hkpShapeCollectionClass;
extern const hkTypeInfo hkpExtendedMeshShapeTypeInfo;

const hkInternalClassMember hkpExtendedMeshShape::Subpart::Members[] = {
    {"typeAndFlags", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::Subpart, m_typeAndFlags), 0},
    {"shapeInfo", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::Subpart, m_shapeInfo), 0},
    {"materialStriding", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpExtendedMeshShape::Subpart, m_materialStriding), 0},
    {"materialIndexStriding", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::Subpart, m_materialIndexStriding), 0},
    {"materialIndexBase", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpExtendedMeshShape::Subpart, m_materialIndexBase), 0},
    {"materialBase", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpExtendedMeshShape::Subpart, m_materialBase), 0},
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::Subpart, m_userData), 0},
};

namespace {
struct hkpExtendedMeshShapeSubpart_DefaultStruct {
    int s_defaultOffsets[7];
};
const hkpExtendedMeshShapeSubpart_DefaultStruct hkpExtendedMeshShapeSubpart_Default = {
    {-1, -1, -1, -1, -1, -1, -2},
};
}  // namespace

const hkClass hkpExtendedMeshShapeSubpartClass(
    "hkpExtendedMeshShapeSubpart",
    0,
    sizeof(hkpExtendedMeshShape::Subpart),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpExtendedMeshShape::Subpart::Members),
    7,
    &hkpExtendedMeshShapeSubpart_Default,
    0,
    0,
    3);

const hkClass &hkpExtendedMeshShape::Subpart::staticClass() {
    return hkpExtendedMeshShapeSubpartClass;
}

static void finishLoadedObjecthkpExtendedMeshShapeSubpart(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpExtendedMeshShape::Subpart(f);
}

static void cleanupLoadedObjecthkpExtendedMeshShapeSubpart(void *p) {
    static_cast<hkpExtendedMeshShape::Subpart *>(p)->~Subpart();
}

const hkTypeInfo hkpExtendedMeshShapeSubpartTypeInfo(
    "hkpExtendedMeshShapeSubpart",
    "!hkpExtendedMeshShape::Subpart",
    finishLoadedObjecthkpExtendedMeshShapeSubpart,
    cleanupLoadedObjecthkpExtendedMeshShapeSubpart,
    0,
    sizeof(hkpExtendedMeshShape::Subpart));

static const hkInternalClassMember hkpExtendedMeshShape_TrianglesSubpartClass_Members[] = {
    {"numTriangleShapes", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::TrianglesSubpart, m_numTriangleShapes), 0},
    {"vertexBase", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpExtendedMeshShape::TrianglesSubpart, m_vertexBase), 0},
    {"numVertices", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::TrianglesSubpart, m_numVertices), 0},
    {"indexBase", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpExtendedMeshShape::TrianglesSubpart, m_indexBase), 0},
    {"vertexStriding", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::TrianglesSubpart, m_vertexStriding), 0},
    {"triangleOffset", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::TrianglesSubpart, m_triangleOffset), 0},
    {"indexStriding", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::TrianglesSubpart, m_indexStriding), 0},
    {"stridingType", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::TrianglesSubpart, m_stridingType), 0},
    {"flipAlternateTriangles", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::TrianglesSubpart, m_flipAlternateTriangles), 0},
    {"extrusion", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::TrianglesSubpart, m_extrusion), 0},
    {"transform", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::TrianglesSubpart, m_transform), 0},
};

namespace {
struct hkpExtendedMeshShapeTrianglesSubpart_DefaultStruct {
    int s_defaultOffsets[11];
    int m_triangleOffset;
};
const hkpExtendedMeshShapeTrianglesSubpart_DefaultStruct hkpExtendedMeshShapeTrianglesSubpart_Default = {
    {-1, -1, -1, -1, -1, HK_OFFSET_OF(hkpExtendedMeshShapeTrianglesSubpart_DefaultStruct, m_triangleOffset), -1, -1, -1, -1, -1},
    -1,
};
}  // namespace

const hkClass hkpExtendedMeshShapeTrianglesSubpartClass(
    "hkpExtendedMeshShapeTrianglesSubpart",
    &hkpExtendedMeshShapeSubpartClass,
    sizeof(hkpExtendedMeshShape::TrianglesSubpart),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpExtendedMeshShape_TrianglesSubpartClass_Members),
    11,
    &hkpExtendedMeshShapeTrianglesSubpart_Default,
    0,
    0,
    3);

const hkClass &hkpExtendedMeshShape::TrianglesSubpart::staticClass() {
    return hkpExtendedMeshShapeTrianglesSubpartClass;
}

static void finishLoadedObjecthkpExtendedMeshShapeTrianglesSubpart(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpExtendedMeshShape::TrianglesSubpart(f);
}

static void cleanupLoadedObjecthkpExtendedMeshShapeTrianglesSubpart(void *p) {
    static_cast<hkpExtendedMeshShape::TrianglesSubpart *>(p)->~TrianglesSubpart();
}

const hkTypeInfo hkpExtendedMeshShapeTrianglesSubpartTypeInfo(
    "hkpExtendedMeshShapeTrianglesSubpart",
    "!hkpExtendedMeshShape::TrianglesSubpart",
    finishLoadedObjecthkpExtendedMeshShapeTrianglesSubpart,
    cleanupLoadedObjecthkpExtendedMeshShapeTrianglesSubpart,
    0,
    sizeof(hkpExtendedMeshShape::TrianglesSubpart));

const hkInternalClassMember hkpExtendedMeshShape::ShapesSubpart::Members[] = {
    {"childShapes", &hkpConvexShapeClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::ShapesSubpart, m_childShapes), 0},
    {"rotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::ShapesSubpart, m_rotation), 0},
    {"translation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape::ShapesSubpart, m_translation), 0},
};

const hkClass hkpExtendedMeshShapeShapesSubpartClass(
    "hkpExtendedMeshShapeShapesSubpart",
    &hkpExtendedMeshShapeSubpartClass,
    sizeof(hkpExtendedMeshShape::ShapesSubpart),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpExtendedMeshShape::ShapesSubpart::Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkpExtendedMeshShape::ShapesSubpart::staticClass() {
    return hkpExtendedMeshShapeShapesSubpartClass;
}

static void finishLoadedObjecthkpExtendedMeshShapeShapesSubpart(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpExtendedMeshShape::ShapesSubpart(f);
}

static void cleanupLoadedObjecthkpExtendedMeshShapeShapesSubpart(void *p) {
    static_cast<hkpExtendedMeshShape::ShapesSubpart *>(p)->~ShapesSubpart();
}

const hkTypeInfo hkpExtendedMeshShapeShapesSubpartTypeInfo(
    "hkpExtendedMeshShapeShapesSubpart",
    "!hkpExtendedMeshShape::ShapesSubpart",
    finishLoadedObjecthkpExtendedMeshShapeShapesSubpart,
    cleanupLoadedObjecthkpExtendedMeshShapeShapesSubpart,
    0,
    sizeof(hkpExtendedMeshShape::ShapesSubpart));

static const hkInternalClassEnumItem hkpExtendedMeshShapeIndexStridingTypeEnumItems[] = {
    {0, "INDICES_INVALID"},
    {1, "INDICES_INT8"},
    {2, "INDICES_INT16"},
    {3, "INDICES_INT32"},
    {4, "INDICES_MAX_ID"},
};

static const hkInternalClassEnumItem hkpExtendedMeshShapeMaterialIndexStridingTypeEnumItems[] = {
    {0, "MATERIAL_INDICES_INVALID"},
    {1, "MATERIAL_INDICES_INT8"},
    {2, "MATERIAL_INDICES_INT16"},
    {3, "MATERIAL_INDICES_MAX_ID"},
};

static const hkInternalClassEnumItem hkpExtendedMeshShapeSubpartTypeEnumItems[] = {
    {0, "SUBPART_TRIANGLES"},
    {1, "SUBPART_SHAPE"},
    {2, "SUBPART_TYPE_MAX"},
};

static const hkInternalClassEnumItem hkpExtendedMeshShapeSubpartTypesAndFlagsEnumItems[] = {
    {1, "SUBPART_TYPE_MASK"},
    {6, "SUBPART_MATERIAL_INDICES_MASK"},
    {1, "SUBPART_MATERIAL_INDICES_SHIFT"},
    {65528, "SUBPART_NUM_MATERIALS_MASK"},
    {3, "SUBPART_NUM_MATERIALS_SHIFT"},
};

static const hkInternalClassEnum hkpExtendedMeshShapeEnums[] = {
    {"IndexStridingType", hkpExtendedMeshShapeIndexStridingTypeEnumItems, 5, 0, 0},
    {"MaterialIndexStridingType", hkpExtendedMeshShapeMaterialIndexStridingTypeEnumItems, 4, 0, 0},
    {"SubpartType", hkpExtendedMeshShapeSubpartTypeEnumItems, 3, 0, 0},
    {"SubpartTypesAndFlags", hkpExtendedMeshShapeSubpartTypesAndFlagsEnumItems, 5, 0, 0},
};

const hkClassEnum *hkpExtendedMeshShapeIndexStridingTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpExtendedMeshShapeEnums[0]);
const hkClassEnum *hkpExtendedMeshShapeMaterialIndexStridingTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpExtendedMeshShapeEnums[1]);
const hkClassEnum *hkpExtendedMeshShapeSubpartTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpExtendedMeshShapeEnums[2]);
const hkClassEnum *hkpExtendedMeshShapeSubpartTypesAndFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hkpExtendedMeshShapeEnums[3]);

const hkInternalClassMember hkpExtendedMeshShape::Members[] = {
    {"embeddedTrianglesSubpart", &hkpExtendedMeshShapeTrianglesSubpartClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape, m_embeddedTrianglesSubpart), 0},
    {"aabbHalfExtents", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape, m_aabbHalfExtents), 0},
    {"aabbCenter", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape, m_aabbCenter), 0},
    {"materialClass", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpExtendedMeshShape, m_materialClass), 0},
    {"numBitsForSubpartIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape, m_numBitsForSubpartIndex), 0},
    {"trianglesSubparts", &hkpExtendedMeshShapeTrianglesSubpartClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape, m_trianglesSubparts), 0},
    {"shapesSubparts", &hkpExtendedMeshShapeShapesSubpartClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape, m_shapesSubparts), 0},
    {"weldingInfo", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape, m_weldingInfo), 0},
    {"weldingType", 0, hkpWeldingUtilityWeldingTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape, m_weldingType), 0},
    {"defaultCollisionFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape, m_defaultCollisionFilterInfo), 0},
    {"cachedNumChildShapes", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape, m_cachedNumChildShapes), 0},
    {"triangleRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpExtendedMeshShape, m_triangleRadius), 0},
    {"padding", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpExtendedMeshShape, m_padding), 0},
};

namespace {
struct hkpExtendedMeshShape_DefaultStruct {
    int s_defaultOffsets[13];
    unsigned char m_weldingType;
    int m_cachedNumChildShapes;
};
const hkpExtendedMeshShape_DefaultStruct hkpExtendedMeshShape_Default = {
    {
        -1, -1, -1, -2, -1, -1, -1, -1, HK_OFFSET_OF(hkpExtendedMeshShape_DefaultStruct, m_weldingType), -1,
        HK_OFFSET_OF(hkpExtendedMeshShape_DefaultStruct, m_cachedNumChildShapes), -1, -1
    },
    6,
    -1,
};
}  // namespace

const hkClass hkpExtendedMeshShapeClass(
    "hkpExtendedMeshShape",
    &hkpShapeCollectionClass,
    sizeof(hkpExtendedMeshShape),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpExtendedMeshShapeEnums),
    4,
    reinterpret_cast<const hkClassMember *>(hkpExtendedMeshShape::Members),
    13,
    &hkpExtendedMeshShape_Default,
    0,
    0,
    4);

const hkClass &hkpExtendedMeshShape::staticClass() {
    return hkpExtendedMeshShapeClass;
}

static void finishLoadedObjecthkpExtendedMeshShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpExtendedMeshShape(f);
}

static void cleanupLoadedObjecthkpExtendedMeshShape(void *p) {
    static_cast<hkpExtendedMeshShape *>(p)->~hkpExtendedMeshShape();
}

static const void *getVtablehkpExtendedMeshShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpExtendedMeshShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpExtendedMeshShape(f);
    return u.pointer;
}

const hkTypeInfo hkpExtendedMeshShapeTypeInfo(
    "hkpExtendedMeshShape",
    "!hkpExtendedMeshShape",
    finishLoadedObjecthkpExtendedMeshShape,
    cleanupLoadedObjecthkpExtendedMeshShape,
    getVtablehkpExtendedMeshShape(),
    sizeof(hkpExtendedMeshShape));
