#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/agent/collidable/hkpcollidable.h"

extern const hkClass hkpCollidableBoundingVolumeDataClass;
extern const hkClass hkpCollidableClass;
extern const hkTypeInfo hkpCollidableBoundingVolumeDataTypeInfo;
extern const hkClass hkpTypedBroadPhaseHandleClass;
extern const hkClass hkpCdBodyClass;

static const hkInternalClassMember hkpCollidable_BoundingVolumeDataClass_Members[] = {
    {"min", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hkpCollidable::BoundingVolumeData, m_min), 0},
    {"expansionMin", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hkpCollidable::BoundingVolumeData, m_expansionMin), 0},
    {"expansionShift", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCollidable::BoundingVolumeData, m_expansionShift), 0},
    {"max", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hkpCollidable::BoundingVolumeData, m_max), 0},
    {"expansionMax", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hkpCollidable::BoundingVolumeData, m_expansionMax), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpCollidable::BoundingVolumeData, m_padding), 0},
    {"numChildShapeAabbs", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpCollidable::BoundingVolumeData, m_numChildShapeAabbs), 0},
    {"capacityChildShapeAabbs", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpCollidable::BoundingVolumeData, m_capacityChildShapeAabbs), 0},
    {"childShapeAabbs", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpCollidable::BoundingVolumeData, m_childShapeAabbs), 0},
    {"childShapeKeys", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpCollidable::BoundingVolumeData, m_childShapeKeys), 0},
};

const hkClass hkpCollidableBoundingVolumeDataClass(
    "hkpCollidableBoundingVolumeData",
    0,
    sizeof(hkpCollidable::BoundingVolumeData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpCollidable_BoundingVolumeDataClass_Members),
    10,
    0,
    0,
    0,
    1);

const hkClass &hkpCollidable::BoundingVolumeData::staticClass() {
    return hkpCollidableBoundingVolumeDataClass;
}

static void finishLoadedObjecthkpCollidableBoundingVolumeData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpCollidable::BoundingVolumeData(f);
}

static void cleanupLoadedObjecthkpCollidableBoundingVolumeData(void *p) {
    static_cast<hkpCollidable::BoundingVolumeData *>(p)->~BoundingVolumeData();
}

const hkTypeInfo hkpCollidableBoundingVolumeDataTypeInfo(
    "hkpCollidableBoundingVolumeData",
    "!hkpCollidable::BoundingVolumeData",
    finishLoadedObjecthkpCollidableBoundingVolumeData,
    cleanupLoadedObjecthkpCollidableBoundingVolumeData,
    0,
    sizeof(hkpCollidable::BoundingVolumeData));

static const hkInternalClassEnumItem hkpCollidableForceCollideOntoPpuReasonsEnumItems[] = {
    {1, "FORCE_PPU_USER_REQUEST"},
    {2, "FORCE_PPU_SHAPE_REQUEST"},
    {4, "FORCE_PPU_MODIFIER_REQUEST"},
    {8, "FORCE_PPU_SHAPE_UNCHECKED"},
};

static const hkInternalClassEnum hkpCollidableEnums[] = {
    {"ForceCollideOntoPpuReasons", hkpCollidableForceCollideOntoPpuReasonsEnumItems, 4, 0, 0},
};

const hkClassEnum *hkpCollidableForceCollideOntoPpuReasonsEnum = reinterpret_cast<const hkClassEnum *>(&hkpCollidableEnums[0]);

const hkInternalClassMember hkpCollidable::Members[] = {
    {"ownerOffset", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpCollidable, m_ownerOffset), 0},
    {"forceCollideOntoPpu", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCollidable, m_forceCollideOntoPpu), 0},
    {"shapeSizeOnSpu", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpCollidable, m_shapeSizeOnSpu), 0},
    {"broadPhaseHandle", &hkpTypedBroadPhaseHandleClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCollidable, m_broadPhaseHandle), 0},
    {"boundingVolumeData", &hkpCollidableBoundingVolumeDataClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpCollidable, m_boundingVolumeData), 0},
    {"allowedPenetrationDepth", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCollidable, m_allowedPenetrationDepth), 0},
};

const hkClass hkpCollidableClass(
    "hkpCollidable",
    &hkpCdBodyClass,
    sizeof(hkpCollidable),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpCollidableEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpCollidable::Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hkpCollidable::staticClass() {
    return hkpCollidableClass;
}
