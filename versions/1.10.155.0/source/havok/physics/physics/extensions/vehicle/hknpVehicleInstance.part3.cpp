#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>

// @f4 0x141f97d90
// hknpVehicleInstance::stepVehicleUsingWheelCollideOutput   hknpvehicleinstance.cpp:1013
namespace f4m_141f97da0 {
struct hknpVehicleData
{
	char m_previousFields[0x20];
	signed char m_numWheels;
};

struct hknpVehicleWheelCollide
{
	struct CollisionDetectionWheelOutput;
};

struct hknpVehicleAerodynamics
{
	struct AerodynamicsDragOutput
	{
		char m_storage[0x20];
	};
};

struct hknpVehicleInstance
{
	struct StepResults;
	char m_previousFields[0x28];
	hknpVehicleData* m_data;

	void stepVehicleUsingWheelCollideOutput(
		float deltaTime,
		const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo,
		StepResults& vehicleResults);
};

struct MonitorStream
{
	char* m_start;
	char* m_end;
	char* m_capacity;
	char* m_capacityMinus16;
};

struct MonitorStreamCommand
{
	const char* m_command;
	unsigned m_timestamp;
	unsigned m_padding;
};

extern const char DAT_142c630d0[];
extern const char DAT_142ea9a58[];
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
extern unsigned hkMonitorStream_m_instance;

extern "C" void hknpVehicleInstance_updateComponents(
	hknpVehicleInstance* vehicle,
	float deltaTime,
	const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo,
	hknpVehicleAerodynamics::AerodynamicsDragOutput* aerodynamicsDragInfo,
	hkInplaceArray<float, 16, hkContainerHeapAllocator>* suspensionForceAtWheel,
	hkInplaceArray<float, 16, hkContainerHeapAllocator>* totalLinearForceAtWheel);
extern "C" void hknpVehicleInstance_simulateVehicle(
	hknpVehicleInstance* vehicle,
	float deltaTime,
	hknpVehicleAerodynamics::AerodynamicsDragOutput* aerodynamicsDragInfo,
	hkInplaceArray<float, 16, hkContainerHeapAllocator>* suspensionForceAtWheel,
	hkInplaceArray<float, 16, hkContainerHeapAllocator>* totalLinearForceAtWheel,
	hknpVehicleInstance::StepResults* vehicleResults);

void hknpVehicleInstance::stepVehicleUsingWheelCollideOutput(
	float deltaTime,
	const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo,
	StepResults& vehicleResults) // src: PC_PDB_2019 0x141f97da0
{
	MonitorStream* monitor = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	char* streamEnd = monitor->m_end;
	if (streamEnd < monitor->m_capacityMinus16)
	{
		MonitorStreamCommand* command = reinterpret_cast<MonitorStreamCommand*>(streamEnd);
		command->m_command = DAT_142ea9a58;
		unsigned __int64 timestamp = __rdtsc();
		char* nextEnd = streamEnd + sizeof(MonitorStreamCommand);
		*reinterpret_cast<unsigned*>(nextEnd - 8) = static_cast<unsigned>(timestamp);
		monitor->m_end = nextEnd;
	}

	hkInplaceArray<float, 16, hkContainerHeapAllocator> suspensionForceAtWheel(this->m_data->m_numWheels);
	hkInplaceArray<float, 16, hkContainerHeapAllocator> totalLinearForceAtWheel(this->m_data->m_numWheels);
	hknpVehicleAerodynamics::AerodynamicsDragOutput aerodynamicsDragInfo;
	hknpVehicleInstance_updateComponents(
		this,
		deltaTime,
		cdInfo,
		&aerodynamicsDragInfo,
		&suspensionForceAtWheel,
		&totalLinearForceAtWheel);
	hknpVehicleInstance_simulateVehicle(
		this,
		deltaTime,
		&aerodynamicsDragInfo,
		&suspensionForceAtWheel,
		&totalLinearForceAtWheel,
		&vehicleResults);

	monitor = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	streamEnd = monitor->m_end;
	if (streamEnd < monitor->m_capacityMinus16)
	{
		MonitorStreamCommand* command = reinterpret_cast<MonitorStreamCommand*>(streamEnd);
		command->m_command = DAT_142c630d0;
		unsigned __int64 timestamp = __rdtsc();
		char* nextEnd = streamEnd + sizeof(MonitorStreamCommand);
		*reinterpret_cast<unsigned*>(nextEnd - 8) = static_cast<unsigned>(timestamp);
		monitor->m_end = nextEnd;
	}
}
}   // namespace f4m_141f97da0

