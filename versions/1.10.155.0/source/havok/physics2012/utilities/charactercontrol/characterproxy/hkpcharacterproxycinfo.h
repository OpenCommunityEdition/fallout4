#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/utilities/charactercontrol/hkpcharactercontrollercinfo.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpShapePhantom;
struct hkInternalClassMember;

class hkpCharacterProxyCinfo : public hkpCharacterControllerCinfo {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterProxyCinfo);
    static const hkClass &staticClass();
    hkpCharacterProxyCinfo(hkFinishLoadedObjectFlag);
    hkpCharacterProxyCinfo();
    static const hkInternalClassMember Members[];
    hkVector4f m_position;
    hkVector4f m_velocity;
    float m_dynamicFriction;
    float m_staticFriction;
    float m_keepContactTolerance;
    hkVector4f m_up;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    hkpShapePhantom *m_shapePhantom;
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
};
