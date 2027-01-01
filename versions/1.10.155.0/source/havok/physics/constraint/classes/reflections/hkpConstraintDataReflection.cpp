#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"

extern const hkClass hkpConstraintDataClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hkpConstraintDataConstraintTypeEnumItems[] = {
    {0, "CONSTRAINT_TYPE_BALLANDSOCKET"},
    {1, "CONSTRAINT_TYPE_HINGE"},
    {2, "CONSTRAINT_TYPE_LIMITEDHINGE"},
    {3, "CONSTRAINT_TYPE_POINTTOPATH"},
    {6, "CONSTRAINT_TYPE_PRISMATIC"},
    {7, "CONSTRAINT_TYPE_RAGDOLL"},
    {8, "CONSTRAINT_TYPE_STIFFSPRING"},
    {9, "CONSTRAINT_TYPE_WHEEL"},
    {10, "CONSTRAINT_TYPE_GENERIC"},
    {11, "CONSTRAINT_TYPE_CONTACT"},
    {12, "CONSTRAINT_TYPE_BREAKABLE"},
    {13, "CONSTRAINT_TYPE_MALLEABLE"},
    {14, "CONSTRAINT_TYPE_POINTTOPLANE"},
    {15, "CONSTRAINT_TYPE_PULLEY"},
    {16, "CONSTRAINT_TYPE_ROTATIONAL"},
    {18, "CONSTRAINT_TYPE_HINGE_LIMITS"},
    {19, "CONSTRAINT_TYPE_RAGDOLL_LIMITS"},
    {20, "CONSTRAINT_TYPE_CUSTOM"},
    {21, "CONSTRAINT_TYPE_RACK_AND_PINION"},
    {22, "CONSTRAINT_TYPE_COG_WHEEL"},
    {23, "CONSTRAINT_TYPE_FIXED"},
    {24, "CONSTRAINT_TYPE_DEFORMABLE_FIXED"},
    {25, "CONSTRAINT_TYPE_LINEAR_SLACK"},
    {100, "BEGIN_CONSTRAINT_CHAIN_TYPES"},
    {100, "CONSTRAINT_TYPE_STIFF_SPRING_CHAIN"},
    {101, "CONSTRAINT_TYPE_BALL_SOCKET_CHAIN"},
    {102, "CONSTRAINT_TYPE_POWERED_CHAIN"},
};

static const hkInternalClassEnum hkpConstraintDataEnums[] = {
    {"ConstraintType", hkpConstraintDataConstraintTypeEnumItems, 27, 0, 0},
};

const hkClassEnum *hkpConstraintDataConstraintTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpConstraintDataEnums[0]);

static const hkInternalClassMember hkpConstraintDataClass_Members[] = {
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConstraintData, m_userData), 0},
};

namespace {
struct hkpConstraintData_DefaultStruct {
    int s_defaultOffsets[1];
};
const hkpConstraintData_DefaultStruct hkpConstraintData_Default = {
    {-2},
};
}  // namespace

const hkClass hkpConstraintDataClass(
    "hkpConstraintData",
    &hkReferencedObjectClass,
    sizeof(hkpConstraintData),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpConstraintDataEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpConstraintDataClass_Members),
    1,
    &hkpConstraintData_Default,
    0,
    0,
    0);

const hkClass &hkpConstraintData::staticClass() {
    return hkpConstraintDataClass;
}
