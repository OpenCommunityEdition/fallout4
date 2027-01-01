#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/extensions/actions/hknpaction.h"
#include "havok/physics/physics/extensions/vehicle/aerodynamics/hknpvehicleaerodynamics.h"
#include "havok/physics/physics/extensions/vehicle/brake/hknpvehiclebrake.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hknpActionManager;
class hknpMotion;
class hknpTyremarksInfo;
class hknpVehicleData;
class hknpVehicleDriverInputStatus;
class hknpVehicleEngine;
class hknpVehicleSteering;
class hknpVehicleSuspension;
class hknpVehicleVelocityDamper;
class hknpWorld;
class hkpVelocityAccumulator;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpVehicleFrictionSolverAxleParams;
struct hkpVehicleFrictionSolverParams;

class hknpVehicleInstance : public hknpUnaryAction {
public:
    struct WheelInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WheelInfo);
        static const hkClass &staticClass();
        void init();
        static const hkInternalClassMember Members[];
        hkContactPoint m_contactPoint;
        float m_contactFriction;
        hknpBodyId m_contactBodyId;
        unsigned int m_contactShapeKey;
        hkVector4f m_hardPointWs;
        hkVector4f m_rayEndPointWs;
        float m_currentSuspensionLength;
        hkVector4f m_suspensionDirectionWs;
        hkVector4f m_spinAxisChassisSpace;
        hkVector4f m_spinAxisWs;
        hkQuaternionf m_steeringOrientationChassisSpace;
        float m_spinVelocity;
        float m_noSlipIdealSpinVelocity;
        float m_spinAngle;
        float m_skidEnergyDensity;
        float m_sideForce;
        float m_forwardSlipVelocity;
        float m_sideSlipVelocity;
    };
    struct StepResults {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(StepResults);
        static const int s_maxNumWheels;
        hkVector4f m_chassisLinearVel;
        hkVector4f m_chassisAngularVel;
        hkVector4f m_groundBodyLinearVel[2];
        hkVector4f m_groundBodyAngularVel[2];
        hknpBodyId m_groundBodyPtr[2];
        hkVector4f m_groundBodyImpulses[32];
    };
    virtual void init();
    virtual void calcCurrentPositionAndRotation(const hkTransformf &, const hknpVehicleSuspension *, int, hkVector4f &, hkQuaternionf &);
    virtual float calcRPM() const;
    virtual float calcKMPH() const;
    virtual float calcMPH() const;
    virtual void handleFixedGroundAccum(hknpBodyId, hkpVelocityAccumulator &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleInstance);
    static const hkClass &staticClass();
    hknpVehicleInstance(hkFinishLoadedObjectFlag flag) :
        hknpUnaryAction(flag),
        m_wheelsInfo(flag),
        m_frictionStatus(flag),
        m_isFixed(flag),
        m_wheelsSteeringAngle(flag) {
    }
    hknpVehicleInstance(hknpBodyId, hknpWorld *);
    virtual ~hknpVehicleInstance();
    virtual hknpAction::Result applyAction(hknpWorld *, float);
    virtual void onActionAdded(hknpActionManager *);
    virtual void onActionRemoved(hknpActionManager *);
    void updateBeforeCollisionDetection();
    void stepVehicleUsingWheelCollideOutput(float, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, StepResults &);
    void applyForcesFromStep(StepResults &);
    unsigned char getNumWheels() const;
    const hkTransformf &getChassisTransform() const;
    const hknpMotion &getChassisMotion() const;
    hknpMotion &accessChassisMotion();
    void updateComponents(float, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, hknpVehicleAerodynamics::AerodynamicsDragOutput &, hkArray<float, hkContainerHeapAllocator> &, hkArray<float, hkContainerHeapAllocator> &);
    void simulateVehicle(float, const hknpVehicleAerodynamics::AerodynamicsDragOutput &, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, StepResults &);
