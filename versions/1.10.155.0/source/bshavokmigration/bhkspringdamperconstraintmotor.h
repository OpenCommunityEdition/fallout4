#pragma once
#include "havok/physics/constraint/motor/springdamper/hkpspringdamperconstraintmotor.h"

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiGeometry;
class NiLight;
class NiNode;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
template <class T> class NiTPrimitiveArray;

class bhkSpringDamperConstraintMotor : public hkpSpringDamperConstraintMotor {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiNode *IsNode() { return 0; }
    virtual const NiNode *IsNode() const { return 0; }
    virtual NiSwitchNode *IsSwitchNode() { return 0; }
    virtual BSFadeNode *IsFadeNode() { return 0; }
    virtual BSMultiBoundNode *IsMultiBoundNode() { return 0; }
    virtual BSGeometry *IsGeometry() { return 0; }
    virtual NiTriStrips *IsTriStrips() { return 0; }
    virtual BSTriShape *IsTriShape() { return 0; }
    virtual BSDynamicTriShape *IsDynamicTriShape() { return 0; }
    virtual BSSegmentedTriShape *IsSegmentedTriShape() { return 0; }
    virtual BSSubIndexTriShape *IsSubIndexTriShape() { return 0; }
    virtual NiGeometry *IsNiGeometry() { return 0; }
    virtual NiTriBasedGeom *IsNiTriBasedGeom() { return 0; }
    virtual NiTriShape *IsNiTriShape() { return 0; }
    virtual NiParticles *IsParticlesGeom() { return 0; }
    virtual NiParticleSystem *IsParticleSystem() { return 0; }
    virtual BSLines *IsLinesGeom() { return 0; }
    virtual NiLight *IsLight() { return 0; }
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject() { return 0; }
    virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject() { return 0; }
    virtual bhkRigidBody *IsBhkRigidBody() const { return 0; }
    virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint() { return 0; }
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject() { return 0; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    bool IsExactKindOf(const NiRTTI *) const;
    static bool IsExactKindOf(const NiRTTI *, const bhkSpringDamperConstraintMotor *);
    bool IsKindOf(const NiRTTI *) const;
    static bool IsKindOf(const NiRTTI *, const bhkSpringDamperConstraintMotor *);
    bool IsFinalKindOf(const NiRTTI *) const;
    static bool IsFinalKindOf(const NiRTTI *, const bhkSpringDamperConstraintMotor *);
    bhkSpringDamperConstraintMotor *DynamicCast(const NiRTTI *) const;
    static bhkSpringDamperConstraintMotor *DynamicCast(const NiRTTI *, const bhkSpringDamperConstraintMotor *);
    bhkSpringDamperConstraintMotor *DynamicCastFinal(const NiRTTI *) const;
    static bhkSpringDamperConstraintMotor *DynamicCastFinal(const NiRTTI *, const bhkSpringDamperConstraintMotor *);
    bhkSpringDamperConstraintMotor();
    virtual ~bhkSpringDamperConstraintMotor();
    void LoadBinary(NiStream &arStream);
    void SaveBinary(NiStream &arStream);
    static const NiRTTI ms_RTTI;
};
