#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"

extern const hkClass hknpMotionClass;
extern const hkTypeInfo hknpMotionTypeInfo;

const hkInternalClassMember hknpMotion::Members[] = {
    {"centerOfMassAndMassFactor", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_centerOfMassAndMassFactor), 0},
    {"orientation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_orientation), 0},
    {"inverseInertia", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hknpMotion, m_inverseInertia), 0},
    {"firstAttachedBodyId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_firstAttachedBodyId), 0},
    {"solverId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpMotion, m_solverId), 0},
    {"linearVelocityCage", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 3, hkClassMember::ALIGN_16, HK_OFFSET_OF(hknpMotion, m_linearVelocityCage), 0},
    {"integrationFactor", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_integrationFactor), 0},
    {"motionPropertiesId", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_motionPropertiesId), 0},
    {"maxLinearAccelerationDistancePerStep", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_maxLinearAccelerationDistancePerStep), 0},
    {"maxRotationToPreventTunneling", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_maxRotationToPreventTunneling), 0},
    {"cellIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_cellIndex), 0},
    {"spaceSplitterWeight", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_spaceSplitterWeight), 0},
    {"linearVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_linearVelocity), 0},
    {"angularVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_angularVelocity), 0},
    {"previousStepLinearVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_previousStepLinearVelocity), 0},
    {"previousStepAngularVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotion, m_previousStepAngularVelocity), 0},
};

const hkClass hknpMotionClass(
    "hknpMotion",
    0,
    sizeof(hknpMotion),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpMotion::Members),
    16,
    0,
    0,
    0,
    2);

const hkClass &hknpMotion::staticClass() {
    return hknpMotionClass;
}

static void cleanupLoadedObjecthknpMotion(void *p) {
    static_cast<hknpMotion *>(p)->~hknpMotion();
}

const hkTypeInfo hknpMotionTypeInfo(
    "hknpMotion",
    "!hknpMotion",
    0,
    cleanupLoadedObjecthknpMotion,
    0,
    sizeof(hknpMotion));