protected:
    void updateWheels(float, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput *);
    void updateDriverInput(float, hknpVehicleDriverInput::FilteredDriverInputOutput &);
    void updateSteering(float, const hknpVehicleDriverInput::FilteredDriverInputOutput &);
    void updateTransmission(float, hknpVehicleTransmission::TransmissionOutput &);
    void updateEngine(float, const hknpVehicleDriverInput::FilteredDriverInputOutput &, const hknpVehicleTransmission::TransmissionOutput &);
    void updateBrake(float, const hknpVehicleDriverInput::FilteredDriverInputOutput &, hknpVehicleBrake::WheelBreakingOutput &);
    void updateSuspension(float, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, hkArray<float, hkContainerHeapAllocator> &);
    void updateAerodynamics(float, hknpVehicleAerodynamics::AerodynamicsDragOutput &);
    void prepareChassisParams(hkpVehicleFrictionSolverParams &);
    void prepareAxleParams(float, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, hknpBodyId *, hkpVehicleFrictionSolverParams &, hkpVelocityAccumulator *, hkpVelocityAccumulator *);
    void getAxleParamsFromWheel(int, float, float, float, hkpVehicleFrictionSolverAxleParams &);
    void applyAerodynamicDrag(float, const hknpVehicleAerodynamics::AerodynamicsDragOutput &, hkpVehicleFrictionSolverParams &);
    void applyVelocityDamping(float, hkpVehicleFrictionSolverParams &, const hknpVehicleVelocityDamper *);
    void applySuspensionForces(float, const hkArray<float, hkContainerHeapAllocator> &, hknpBodyId *, hkpVehicleFrictionSolverParams &, hkVector4f *);
    void applyDampingToAxleAccumulators(float, hknpBodyId *, hkpVehicleFrictionSolverParams &, hkVector4f *, hkVector4f *);
    void applyDampingToChassisAccumulator(float, hkpVelocityAccumulator &, const hknpMotion &);
    void getExtraTorqueFactor(float, hkpVelocityAccumulator &) const;
    void applyFrictionSolver(float, hkpVehicleFrictionSolverParams &);
    void calcChassisVelocities(hkpVelocityAccumulator &, StepResults &);
    void calcGroundBodyVelocities(float, const hkpVehicleFrictionSolverAxleParams *, hknpBodyId *, StepResults &, hkVector4f *, hkVector4f *);
    void applyResultsToWheelInfo(float, hknpBodyId *, const hkpVehicleFrictionSolverParams &);
    void buildAccumulator(const hknpMotion &, const hkTransformf &, hkpVelocityAccumulator &);
public:
    static const hkInternalClassMember Members[];
    static const unsigned char s_maxNumLocalWheels;
    hknpWorld *const m_world;
    hknpVehicleData *m_data;
    hknpVehicleDriverInput *m_driverInput;
    hknpVehicleSteering *m_steering;
    hknpVehicleEngine *m_engine;
    hknpVehicleTransmission *m_transmission;
    hknpVehicleBrake *m_brake;
    hknpVehicleSuspension *m_suspension;
    hknpVehicleAerodynamics *m_aerodynamics;
    hknpVehicleWheelCollide *m_wheelCollide;
    hknpTyremarksInfo *m_tyreMarks;
    hknpVehicleVelocityDamper *m_velocityDamper;
    hkArray<WheelInfo, hkContainerHeapAllocator> m_wheelsInfo;
    hkpVehicleFrictionStatus m_frictionStatus;
    hknpVehicleDriverInputStatus *m_deviceStatus;
    hkArray<hkBool, hkContainerHeapAllocator> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;
    hkBool m_tryingToReverse;
    float m_torque;
    float m_rpm;
    float m_mainSteeringAngle;
    float m_mainSteeringAngleAssumingNoReduction;
    hkArray<float, hkContainerHeapAllocator> m_wheelsSteeringAngle;
    hkBool m_isReversing;
    signed char m_currentGear;
    hkBool m_delayed;
    float m_clutchDelayCountdown;
};
