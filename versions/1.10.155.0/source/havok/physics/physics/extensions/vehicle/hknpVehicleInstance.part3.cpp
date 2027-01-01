#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>

// @f4 0x141f97160
// hknpVehicleInstance::~hknpVehicleInstance   hknpvehicleinstance.cpp:94
namespace f4m_141f97170 {
extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hknpAction : public hkReferencedObject {
public:
    uint64_t m_userData;
};

class hknpUnaryAction : public hknpAction {
public:
    uint32_t m_bodyId;
};

class hknpWorld;
class hknpVehicleData : public hkReferencedObject {};
class hknpVehicleDriverInput : public hkReferencedObject {};
class hknpVehicleSteering : public hkReferencedObject {};
class hknpVehicleEngine : public hkReferencedObject {};
class hknpVehicleTransmission : public hkReferencedObject {};
class hknpVehicleBrake : public hkReferencedObject {};
class hknpVehicleSuspension : public hkReferencedObject {};
class hknpVehicleAerodynamics : public hkReferencedObject {};
class hknpVehicleWheelCollide : public hkReferencedObject {};
class hknpTyremarksInfo : public hkReferencedObject {};
class hknpVehicleVelocityDamper : public hkReferencedObject {};
class hknpVehicleDriverInputStatus : public hkReferencedObject {};

struct hkpVehicleFrictionStatus {
    uint8_t m_axisStatus[0x48];
};

// src: PC_PDB_2019 0x141f97170
class hknpVehicleInstance : public hknpUnaryAction {
public:
    struct WheelInfo {
        uint8_t m_data[0xc0];
    };

    virtual ~hknpVehicleInstance();

    hknpWorld* m_world;
    hknpVehicleData* m_data;
    hknpVehicleDriverInput* m_driverInput;
    hknpVehicleSteering* m_steering;
    hknpVehicleEngine* m_engine;
    hknpVehicleTransmission* m_transmission;
    hknpVehicleBrake* m_brake;
    hknpVehicleSuspension* m_suspension;
    hknpVehicleAerodynamics* m_aerodynamics;
    hknpVehicleWheelCollide* m_wheelCollide;
    hknpTyremarksInfo* m_tyreMarks;
    hknpVehicleVelocityDamper* m_velocityDamper;
    hkPodArray<WheelInfo> m_wheelsInfo;
    hkpVehicleFrictionStatus m_frictionStatus;
    hknpVehicleDriverInputStatus* m_deviceStatus;
    hkPodArray<uint8_t> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;
    uint8_t m_tryingToReverse;
    float m_torque;
    float m_rpm;
    float m_mainSteeringAngle;
    float m_mainSteeringAngleAssumingNoReduction;
    hkPodArray<float> m_wheelsSteeringAngle;
    uint8_t m_isReversing;
    char m_currentGear;
    uint8_t m_delayed;
    float m_clutchDelayCountdown;
};

// src: PC_PDB_2019 0x141f97170
hknpVehicleInstance::~hknpVehicleInstance() {
    if (m_data) {
        m_data->removeReference();
    }
    if (m_driverInput) {
        m_driverInput->removeReference();
    }
    if (m_steering) {
        m_steering->removeReference();
    }
    if (m_engine) {
        m_engine->removeReference();
    }
    if (m_transmission) {
        m_transmission->removeReference();
    }
    if (m_brake) {
        m_brake->removeReference();
    }
    if (m_suspension) {
        m_suspension->removeReference();
    }
    if (m_aerodynamics) {
        m_aerodynamics->removeReference();
    }
    if (m_wheelCollide) {
        m_wheelCollide->removeReference();
    }
    if (m_velocityDamper) {
        m_velocityDamper->removeReference();
    }
    if (m_deviceStatus) {
        m_deviceStatus->removeReference();
    }
    if (m_tyreMarks) {
        m_tyreMarks->removeReference();
    }
}
}   // namespace f4m_141f97170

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

// @f4 0x141f98d80
// hknpVehicleInstance::updateSteering   hknpvehicleinstance.cpp:279
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141f98d90 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[16*4]; }

class hknpVehicleInstance;
class hknpVehicleDriverInput {
public:
    struct FilteredDriverInputOutput {
        float m_acceleratorPedalInput;
        float m_brakePedalInput;
        float m_steeringWheelInput;
        hkBool m_handbrakeOn;
        hkBool m_tryingToReverse;
    };
};

class hknpVehicleSteering {
public:
    struct SteeringAnglesOutput {
        float m_mainSteeringAngle;
        float m_mainSteeringAngleAssumingNoReduction;
        hkInplaceArray<float, 32> m_wheelsSteeringAngle;
    };
    virtual ~hknpVehicleSteering();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void calcMainSteeringAngle(float deltaTime, const hknpVehicleInstance* vehicle,
        const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
        SteeringAnglesOutput& steeringOut);
};

class hknpVehicleInstance {
public:
    char m_base[0x38];
    hknpVehicleSteering* m_steering;
    char m_pad[0x100 - 0x40];
    float m_mainSteeringAngle;
    float m_mainSteeringAngleAssumingNoReduction;
    hkArray<float> m_wheelsSteeringAngle;
protected:
    void updateSteering(float deltaTime, const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo);
};

// src: PC_PDB_2019 0x141f98d90
void hknpVehicleInstance::updateSteering(float deltaTime, const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo)
{
    hknpVehicleSteering::SteeringAnglesOutput steeringInfo;
    steeringInfo.m_mainSteeringAngle = m_mainSteeringAngle;
    steeringInfo.m_mainSteeringAngleAssumingNoReduction = m_mainSteeringAngleAssumingNoReduction;
    int numWheels = m_wheelsSteeringAngle.getSize();
    steeringInfo.m_wheelsSteeringAngle.reserve(numWheels);
    steeringInfo.m_wheelsSteeringAngle.setSizeUnchecked(numWheels);
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); i++)
        steeringInfo.m_wheelsSteeringAngle[i] = m_wheelsSteeringAngle[i];

    m_steering->calcMainSteeringAngle(deltaTime, this, filteredDriverInputInfo, steeringInfo);

    m_mainSteeringAngle = steeringInfo.m_mainSteeringAngle;
    m_mainSteeringAngleAssumingNoReduction = steeringInfo.m_mainSteeringAngleAssumingNoReduction;
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); i++)
        m_wheelsSteeringAngle[i] = steeringInfo.m_wheelsSteeringAngle[i];
}
}   // namespace f4m_141f98d90
#pragma pop_macro("HK_MASKTOCMP_F")
