#pragma once

class hkVector4f;
class hkpConstraintInstance;
class hkpConstraintOwner;
class hkpDynamicsContactMgr;
class hkpRigidBody;

class hkpResponseModifier {
public:
    enum Flags {
        MASS_SCALING = 1,
        CENTER_OF_MASS_DISPLACEMENT,
        SURFACE_VELOCITY = 4,
        IMPULSE_SCALING = 8,
        VISCOUS_SURFACE = 16,
        ADDITIONAL_SIZE_MODIFIERS = 7,
    };
    static void setInvMassScalingForContact(hkpDynamicsContactMgr *, hkpRigidBody *, hkpConstraintOwner &, const hkVector4f &);
    static void setInvMassScalingForContact(hkpDynamicsContactMgr *, hkpRigidBody *, hkpRigidBody *, hkpConstraintOwner &, const hkVector4f &, const hkVector4f &);
    static void setCenterOfMassDisplacementForContact(hkpDynamicsContactMgr *, hkpRigidBody *, hkpRigidBody *, hkpConstraintOwner &, const hkVector4f &, const hkVector4f &);
    static void setImpulseScalingForContact(hkpDynamicsContactMgr *, hkpRigidBody *, hkpRigidBody *, hkpConstraintOwner &, float, float);
    static void setSurfaceVelocity(hkpDynamicsContactMgr *, hkpRigidBody *, hkpConstraintOwner &, const hkVector4f &);
    static void clearSurfaceVelocity(hkpDynamicsContactMgr *, hkpConstraintOwner &, hkpRigidBody *);
    static void setLowSurfaceViscosity(hkpDynamicsContactMgr *, hkpConstraintOwner &);
    static void disableConstraint(hkpConstraintInstance *, hkpConstraintOwner &);
    static void enableConstraint(hkpConstraintInstance *, hkpConstraintOwner &);
    static unsigned short getAdditionalSchemaSize(unsigned char);
    static const unsigned short tableOfAdditionalSchemaSizes[0];
};
