#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/lod/hknplodshape.h"

extern const hkClass hknpLodShapeLevelOfDetailInfoClass;
extern const hkClass hknpLodShapeClass;
extern const hkTypeInfo hknpLodShapeLevelOfDetailInfoTypeInfo;
extern const hkClass hknpShapeClass;
extern const hkClass hkAabbClass;
extern const hkClass hknpCompositeShapeClass;
extern const hkTypeInfo hknpLodShapeTypeInfo;

static const hkInternalClassMember hknpLodShape_LevelOfDetailInfoClass_Members[] = {
    {"maxDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpLodShape::LevelOfDetailInfo, m_maxDistance), 0},
    {"maxShrink", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpLodShape::LevelOfDetailInfo, m_maxShrink), 0},
};

const hkClass hknpLodShapeLevelOfDetailInfoClass(
    "hknpLodShapeLevelOfDetailInfo",
    0,
    sizeof(hknpLodShape::LevelOfDetailInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpLodShape_LevelOfDetailInfoClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpLodShape::LevelOfDetailInfo::staticClass() {
    return hknpLodShapeLevelOfDetailInfoClass;
}

static void cleanupLoadedObjecthknpLodShapeLevelOfDetailInfo(void *p) {
    static_cast<hknpLodShape::LevelOfDetailInfo *>(p)->~LevelOfDetailInfo();
}

const hkTypeInfo hknpLodShapeLevelOfDetailInfoTypeInfo(
    "hknpLodShapeLevelOfDetailInfo",
    "!hknpLodShape::LevelOfDetailInfo",
    0,
    cleanupLoadedObjecthknpLodShapeLevelOfDetailInfo,
    0,
    sizeof(hknpLodShape::LevelOfDetailInfo));

static const hkInternalClassMember hknpLodShapeClass_Members[] = {
    {"numLevelsOfDetail", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpLodShape, m_numLevelsOfDetail), 0},
    {"infos", &hknpLodShapeLevelOfDetailInfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 8, 0, HK_OFFSET_OF(hknpLodShape, m_infos), 0},
    {"shapes", &hknpShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 8, 0, HK_OFFSET_OF(hknpLodShape, m_shapes), 0},
    {"shapesMemorySizes", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 8, 0, HK_OFFSET_OF(hknpLodShape, m_shapesMemorySizes), 0},
    {"indexCurrentShapeOnSpu", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpLodShape, m_indexCurrentShapeOnSpu), 0},
    {"currentShapePpuAddress", &hknpShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpLodShape, m_currentShapePpuAddress), 0},
    {"maximumAabb", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpLodShape, m_maximumAabb), 0},
};

const hkClass hknpLodShapeClass(
    "hknpLodShape",
    &hknpCompositeShapeClass,
    sizeof(hknpLodShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpLodShapeClass_Members),
    7,
    0,
    0,
    0,
    1);

const hkClass &hknpLodShape::staticClass() {
    return hknpLodShapeClass;
}

static void finishLoadedObjecthknpLodShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpLodShape(f);
}

static void cleanupLoadedObjecthknpLodShape(void *p) {
    static_cast<hknpLodShape *>(p)->~hknpLodShape();
}

static const void *getVtablehknpLodShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpLodShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpLodShape(f);
    return u.pointer;
}

const hkTypeInfo hknpLodShapeTypeInfo(
    "hknpLodShape",
    "!hknpLodShape",
    finishLoadedObjecthknpLodShape,
    cleanupLoadedObjecthknpLodShape,
    getVtablehknpLodShape(),
    sizeof(hknpLodShape));
