#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h"

extern const hkClass hkpVehicleFrictionDescriptionClass;
extern const hkClass hkpVehicleFrictionDescriptionAxisDescriptionClass;
extern const hkClass hkpVehicleFrictionStatusClass;
extern const hkClass hkpVehicleFrictionStatusAxisStatusClass;
extern const hkTypeInfo hkpVehicleFrictionDescriptionAxisDescriptionTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkpVehicleFrictionDescriptionTypeInfo;
extern const hkTypeInfo hkpVehicleFrictionStatusAxisStatusTypeInfo;
extern const hkTypeInfo hkpVehicleFrictionStatusTypeInfo;

static const hkInternalClassMember hkpVehicleFrictionDescription_AxisDescriptionClass_Members[] = {
    {"frictionCircleYtab", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription::AxisDescription, m_frictionCircleYtab), 0},
    {"xStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription::AxisDescription, m_xStep), 0},
    {"xStart", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription::AxisDescription, m_xStart), 0},
    {"wheelSurfaceInertia", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription::AxisDescription, m_wheelSurfaceInertia), 0},
    {"wheelSurfaceInertiaInv", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription::AxisDescription, m_wheelSurfaceInertiaInv), 0},
    {"wheelChassisMassRatio", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription::AxisDescription, m_wheelChassisMassRatio), 0},
    {"wheelRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription::AxisDescription, m_wheelRadius), 0},
    {"wheelRadiusInv", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription::AxisDescription, m_wheelRadiusInv), 0},
    {"wheelDownForceFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription::AxisDescription, m_wheelDownForceFactor), 0},
    {"wheelDownForceSumFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription::AxisDescription, m_wheelDownForceSumFactor), 0},
};

const hkClass hkpVehicleFrictionDescriptionAxisDescriptionClass(
    "hkpVehicleFrictionDescriptionAxisDescription",
    0,
    sizeof(hkpVehicleFrictionDescription::AxisDescription),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpVehicleFrictionDescription_AxisDescriptionClass_Members),
    10,
    0,
    0,
    0,
    0);

const hkClass &hkpVehicleFrictionDescription::AxisDescription::staticClass() {
    return hkpVehicleFrictionDescriptionAxisDescriptionClass;
}

static void cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription(void *p) {
    static_cast<hkpVehicleFrictionDescription::AxisDescription *>(p)->~AxisDescription();
}

const hkTypeInfo hkpVehicleFrictionDescriptionAxisDescriptionTypeInfo(
    "hkpVehicleFrictionDescriptionAxisDescription",
    "!hkpVehicleFrictionDescription::AxisDescription",
    0,
    cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription,
    0,
    sizeof(hkpVehicleFrictionDescription::AxisDescription));

static const hkInternalClassMember hkpVehicleFrictionDescriptionClass_Members[] = {
    {"wheelDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription, m_wheelDistance), 0},
    {"chassisMassInv", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription, m_chassisMassInv), 0},
    {"axleDescr", &hkpVehicleFrictionDescriptionAxisDescriptionClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkpVehicleFrictionDescription, m_axleDescr), 0},
};

const hkClass hkpVehicleFrictionDescriptionClass(
    "hkpVehicleFrictionDescription",
    &hkReferencedObjectClass,
    sizeof(hkpVehicleFrictionDescription),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpVehicleFrictionDescriptionClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkpVehicleFrictionDescription::staticClass() {
    return hkpVehicleFrictionDescriptionClass;
}

static void finishLoadedObjecthkpVehicleFrictionDescription(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpVehicleFrictionDescription(f);
}

static void cleanupLoadedObjecthkpVehicleFrictionDescription(void *p) {
    static_cast<hkpVehicleFrictionDescription *>(p)->~hkpVehicleFrictionDescription();
}

static const void *getVtablehkpVehicleFrictionDescription() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpVehicleFrictionDescription)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpVehicleFrictionDescription(f);
    return u.pointer;
}

const hkTypeInfo hkpVehicleFrictionDescriptionTypeInfo(
    "hkpVehicleFrictionDescription",
    "!hkpVehicleFrictionDescription",
    finishLoadedObjecthkpVehicleFrictionDescription,
    cleanupLoadedObjecthkpVehicleFrictionDescription,
    getVtablehkpVehicleFrictionDescription(),
    sizeof(hkpVehicleFrictionDescription));

static const hkInternalClassMember hkpVehicleFrictionStatus_AxisStatusClass_Members[] = {
    {"forward_slip_velocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionStatus::AxisStatus, m_forward_slip_velocity), 0},
    {"side_slip_velocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionStatus::AxisStatus, m_side_slip_velocity), 0},
    {"skid_energy_density", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionStatus::AxisStatus, m_skid_energy_density), 0},
    {"side_force", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionStatus::AxisStatus, m_side_force), 0},
    {"delayed_forward_impulse", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionStatus::AxisStatus, m_delayed_forward_impulse), 0},
    {"sideRhs", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionStatus::AxisStatus, m_sideRhs), 0},
    {"forwardRhs", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionStatus::AxisStatus, m_forwardRhs), 0},
    {"relativeSideForce", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionStatus::AxisStatus, m_relativeSideForce), 0},
    {"relativeForwardForce", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVehicleFrictionStatus::AxisStatus, m_relativeForwardForce), 0},
};

const hkClass hkpVehicleFrictionStatusAxisStatusClass(
    "hkpVehicleFrictionStatusAxisStatus",
    0,
    sizeof(hkpVehicleFrictionStatus::AxisStatus),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpVehicleFrictionStatus_AxisStatusClass_Members),
    9,
    0,
    0,
    0,
    0);

const hkClass &hkpVehicleFrictionStatus::AxisStatus::staticClass() {
    return hkpVehicleFrictionStatusAxisStatusClass;
}

static void finishLoadedObjecthkpVehicleFrictionStatusAxisStatus(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpVehicleFrictionStatus::AxisStatus(f);
}

static void cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus(void *p) {
    static_cast<hkpVehicleFrictionStatus::AxisStatus *>(p)->~AxisStatus();
}

const hkTypeInfo hkpVehicleFrictionStatusAxisStatusTypeInfo(
    "hkpVehicleFrictionStatusAxisStatus",
    "!hkpVehicleFrictionStatus::AxisStatus",
    finishLoadedObjecthkpVehicleFrictionStatusAxisStatus,
    cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus,
    0,
    sizeof(hkpVehicleFrictionStatus::AxisStatus));

static const hkInternalClassMember hkpVehicleFrictionStatusClass_Members[] = {
    {"axis", &hkpVehicleFrictionStatusAxisStatusClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkpVehicleFrictionStatus, m_axis), 0},
};

const hkClass hkpVehicleFrictionStatusClass(
    "hkpVehicleFrictionStatus",
    0,
    sizeof(hkpVehicleFrictionStatus),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpVehicleFrictionStatusClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpVehicleFrictionStatus::staticClass() {
    return hkpVehicleFrictionStatusClass;
}

static void finishLoadedObjecthkpVehicleFrictionStatus(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpVehicleFrictionStatus(f);
}

static void cleanupLoadedObjecthkpVehicleFrictionStatus(void *p) {
    static_cast<hkpVehicleFrictionStatus *>(p)->~hkpVehicleFrictionStatus();
}

const hkTypeInfo hkpVehicleFrictionStatusTypeInfo(
    "hkpVehicleFrictionStatus",
    "!hkpVehicleFrictionStatus",
    finishLoadedObjecthkpVehicleFrictionStatus,
    cleanupLoadedObjecthkpVehicleFrictionStatus,
    0,
    sizeof(hkpVehicleFrictionStatus));
