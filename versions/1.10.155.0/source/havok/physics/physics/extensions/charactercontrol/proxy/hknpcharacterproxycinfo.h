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
    hknpCharacterProxyCinfo(hkFinishLoadedObjectFlag);
    hknpCharacterProxyCinfo();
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
