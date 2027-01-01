#pragma once
#include "havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h"

class hkSimdFloat32;
class hkcdShape;
class hkpConstraintInstance;
class hkpRigidBody;
class hkpRigidBodyCinfo;
class hkpShape;
struct hkMassProperties;

class hkpInertiaTensorComputer : public hkInertiaTensorComputer {
public:
    static void computeShapeVolumeMassProperties(const hkcdShape *, float, hkMassProperties &);
    static void setShapeVolumeMassProperties(const hkpShape *, float, hkpRigidBodyCinfo &);
    static void setMassProperties(const hkMassProperties &, hkpRigidBodyCinfo &);
    static void setAndScaleToDensity(const hkMassProperties &, const hkSimdFloat32 &, hkpRigidBodyCinfo &);
    static void setAndScaleToMass(const hkMassProperties &, const hkSimdFloat32 &, hkpRigidBodyCinfo &);
    static void clipInertia(float, hkpRigidBodyCinfo &);
    static void optimizeInertiasOfConstraintTree(hkpConstraintInstance *const *, int, hkpRigidBody *, float);
};
