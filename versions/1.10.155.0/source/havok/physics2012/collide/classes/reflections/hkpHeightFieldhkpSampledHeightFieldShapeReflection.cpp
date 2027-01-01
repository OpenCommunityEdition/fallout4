#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/shape/heightfield/sampledheightfield/hkpsampledheightfieldshape.h"

extern const hkClass hkpSampledHeightFieldShapeCoarseMinMaxLevelClass;
extern const hkClass hkpSampledHeightFieldShapeClass;
extern const hkTypeInfo hkpSampledHeightFieldShapeCoarseMinMaxLevelTypeInfo;
extern const hkClassEnum *hkpSampledHeightFieldShapeHeightFieldTypeEnum;
extern const hkClass hkpHeightFieldShapeClass;
extern const hkTypeInfo hkpSampledHeightFieldShapeTypeInfo;

static const hkInternalClassMember hkpSampledHeightFieldShape_CoarseMinMaxLevelClass_Members[] = {
    {"minMaxData", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape::CoarseMinMaxLevel, m_minMaxData), 0},
    {"xRes", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape::CoarseMinMaxLevel, m_xRes), 0},
    {"zRes", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape::CoarseMinMaxLevel, m_zRes), 0},
};

const hkClass hkpSampledHeightFieldShapeCoarseMinMaxLevelClass(
    "hkpSampledHeightFieldShapeCoarseMinMaxLevel",
    0,
    sizeof(hkpSampledHeightFieldShape::CoarseMinMaxLevel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpSampledHeightFieldShape_CoarseMinMaxLevelClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkpSampledHeightFieldShape::CoarseMinMaxLevel::staticClass() {
    return hkpSampledHeightFieldShapeCoarseMinMaxLevelClass;
}

static void finishLoadedObjecthkpSampledHeightFieldShapeCoarseMinMaxLevel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpSampledHeightFieldShape::CoarseMinMaxLevel(f);
}

static void cleanupLoadedObjecthkpSampledHeightFieldShapeCoarseMinMaxLevel(void *p) {
    static_cast<hkpSampledHeightFieldShape::CoarseMinMaxLevel *>(p)->~CoarseMinMaxLevel();
}

const hkTypeInfo hkpSampledHeightFieldShapeCoarseMinMaxLevelTypeInfo(
    "hkpSampledHeightFieldShapeCoarseMinMaxLevel",
    "!hkpSampledHeightFieldShape::CoarseMinMaxLevel",
    finishLoadedObjecthkpSampledHeightFieldShapeCoarseMinMaxLevel,
    cleanupLoadedObjecthkpSampledHeightFieldShapeCoarseMinMaxLevel,
    0,
    sizeof(hkpSampledHeightFieldShape::CoarseMinMaxLevel));

static const hkInternalClassEnumItem hkpSampledHeightFieldShapeHeightFieldTypeEnumItems[] = {
    {0, "HEIGHTFIELD_STORAGE"},
    {1, "HEIGHTFIELD_COMPRESSED"},
    {2, "HEIGHTFIELD_USER"},
    {3, "HEIGHTFIELD_MAX_ID"},
};

static const hkInternalClassEnum hkpSampledHeightFieldShapeEnums[] = {
    {"HeightFieldType", hkpSampledHeightFieldShapeHeightFieldTypeEnumItems, 4, 0, 0},
};

const hkClassEnum *hkpSampledHeightFieldShapeHeightFieldTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpSampledHeightFieldShapeEnums[0]);

static const hkInternalClassMember hkpSampledHeightFieldShapeClass_Members[] = {
    {"coarseTreeData", &hkpSampledHeightFieldShapeCoarseMinMaxLevelClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_coarseTreeData), 0},
    {"coarseness", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_coarseness), 0},
    {"raycastMinY", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_raycastMinY), 0},
    {"raycastMaxY", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_raycastMaxY), 0},
    {"xRes", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_xRes), 0},
    {"zRes", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_zRes), 0},
    {"heightCenter", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_heightCenter), 0},
    {"useProjectionBasedHeight", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_useProjectionBasedHeight), 0},
    {"heightfieldType", 0, hkpSampledHeightFieldShapeHeightFieldTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_heightfieldType), 0},
    {"intToFloatScale", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_intToFloatScale), 0},
    {"floatToIntScale", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_floatToIntScale), 0},
    {"floatToIntOffsetFloorCorrected", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_floatToIntOffsetFloorCorrected), 0},
    {"extents", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSampledHeightFieldShape, m_extents), 0},
};

namespace {
struct hkpSampledHeightFieldShape_DefaultStruct {
    int s_defaultOffsets[13];
    unsigned char m_heightfieldType;
};
const hkpSampledHeightFieldShape_DefaultStruct hkpSampledHeightFieldShape_Default = {
    {-1, -1, -1, -1, -1, -1, -1, -1, HK_OFFSET_OF(hkpSampledHeightFieldShape_DefaultStruct, m_heightfieldType), -1, -1, -1, -1},
    2,
};
}  // namespace

const hkClass hkpSampledHeightFieldShapeClass(
    "hkpSampledHeightFieldShape",
    &hkpHeightFieldShapeClass,
    sizeof(hkpSampledHeightFieldShape),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpSampledHeightFieldShapeEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpSampledHeightFieldShapeClass_Members),
    13,
    &hkpSampledHeightFieldShape_Default,
    0,
    0,
    1);

const hkClass &hkpSampledHeightFieldShape::staticClass() {
    return hkpSampledHeightFieldShapeClass;
}

static void finishLoadedObjecthkpSampledHeightFieldShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpSampledHeightFieldShape(f);
}

static void cleanupLoadedObjecthkpSampledHeightFieldShape(void *p) {
    static_cast<hkpSampledHeightFieldShape *>(p)->~hkpSampledHeightFieldShape();
}

static const void *getVtablehkpSampledHeightFieldShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpSampledHeightFieldShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpSampledHeightFieldShape(f);
    return u.pointer;
}

const hkTypeInfo hkpSampledHeightFieldShapeTypeInfo(
    "hkpSampledHeightFieldShape",
    "!hkpSampledHeightFieldShape",
    finishLoadedObjecthkpSampledHeightFieldShape,
    cleanupLoadedObjecthkpSampledHeightFieldShape,
    getVtablehkpSampledHeightFieldShape(),
    sizeof(hkpSampledHeightFieldShape));
