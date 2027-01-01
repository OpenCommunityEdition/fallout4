#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpShape;
struct hkInternalClassMember;

struct hknpCharacterRigidBodyCinfo : public hkReferencedObject {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpCharacterRigidBodyCinfo(hkFinishLoadedObjectFlag);
    hknpCharacterRigidBodyCinfo();
    static const hkInternalClassMember Members[0];
    unsigned int m_collisionFilterInfo;  // 0x10
    const hknpShape * m_shape;  // 0x18
    hknpWorld * m_world;  // 0x20
    hkVector4f m_position;  // 0x30
    hkQuaternionf m_orientation;  // 0x40
    float m_mass;  // 0x50
    float m_dynamicFriction;  // 0x54
    float m_staticFriction;  // 0x58
    float m_weldingTolerance;  // 0x5c
    hknpBodyId m_reservedBodyId;  // 0x60
    hkEnum<hknpWorld::AdditionMode, unsigned char> m_additionMode;  // 0x64
    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> m_additionFlags;  // 0x65
    hkVector4f m_up;  // 0x70
    float m_maxSlope;  // 0x80
    float m_maxForce;  // 0x84
    float m_maxSpeedForSimplexSolver;  // 0x88
    float m_supportDistance;  // 0x8c
    float m_hardSupportDistance;  // 0x90
};
