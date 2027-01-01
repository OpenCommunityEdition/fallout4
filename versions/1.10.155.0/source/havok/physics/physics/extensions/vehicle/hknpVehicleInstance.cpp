#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h"
#include "havok/physics/constraintsolver/vehiclefriction/hkpvehiclefrictionsolver.h"
#include "havok/physics/physics/extensions/vehicle/aerodynamics/hknpvehicleaerodynamics.h"
#include "havok/physics/physics/extensions/vehicle/brake/hknpvehiclebrake.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/engine/hknpvehicleengine.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicledata.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/steering/hknpvehiclesteering.h"
#include "havok/physics/physics/extensions/vehicle/suspension/hknpvehiclesuspension.h"
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"
#include "havok/physics/physics/extensions/vehicle/tyremarks/hknptyremarksinfo.h"
#include "havok/physics/physics/extensions/vehicle/velocitydamper/hknpvehiclevelocitydamper.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"
#include "havok/source/physics/physics/extensions/actions/hknpactionmanager.h"

void hkVehicleFrictionApplyVehicleFriction(const hkpVehicleStepInfo &, const hkpVehicleFrictionDescription &, hkpVehicleFrictionSolverParams &, hkpVehicleFrictionStatus &);

hknpVehicleInstance::~hknpVehicleInstance() {
    if (m_data)
        m_data->removeReference();
    if (m_driverInput)
        m_driverInput->removeReference();
    if (m_steering)
        m_steering->removeReference();
    if (m_engine)
        m_engine->removeReference();
    if (m_transmission)
        m_transmission->removeReference();
    if (m_brake)
        m_brake->removeReference();
    if (m_suspension)
        m_suspension->removeReference();
    if (m_aerodynamics)
        m_aerodynamics->removeReference();
    if (m_wheelCollide)
        m_wheelCollide->removeReference();
    if (m_velocityDamper)
        m_velocityDamper->removeReference();
    if (m_deviceStatus)
        m_deviceStatus->removeReference();
    if (m_tyreMarks)
        m_tyreMarks->removeReference();
}

void hknpVehicleInstance::handleFixedGroundAccum(hknpBodyId ground, hkpVelocityAccumulator &accum) {
    accum.setFixed();
}

void hknpVehicleInstance::updateDriverInput(float afValue, hknpVehicleDriverInput::FilteredDriverInputOutput &arFilteredDriverInputOutput) {
    arFilteredDriverInputOutput.m_tryingToReverse = m_tryingToReverse;
    m_driverInput->calcDriverInput(afValue, this, m_deviceStatus, arFilteredDriverInputOutput);
    m_tryingToReverse = arFilteredDriverInputOutput.m_tryingToReverse;
}

void hknpVehicleInstance::updateSteering(float deltaTime,
    const hknpVehicleDriverInput::FilteredDriverInputOutput &filteredDriverInputInfo) {
    hknpVehicleSteering::SteeringAnglesOutput steeringInfo;
    steeringInfo.m_mainSteeringAngle = m_mainSteeringAngle;
    steeringInfo.m_mainSteeringAngleAssumingNoReduction = m_mainSteeringAngleAssumingNoReduction;
    int numWheels = m_wheelsSteeringAngle.getSize();
    steeringInfo.m_wheelsSteeringAngle.reserve(numWheels);
    steeringInfo.m_wheelsSteeringAngle.setSizeUnchecked(numWheels);
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); ++i)
        steeringInfo.m_wheelsSteeringAngle[i] = m_wheelsSteeringAngle[i];
    m_steering->calcSteering(deltaTime, this, filteredDriverInputInfo, steeringInfo);
    m_mainSteeringAngle = steeringInfo.m_mainSteeringAngle;
    m_mainSteeringAngleAssumingNoReduction = steeringInfo.m_mainSteeringAngleAssumingNoReduction;
    for (int j = 0; j < m_wheelsSteeringAngle.getSize(); ++j)
        m_wheelsSteeringAngle[j] = steeringInfo.m_wheelsSteeringAngle[j];
}

