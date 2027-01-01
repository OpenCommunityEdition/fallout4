#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h"

extern const hkClass hknpMinMaxQuadTreeMinMaxLevelClass;
extern const hkClass hknpMinMaxQuadTreeClass;
extern const hkTypeInfo hknpMinMaxQuadTreeMinMaxLevelTypeInfo;
extern const hkTypeInfo hknpMinMaxQuadTreeTypeInfo;

static const hkInternalClassMember hknpMinMaxQuadTree_MinMaxLevelClass_Members[] = {
    {"minMaxData", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hknpMinMaxQuadTree::MinMaxLevel, m_minMaxData), 0},
    {"xRes", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMinMaxQuadTree::MinMaxLevel, m_xRes), 0},
    {"zRes", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMinMaxQuadTree::MinMaxLevel, m_zRes), 0},
};

const hkClass hknpMinMaxQuadTreeMinMaxLevelClass(
    "hknpMinMaxQuadTreeMinMaxLevel",
    0,
    sizeof(hknpMinMaxQuadTree::MinMaxLevel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpMinMaxQuadTree_MinMaxLevelClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpMinMaxQuadTree::MinMaxLevel::staticClass() {
    return hknpMinMaxQuadTreeMinMaxLevelClass;
}

static void finishLoadedObjecthknpMinMaxQuadTreeMinMaxLevel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpMinMaxQuadTree::MinMaxLevel(f);
}

static void cleanupLoadedObjecthknpMinMaxQuadTreeMinMaxLevel(void *p) {
    static_cast<hknpMinMaxQuadTree::MinMaxLevel *>(p)->~MinMaxLevel();
}

const hkTypeInfo hknpMinMaxQuadTreeMinMaxLevelTypeInfo(
    "hknpMinMaxQuadTreeMinMaxLevel",
    "!hknpMinMaxQuadTree::MinMaxLevel",
    finishLoadedObjecthknpMinMaxQuadTreeMinMaxLevel,
    cleanupLoadedObjecthknpMinMaxQuadTreeMinMaxLevel,
    0,
    sizeof(hknpMinMaxQuadTree::MinMaxLevel));

static const hkInternalClassMember hknpMinMaxQuadTreeClass_Members[] = {
    {"coarseTreeData", &hknpMinMaxQuadTreeMinMaxLevelClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpMinMaxQuadTree, m_coarseTreeData), 0},
    {"offset", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMinMaxQuadTree, m_offset), 0},
    {"multiplier", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMinMaxQuadTree, m_multiplier), 0},
    {"invMultiplier", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMinMaxQuadTree, m_invMultiplier), 0},
};

const hkClass hknpMinMaxQuadTreeClass(
    "hknpMinMaxQuadTree",
    0,
    sizeof(hknpMinMaxQuadTree),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpMinMaxQuadTreeClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hknpMinMaxQuadTree::staticClass() {
    return hknpMinMaxQuadTreeClass;
}

static void finishLoadedObjecthknpMinMaxQuadTree(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpMinMaxQuadTree(f);
}

static void cleanupLoadedObjecthknpMinMaxQuadTree(void *p) {
    static_cast<hknpMinMaxQuadTree *>(p)->~hknpMinMaxQuadTree();
}

const hkTypeInfo hknpMinMaxQuadTreeTypeInfo(
    "hknpMinMaxQuadTree",
    "!hknpMinMaxQuadTree",
    finishLoadedObjecthknpMinMaxQuadTree,
    cleanupLoadedObjecthknpMinMaxQuadTree,
    0,
    sizeof(hknpMinMaxQuadTree));