// @f4 0x141f98570
// hknpVehicleInstance::updateComponents   hknpvehicleinstance.cpp:755
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f98580 {
#define g_vectorfConstants g_vectorfConstants_f

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

struct hknpVehicleWheelCollide { struct CollisionDetectionWheelOutput; };
struct hknpVehicleAerodynamics { struct AerodynamicsDragOutput; };
struct hknpVehicleDriverInput {
    struct FilteredDriverInputOutput { float acceleration, brake, steering; bool handbrake, reverse; };
};
struct hknpVehicleTransmission {
    struct TransmissionOutput { float transmissionRPM, mainTransmittedTorque; float* m_wheelsTransmittedTorque;
        signed char wheelCount; bool reversing; signed char gear; bool delayed; float clutchDelay; };
};
struct hknpVehicleBrake {
    struct WheelBreakingOutput {
        hkInplaceArray<float, 32> m_brakingTorque;
        hkInplaceArray<hkBool, 32> m_isFixed;
        float wheelsTimeSinceMaxPedalInput;
    };
};
struct hknpVehicleData {
    struct WheelComponentParams { float m_radius, m_mass, m_width, m_friction, m_viscosityFriction, m_maxFriction, m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration; char m_axle; };
    char vehicleHeader[0x20];
    signed char m_numWheels;
    char axleData[0x6f];
    hkArray<WheelComponentParams> m_wheelParams;
};
class hknpVehicleInstance {
    char vehicleComponents[0x28];
    hknpVehicleData* m_data;
    typedef hknpVehicleWheelCollide::CollisionDetectionWheelOutput Collision;
    typedef hknpVehicleDriverInput::FilteredDriverInputOutput Driver;
    typedef hknpVehicleTransmission::TransmissionOutput Transmission;
    typedef hknpVehicleBrake::WheelBreakingOutput Brakes;
    typedef hknpVehicleAerodynamics::AerodynamicsDragOutput Aerodynamics;
protected:
    void updateWheels(float, const Collision*);
    void updateDriverInput(float, Driver&);
    void updateSteering(float, const Driver&);
    void updateTransmission(float, Transmission&);
    void updateEngine(float, const Driver&, const Transmission&);
    void updateBrake(float, const Driver&, Brakes&);
    void updateSuspension(float, const Collision*, hkArray<float>&);
    void updateAerodynamics(float, Aerodynamics&);
public:
    void updateComponents(float, const Collision*, Aerodynamics&, hkArray<float>&, hkArray<float>&);
};

// src: PC_PDB_2019 0x141f98580
void hknpVehicleInstance::updateComponents(float deltaTime, const Collision* cdInfo, Aerodynamics& aerodynamicsDragInfo,
                                            hkArray<float>& suspensionForceAtWheel, hkArray<float>& totalLinearForceAtWheel) {
    hkMonitorStream::getInstance().timer("TtUpdateComponents");
    Driver filteredDriverInputInfo;
    Transmission transmissionInfo;
    Brakes wheelBreakingInfo;
    transmissionInfo.m_wheelsTransmittedTorque = hkAllocateStack<float>(m_data->m_numWheels);
    updateWheels(deltaTime, cdInfo);
    updateDriverInput(deltaTime, filteredDriverInputInfo);
    updateSteering(deltaTime, filteredDriverInputInfo);
    updateTransmission(deltaTime, transmissionInfo);
    updateEngine(deltaTime, filteredDriverInputInfo, transmissionInfo);
    updateBrake(deltaTime, filteredDriverInputInfo, wheelBreakingInfo);
    updateSuspension(deltaTime, cdInfo, suspensionForceAtWheel);
    updateAerodynamics(deltaTime, aerodynamicsDragInfo);
    const hkArray<hknpVehicleData::WheelComponentParams>& wheels=m_data->m_wheelParams;
    for (int i=0; i<m_data->m_numWheels; ++i)
        totalLinearForceAtWheel[i] = (transmissionInfo.m_wheelsTransmittedTorque[i] + wheelBreakingInfo.m_brakingTorque[i]) / wheels[i].m_radius;
    hkDeallocateStack(transmissionInfo.m_wheelsTransmittedTorque, m_data->m_numWheels);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_141f98580
#pragma pop_macro("g_vectorfConstants")
