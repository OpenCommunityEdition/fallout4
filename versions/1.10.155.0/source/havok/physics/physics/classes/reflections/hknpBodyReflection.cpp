#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"

extern const hkClass hknpBodyClass;
extern const hkClass hknpBodyCinfoClass;
extern const hkClass hknpShapeClass;
extern const hkClass hkAabb16Class;
extern const hkClassEnum *hknpBodySpuFlagsEnumEnum;
extern const hkTypeInfo hknpBodyTypeInfo;
extern const hkClass hkLocalFrameClass;
extern const hkTypeInfo hknpBodyCinfoTypeInfo;

static const hkInternalClassEnumItem hknpBodyFlagsEnumItems[] = {
    {1, "IS_STATIC"},
    {2, "IS_DYNAMIC"},
    {4, "IS_KEYFRAMED"},
    {8, "IS_ACTIVE"},
};

static const hkInternalClassEnumItem hknpBodySpuFlagsEnumEnumItems[] = {
    {1, "FORCE_NARROW_PHASE_PPU"},
};

static const hkInternalClassEnum hknpBodyEnums[] = {
    {"Flags", hknpBodyFlagsEnumItems, 4, 0, 0},
    {"SpuFlagsEnum", hknpBodySpuFlagsEnumEnumItems, 1, 0, 0},
};

const hkClassEnum *hknpBodyFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hknpBodyEnums[0]);
const hkClassEnum *hknpBodySpuFlagsEnumEnum = reinterpret_cast<const hkClassEnum *>(&hknpBodyEnums[1]);

const hkInternalClassMember hknpBody::Members[] = {
    {"transform", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_transform), 0},
    {"flags", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_flags), 0},
    {"collisionFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_collisionFilterInfo), 0},
    {"shape", &hknpShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpBody, m_shape), 0},
    {"aabb", &hkAabb16Class, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_aabb), 0},
    {"id", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_id), 0},
    {"nextAttachedBodyId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_nextAttachedBodyId), 0},
    {"motionId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_motionId), 0},
    {"broadPhaseId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_broadPhaseId), 0},
    {"materialId", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_materialId), 0},
    {"qualityId", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_qualityId), 0},
    {"timAngle", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_timAngle), 0},
    {"maxTimDistance", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_maxTimDistance), 0},
    {"maxContactDistance", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_maxContactDistance), 0},
    {"indexIntoActiveListOrDeactivatedIslandId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_indexIntoActiveListOrDeactivatedIslandId), 0},
    {"radiusOfComCenteredBoundingSphere", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_radiusOfComCenteredBoundingSphere), 0},
    {"spuFlags", 0, hknpBodySpuFlagsEnumEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpBody, m_spuFlags), 0},
    {"shapeSizeDiv16", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_shapeSizeDiv16), 0},
    {"motionToBodyRotation", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hknpBody, m_motionToBodyRotation), 0},
    {"userData", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBody, m_userData), 0},
};

namespace {
struct hknpBody_DefaultStruct {
    int s_defaultOffsets[20];
};
const hknpBody_DefaultStruct hknpBody_Default = {
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -2, -1, -1, -1},
};
}  // namespace

const hkClass hknpBodyClass(
    "hknpBody",
    0,
    sizeof(hknpBody),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpBodyEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hknpBody::Members),
    20,
    &hknpBody_Default,
    0,
    0,
    1);

const hkClass &hknpBody::staticClass() {
    return hknpBodyClass;
}

static void cleanupLoadedObjecthknpBody(void *p) {
    static_cast<hknpBody *>(p)->~hknpBody();
}

const hkTypeInfo hknpBodyTypeInfo(
    "hknpBody",
    "!hknpBody",
    0,
    cleanupLoadedObjecthknpBody,
    0,
    sizeof(hknpBody));

static const hkInternalClassMember hknpBodyCinfoClass_Members[] = {
    {"shape", &hknpShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::NOT_OWNED, HK_OFFSET_OF(hknpBodyCinfo, m_shape), 0},
    {"reservedBodyId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_reservedBodyId), 0},
    {"motionId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_motionId), 0},
    {"qualityId", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_qualityId), 0},
    {"materialId", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_materialId), 0},
    {"collisionFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_collisionFilterInfo), 0},
    {"flags", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_flags), 0},
    {"collisionLookAheadDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_collisionLookAheadDistance), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_name), 0},
    {"userData", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_userData), 0},
    {"position", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_position), 0},
    {"orientation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_orientation), 0},
    {"spuFlags", 0, hknpBodySpuFlagsEnumEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_spuFlags), 0},
    {"localFrame", &hkLocalFrameClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpBodyCinfo, m_localFrame), 0},
};

namespace {
struct hknpBodyCinfo_DefaultStruct {
    int s_defaultOffsets[14];
    float m_orientation[4];
};
const hknpBodyCinfo_DefaultStruct hknpBodyCinfo_Default = {
    {-1, -1, -1, -1, -1, -2, -2, -2, -1, -1, -1, HK_OFFSET_OF(hknpBodyCinfo_DefaultStruct, m_orientation), -2, -1},
    {0.0f, 0.0f, 0.0f, 1.0f},
};
}  // namespace

const hkClass hknpBodyCinfoClass(
    "hknpBodyCinfo",
    0,
    sizeof(hknpBodyCinfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpBodyCinfoClass_Members),
    14,
    &hknpBodyCinfo_Default,
    0,
    0,
    2);

const hkClass &hknpBodyCinfo::staticClass() {
    return hknpBodyCinfoClass;
}

static void finishLoadedObjecthknpBodyCinfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpBodyCinfo(f);
}

static void cleanupLoadedObjecthknpBodyCinfo(void *p) {
    static_cast<hknpBodyCinfo *>(p)->~hknpBodyCinfo();
}

const hkTypeInfo hknpBodyCinfoTypeInfo(
    "hknpBodyCinfo",
    "!hknpBodyCinfo",
    finishLoadedObjecthknpBodyCinfo,
    cleanupLoadedObjecthknpBodyCinfo,
    0,
    sizeof(hknpBodyCinfo));
