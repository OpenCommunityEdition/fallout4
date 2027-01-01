#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/physics/motionstate/hkmotionstate.h"

extern const hkClass hkMotionStateClass;
extern const hkClass hkUFloat8Class;
extern const hkTypeInfo hkMotionStateTypeInfo;

const hkInternalClassMember hkMotionState::Members[] = {
    {"transform", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMotionState, m_transform), 0},
    {"sweptTransform", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 5, 0, HK_OFFSET_OF(hkMotionState, m_sweptTransform), 0},
    {"deltaAngle", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMotionState, m_deltaAngle), 0},
    {"objectRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMotionState, m_objectRadius), 0},
    {"linearDamping", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMotionState, m_linearDamping), 0},
    {"angularDamping", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMotionState, m_angularDamping), 0},
    {"timeFactor", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMotionState, m_timeFactor), 0},
    {"maxLinearVelocity", &hkUFloat8Class, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMotionState, m_maxLinearVelocity), 0},
    {"maxAngularVelocity", &hkUFloat8Class, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMotionState, m_maxAngularVelocity), 0},
    {"deactivationClass", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMotionState, m_deactivationClass), 0},
};

const hkClass hkMotionStateClass(
    "hkMotionState",
    0,
    sizeof(hkMotionState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMotionState::Members),
    10,
    0,
    0,
    0,
    3);

const hkClass &hkMotionState::staticClass() {
    return hkMotionStateClass;
}

static void cleanupLoadedObjecthkMotionState(void *p) {
    static_cast<hkMotionState *>(p)->~hkMotionState();
}

const hkTypeInfo hkMotionStateTypeInfo(
    "hkMotionState",
    "!hkMotionState",
    0,
    cleanupLoadedObjecthkMotionState,
    0,
    sizeof(hkMotionState));
