#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkContactPoint;
class hkpDynamicsContactMgr;
class hkpMotion;
class hkpRigidBody;
class hkpSimpleContactConstraintData;
class hkpVelocityAccumulator;
struct hkpSimpleConstraintUtilCollideParams;

class hkpSimpleCollisionResponse {
public:
    struct SolveSingleOutput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SolveSingleOutput);
        float m_impulse;
        float m_velocityKeyframedA;
        float m_velocityKeyframedB;
    };
    struct SolveSingleOutput2 {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SolveSingleOutput2);
        float m_impulse;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSimpleCollisionResponse);
    static void solveSingleContact(const hkContactPoint &, float, hkpSimpleConstraintUtilCollideParams &, hkpMotion *, hkpMotion *, hkpDynamicsContactMgr *, SolveSingleOutput &);
    static void solveSingleContact2(hkpSimpleContactConstraintData *, const hkContactPoint &, hkpSimpleConstraintUtilCollideParams &, hkpRigidBody *, hkpRigidBody *, hkpVelocityAccumulator *, hkpVelocityAccumulator *, SolveSingleOutput2 &);
};
