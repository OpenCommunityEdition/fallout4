#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpShape;
class hknpWorld;
struct hkInternalClassMember;

struct hknpCharacterProxyCinfo : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hknpCharacterProxyCinfo);
    static const hkClass &staticClass();
    hknpCharacterProxyCinfo(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hknpCharacterProxyCinfo() :
        m_dynamicFriction(1.0f),
        m_staticFriction(0.0f),
        m_keepContactTolerance(0.1f),
        m_shape(0),
        m_userData(0),
        m_world(0),
        m_collisionFilterInfo(0),
        m_keepDistance(0.05f),
        m_contactAngleSensitivity(10.0f),
        m_userPlanes(4),
        m_maxCharacterSpeedForSolver(10.0f),
        m_characterStrength(3.40282e+38f),
        m_characterMass(0.0f),
        m_maxSlope(1.57079637f),
        m_penetrationRecoverySpeed(1.0f),
        m_maxCastIterations(10),
        m_refreshManifoldInCheckSupport(false),
        m_presenceInWorld(false) {
        m_position.setZero();
        m_orientation.setIdentity();
        m_velocity.setZero();
        m_up.set(0.0f, 1.0f, 0.0f, 0.0f);
    }
    static const hkInternalClassMember Members[];
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkVector4f m_velocity;
    float m_dynamicFriction;
    float m_staticFriction;
    float m_keepContactTolerance;
    hkVector4f m_up;
    const hknpShape *m_shape;
    unsigned __int64 m_userData;
    hknpWorld *m_world;
    unsigned int m_collisionFilterInfo;
    float m_keepDistance;
    float m_contactAngleSensitivity;
    unsigned int m_userPlanes;
    float m_maxCharacterSpeedForSolver;
    float m_characterStrength;
    float m_characterMass;
    float m_maxSlope;
    float m_penetrationRecoverySpeed;
    int m_maxCastIterations;
    hkBool m_refreshManifoldInCheckSupport;
    hkBool m_presenceInWorld;
};
