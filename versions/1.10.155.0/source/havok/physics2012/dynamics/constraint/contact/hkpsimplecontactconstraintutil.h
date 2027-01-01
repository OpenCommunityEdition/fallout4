#pragma once

class hkContactPoint;
class hkSimdFloat32;
class hkVector4f;
class hkpRigidBody;

class hkpSimpleContactConstraintUtil {
public:
    static hkSimdFloat32 calculateSeparatingVelocity(const hkpRigidBody *, const hkpRigidBody *, const hkVector4f &, const hkVector4f &, const hkContactPoint *);
};
