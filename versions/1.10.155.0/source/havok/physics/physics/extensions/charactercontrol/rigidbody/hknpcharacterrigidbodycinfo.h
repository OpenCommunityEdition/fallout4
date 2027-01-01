#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpShape;
struct hkInternalClassMember;

struct hknpCharacterRigidBodyCinfo : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hknpCharacterRigidBodyCinfo);
    static const hkClass &staticClass();
    hknpCharacterRigidBodyCinfo(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hknpCharacterRigidBodyCinfo();
    static const hkInternalClassMember Members[];
    unsigned int m_collisionFilterInfo;
    const hknpShape *m_shape;
    hknpWorld *m_world;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    float m_mass;
    float m_dynamicFriction;
    float m_staticFriction;
    float m_weldingTolerance;
    hknpBodyId m_reservedBodyId;
    hkEnum<hknpWorld::AdditionMode, unsigned char> m_additionMode;
    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> m_additionFlags;
    hkVector4f m_up;
    float m_maxSlope;
    float m_maxForce;
    float m_maxSpeedForSimplexSolver;
    float m_supportDistance;
    float m_hardSupportDistance;
};