void hknpVehicleInstance::updateTransmission(float afValue, hknpVehicleTransmission::TransmissionOutput &arTransmissionOutput) {
    arTransmissionOutput.m_numWheelsTramsmittedTorque = m_data->m_numWheels;
    arTransmissionOutput.m_isReversing = m_isReversing;
    arTransmissionOutput.m_currentGear = m_currentGear;
    arTransmissionOutput.m_delayed = m_delayed;
    arTransmissionOutput.m_clutchDelayCountdown = m_clutchDelayCountdown;
    m_transmission->calcTransmission(afValue, this, arTransmissionOutput);
    m_isReversing = arTransmissionOutput.m_isReversing;
    m_currentGear = arTransmissionOutput.m_currentGear;
    m_delayed = arTransmissionOutput.m_delayed;
    m_clutchDelayCountdown = arTransmissionOutput.m_clutchDelayCountdown;
}

void hknpVehicleInstance::updateEngine(float deltaTime,
    const hknpVehicleDriverInput::FilteredDriverInputOutput &filteredDriverInputInfo,
    const hknpVehicleTransmission::TransmissionOutput &transmissionInfo) {
    hknpVehicleEngine::EngineOutput engineInfo;
    engineInfo.m_rpm = m_rpm;
    engineInfo.m_torque = m_torque;
    m_engine->calcEngineInfo(deltaTime, this, filteredDriverInputInfo, transmissionInfo, engineInfo);
    m_rpm = engineInfo.m_rpm;
    m_torque = engineInfo.m_torque;
}

void hknpVehicleInstance::updateSuspension(float afValue,
                                           const hknpVehicleWheelCollide::CollisionDetectionWheelOutput *apCollisionDetectionWheelOutput,
                                           hkArray<float, hkContainerHeapAllocator> &arArray) {
    m_suspension->calcSuspension(afValue, this, apCollisionDetectionWheelOutput, &arArray[0]);
}

void hknpVehicleInstance::updateAerodynamics(float afValue, hknpVehicleAerodynamics::AerodynamicsDragOutput &arAerodynamicsDragOutput) {
    m_aerodynamics->calcAerodynamics(afValue, this, arAerodynamicsDragOutput);
}

void hknpVehicleInstance::applyFrictionSolver(float deltaTime, hkpVehicleFrictionSolverParams &frictionParams) {
    hkpVehicleStepInfo vehStepInfo;
    vehStepInfo.m_deltaTime = deltaTime;
    vehStepInfo.m_invDeltaTime = 1.0f / deltaTime;
    hkVehicleFrictionApplyVehicleFriction(vehStepInfo, m_data->m_frictionDescription, frictionParams, m_frictionStatus);
}

void hknpVehicleInstance::calcChassisVelocities(hkpVelocityAccumulator &chassisAccum, hknpVehicleInstance::StepResults &stepResults) {
    const hknpBody &chassisBody = m_world->getBody(m_bodyId);
    const hknpMotion &chassisMotion = m_world->getMotion(chassisBody.m_motionId);
    hkQuaternionf chassisOrientation = chassisMotion.m_orientation;
    stepResults.m_chassisLinearVel = chassisAccum.m_linearVel;
    stepResults.m_chassisAngularVel._setRotatedDir(chassisOrientation, chassisAccum.m_angularVel);
}

float hknpVehicleInstance::calcRPM() const {
    return m_rpm;
}

void hknpVehicleInstance::onActionAdded(hknpActionManager *apHknpActionManager) {
    m_wheelCollide->addToWorld(apHknpActionManager->getWorld());
}

void hknpVehicleInstance::onActionRemoved(hknpActionManager *apHknpActionManager) {
    m_wheelCollide->removeFromWorld();
}
