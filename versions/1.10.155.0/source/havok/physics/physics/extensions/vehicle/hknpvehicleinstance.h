#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h"
#include "havok/physics/physics/extensions/vehicle/aerodynamics/hknpvehicleaerodynamics.h"
#include "havok/physics/physics/extensions/vehicle/brake/hknpvehiclebrake.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        void init();
        static const hkInternalClassMember Members[0];
        hkContactPoint m_contactPoint;  // 0x0
        float m_contactFriction;  // 0x20
        hknpBodyId m_contactBodyId;  // 0x24
        unsigned int m_contactShapeKey;  // 0x28
        hkVector4f m_hardPointWs;  // 0x30
        hkVector4f m_rayEndPointWs;  // 0x40
        float m_currentSuspensionLength;  // 0x50
        hkVector4f m_suspensionDirectionWs;  // 0x60
        hkVector4f m_spinAxisChassisSpace;  // 0x70
        hkVector4f m_spinAxisWs;  // 0x80
        hkQuaternionf m_steeringOrientationChassisSpace;  // 0x90
        float m_spinVelocity;  // 0xa0
        float m_noSlipIdealSpinVelocity;  // 0xa4
        float m_spinAngle;  // 0xa8
        float m_skidEnergyDensity;  // 0xac
        float m_sideForce;  // 0xb0
        float m_forwardSlipVelocity;  // 0xb4
        float m_sideSlipVelocity;  // 0xb8
    };
    struct StepResults {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const int s_maxNumWheels;
        hkVector4f m_chassisLinearVel;  // 0x0
        hkVector4f m_chassisAngularVel;  // 0x10
        hkVector4f m_groundBodyLinearVel[2];  // 0x20
        hkVector4f m_groundBodyAngularVel[2];  // 0x40
        hknpBodyId m_groundBodyPtr[2];  // 0x60
        hkVector4f m_groundBodyImpulses[32];  // 0x70
    };
    virtual void init();
    virtual void calcCurrentPositionAndRotation(const hkTransformf &, const hknpVehicleSuspension *, int, hkVector4f &, hkQuaternionf &);
    virtual float calcRPM() const;
    virtual float calcKMPH() const;
    virtual float calcMPH() const;
    virtual void handleFixedGroundAccum(hknpBodyId, hkpVelocityAccumulator &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleInstance(hkFinishLoadedObjectFlag);
    hknpVehicleInstance(hknpBodyId, hknpWorld *);
    virtual ~hknpVehicleInstance();
    virtual hknpAction::Result applyAction(hknpWorld *, float);
    virtual void onActionAdded(hknpActionManager *);
    virtual void onActionRemoved(hknpActionManager *);
    void updateBeforeCollisionDetection();
    void stepVehicleUsingWheelCollideOutput(float, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, hknpVehicleInstance::StepResults &);
    void applyForcesFromStep(hknpVehicleInstance::StepResults &);
    unsigned char getNumWheels() const;
    const hkTransformf & getChassisTransform() const;
    const hknpMotion & getChassisMotion() const;
    hknpMotion & accessChassisMotion();
    void updateComponents(float, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, hknpVehicleAerodynamics::AerodynamicsDragOutput &, hkArray<float, hkContainerHeapAllocator> &, hkArray<float, hkContainerHeapAllocator> &);
    void simulateVehicle(float, const hknpVehicleAerodynamics::AerodynamicsDragOutput &, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, hknpVehicleInstance::StepResults &);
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
    void calcChassisVelocities(hkpVelocityAccumulator &, hknpVehicleInstance::StepResults &);
    void calcGroundBodyVelocities(float, const hkpVehicleFrictionSolverAxleParams *, hknpBodyId *, hknpVehicleInstance::StepResults &, hkVector4f *, hkVector4f *);
    void applyResultsToWheelInfo(float, hknpBodyId *, const hkpVehicleFrictionSolverParams &);
    void buildAccumulator(const hknpMotion &, const hkTransformf &, hkpVelocityAccumulator &);
public:
    static const hkInternalClassMember Members[0];
    static const unsigned char s_maxNumLocalWheels;
    hknpWorld * const m_world;  // 0x20
    hknpVehicleData * m_data;  // 0x28
    hknpVehicleDriverInput * m_driverInput;  // 0x30
    hknpVehicleSteering * m_steering;  // 0x38
    hknpVehicleEngine * m_engine;  // 0x40
    hknpVehicleTransmission * m_transmission;  // 0x48
    hknpVehicleBrake * m_brake;  // 0x50
    hknpVehicleSuspension * m_suspension;  // 0x58
    hknpVehicleAerodynamics * m_aerodynamics;  // 0x60
    hknpVehicleWheelCollide * m_wheelCollide;  // 0x68
    hknpTyremarksInfo * m_tyreMarks;  // 0x70
    hknpVehicleVelocityDamper * m_velocityDamper;  // 0x78
    hkArray<hknpVehicleInstance::WheelInfo, hkContainerHeapAllocator> m_wheelsInfo;  // 0x80
    hkpVehicleFrictionStatus m_frictionStatus;  // 0x90
    hknpVehicleDriverInputStatus * m_deviceStatus;  // 0xd8
    hkArray<hkBool, hkContainerHeapAllocator> m_isFixed;  // 0xe0
    float m_wheelsTimeSinceMaxPedalInput;  // 0xf0
    hkBool m_tryingToReverse;  // 0xf4
    float m_torque;  // 0xf8
    float m_rpm;  // 0xfc
    float m_mainSteeringAngle;  // 0x100
    float m_mainSteeringAngleAssumingNoReduction;  // 0x104
    hkArray<float, hkContainerHeapAllocator> m_wheelsSteeringAngle;  // 0x108
    hkBool m_isReversing;  // 0x118
    signed char m_currentGear;  // 0x119
    hkBool m_delayed;  // 0x11a
    float m_clutchDelayCountdown;  // 0x11c
};
