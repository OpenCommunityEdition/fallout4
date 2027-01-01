#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraint.h"

extern const hkClass hknpConstraintClass;
extern const hkClass hkpConstraintDataClass;
extern const hkClassEnum *hknpConstraintFlagsEnumEnum;
extern const hkClassEnum *hkpConstraintDataConstraintTypeEnum;

static const hkInternalClassEnumItem hknpConstraintFlagsEnumEnumItems[] = {
    {0, "NO_FLAGS"},
    {1, "IS_EXPORTABLE"},
    {2, "IS_IMMEDIATE"},
    {4, "IS_DISABLED"},
    {8, "IS_DESTRUCTION_INTERNAL"},
    {16, "AUTO_REMOVE_ON_DESTRUCTION_RESET"},
    {32, "AUTO_REMOVE_ON_DESTRUCTION"},
    {64, "RAISE_CONSTRAINT_FORCE_EVENTS"},
    {128, "RAISE_CONSTRAINT_FORCE_EXCEEDED_EVENTS"},
};

static const hkInternalClassEnum hknpConstraintEnums[] = {
    {"FlagsEnum", hknpConstraintFlagsEnumEnumItems, 9, 0, 0},
};

const hkClassEnum *hknpConstraintFlagsEnumEnum = reinterpret_cast<const hkClassEnum *>(&hknpConstraintEnums[0]);

static const hkInternalClassMember hknpConstraintClass_Members[] = {
    {"bodyIdA", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConstraint, m_bodyIdA), 0},
    {"bodyIdB", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConstraint, m_bodyIdB), 0},
    {"data", &hkpConstraintDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpConstraint, m_data), 0},
    {"id", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConstraint, m_id), 0},
    {"immediateId", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpConstraint, m_immediateId), 0},
    {"flags", 0, hknpConstraintFlagsEnumEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpConstraint, m_flags), 0},
    {"type", 0, hkpConstraintDataConstraintTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpConstraint, m_type), 0},
    {"atoms", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpConstraint, m_atoms), 0},
    {"sizeOfAtoms", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConstraint, m_sizeOfAtoms), 0},
    {"sizeOfSchemas", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConstraint, m_sizeOfSchemas), 0},
    {"numSolverResults", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConstraint, m_numSolverResults), 0},
    {"numSolverElemTemps", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConstraint, m_numSolverElemTemps), 0},
    {"runtimeSize", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConstraint, m_runtimeSize), 0},
    {"runtime", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpConstraint, m_runtime), 0},
    {"userData", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConstraint, m_userData), 0},
};

const hkClass hknpConstraintClass(
    "hknpConstraint",
    0,
    sizeof(hknpConstraint),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpConstraintEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hknpConstraintClass_Members),
    15,
    0,
    0,
    0,
    0);

const hkClass &hknpConstraint::staticClass() {
    return hknpConstraintClass;
}
