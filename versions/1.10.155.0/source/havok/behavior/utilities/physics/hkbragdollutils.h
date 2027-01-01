#pragma once

class hkBool;
class hkQsTransformf;
class hkReferencedObject;
class hkVector4f;
class hkaRagdollInstance;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbCharacter;
class hkbCharacterSetup;
class hkbContext;
class hkbPhysicsInterface;
class hkbRagdollController;
class hkbRagdollInterface;
class hkpConstraintData;
struct hkContainerHeapAllocator;
struct hkbRagdollControllerData;
struct hkbRagdollControllerInstanceSetup;
struct hkbRagdollControllerSetup;
template <class T, class U> class hkArray;

class hkbRagdollUtils {
public:
    static hkbRagdollInterface *warnRagdollInterface(const hkbRagdollInterface *apHkbRagdollInterface) {
        return const_cast<hkbRagdollInterface *>(apHkbRagdollInterface);
    }
    static hkbRagdollInterface * warnRagdollInterface(const hkbCharacter *);
    static hkbRagdollInterface * warnRagdollInterface(const hkbContext &);
    static hkbRagdollInterface *requireRagdollInterface(const hkbRagdollInterface *apHkbRagdollInterface) {
        return const_cast<hkbRagdollInterface *>(apHkbRagdollInterface);
    }
    static hkbRagdollInterface * requireRagdollInterface(const hkbCharacter *);
    static hkbRagdollInterface * requireRagdollInterface(const hkbContext &);
    static void requireCorrectBufferSize(hkbRagdollInterface *, int) {}
    static void addCharacterPropertyToRagdollRigidBodies(hkbCharacter *, const unsigned int, int *, int);
    static void addCharacterPropertyToRagdollRigidBodies(hkbPhysicsInterface *, hkbCharacter *, unsigned short, int *, int);
    static void scaleCharacter(hkbCharacterSetup &, hkaRagdollInstance *, hkaSkeleton *, float, float);
    static void scaleCharacter(hkbCharacterSetup &, hkbRagdollInterface *, hkaSkeleton *, float, float);
    static void setAnimationSkeletonClone(hkbCharacter *, const hkaSkeleton *);
    static void getRigidBodiesInRagdoll(hkbPhysicsInterface *, const hkbRagdollInterface *, unsigned int, hkArray<hkReferencedObject *, hkContainerHeapAllocator> &, bool);
    static void getPoseModelSpace(hkbRagdollInterface *, const hkQsTransformf &, hkQsTransformf *, int);
    static void setPoseModelSpace(hkbRagdollInterface *, const hkQsTransformf &, hkQsTransformf *, int);
    static void setPoseAndVelocitiesModelSpace(hkbPhysicsInterface *, hkbRagdollInterface *, const hkQsTransformf *, int, const hkQsTransformf &, const hkQsTransformf *, int, const hkQsTransformf &, float);
    static void getApproxCurrentPoseWorldSpace(hkbPhysicsInterface *, hkbRagdollInterface *, hkQsTransformf *, int, float);
    static void driveControllerToPose(hkbPhysicsInterface *, hkbRagdollControllerSetup &, hkbRagdollControllerInstanceSetup &, hkbRagdollControllerData &, hkBool, float *, int, float, const hkQsTransformf *, int, const hkQsTransformf &, hkbRagdollController *&);
    static void computeRagdollBoneCenterOfMassFromModelPose(int, hkbPhysicsInterface *, const hkbRagdollInterface *, const hkQsTransformf *, const hkQsTransformf &, hkVector4f &);
    static float computeRagdollCenterOfMassFromModelPose(hkbPhysicsInterface *, const hkbRagdollInterface *, const hkQsTransformf *, const hkQsTransformf &, hkVector4f &);
    static float computeRagdollSubtreeCenterOfMassFromModelPose(int, hkbPhysicsInterface *, const hkbRagdollInterface *, const hkQsTransformf *, const hkQsTransformf &, hkVector4f &);
    static void accumulateRagdollBoneCenterOfMassFromModelPose(int, hkbPhysicsInterface &, const hkbRagdollInterface &, const hkQsTransformf *, const hkQsTransformf &, hkVector4f &, float &);
    static void computeRagdollBalancedCom(hkbPhysicsInterface *, const hkbRagdollInterface *, const hkQsTransformf *, const hkQsTransformf &, int, int, float, hkVector4f &);
    static float getRagdollRigidBodySpeedSum(hkbPhysicsInterface *, const hkbRagdollInterface *);
    static void mapAnimationPoseLocalToRagdollPoseModel(const hkQsTransformf *, const hkaSkeletonMapper *, hkQsTransformf *);
    static void cloneRagdollMotors(hkaRagdollInstance *);
    static void optimizeRagdollInertia(hkaRagdollInstance *);
    static void relaxConstraintLimits(hkaRagdollInstance *);
    static void relaxConstraintLimits(hkpConstraintData *);
    static void setConeLimitStabilization(hkaRagdollInstance *, bool);
protected:
    static void getApproxCurrentPoseWorldSpaceInternal(hkbPhysicsInterface *, hkbRagdollInterface *, int, hkQsTransformf &, float);
};
