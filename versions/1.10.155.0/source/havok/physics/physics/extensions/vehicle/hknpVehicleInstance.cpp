#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkAabb16.h"
#include <windows.h>
#include <cstdint>

// @f4 0x141f96f70
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_141f96f80 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141f96f80

// @f4 0x141f96f90
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_141f96fa0 {
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

__m128 hkMath_quadReciprocalSquareRoot(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(hkMath_hkSse_floatThree, he);
    __m128 scaledE = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    return _mm_mul_ps(ree, scaledE);
}
}   // namespace f4m_141f96fa0

// @f4 0x141f96fc0
// hkMath::quadFabs   hkssemathfuncs.inl:691
namespace f4m_141f96fd0 {
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 hkMath_quadFabs(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}
}   // namespace f4m_141f96fd0

// @f4 0x141f96fe0
// hknpVehicleInstance::WheelInfo::init   hknpvehicleinstance.cpp:63
namespace f4m_141f96ff0 {
// src: PC_PDB_2019 0x141f96ff0 (declaration types; members are read and written at byte offsets)

extern __m128 DAT_142c68f30;
extern __m128 DAT_143828470;
extern __m128 DAT_143828630;
extern __m128 DAT_143828650;

void hknpVehicleInstance_WheelInfo_init(uint8_t* self)
{
    __m128 t0;
    __m128 t1;
    t0 = DAT_143828630;
    *(__m128*)(self) = DAT_143828470;
    *(__m128*)(self + 0x10) = t0;
    ((uint64_t*)(self + 0x1c))[0] = (uint64_t)0x3f800000;
    ((uint32_t*)(self + 0x24))[0] = 0x7fffffff;
    *(uint32_t*)(self + 0x28) = 0xffffffffu;
    *(uint32_t*)(self + 0x50) = 0;
    *(__m128*)(self + 0x30) = _mm_setzero_ps();
    *(__m128*)(self + 0x40) = _mm_setzero_ps();
    *(__m128*)(self + 0x60) = _mm_setzero_ps();
    *(__m128*)(self + 0x80) = _mm_setzero_ps();
    *(__m128*)(self + 0x70) = DAT_142c68f30;
    t1 = DAT_143828650;
    *(uint64_t*)(self + 0xa0) = (uint64_t)0;
    *(uint64_t*)(self + 0xa8) = (uint64_t)0;
    *(uint64_t*)(self + 0xb0) = (uint64_t)0;
    *(uint32_t*)(self + 0xb8) = 0;
    *(__m128*)(self + 0x90) = t1;
}
}   // namespace f4m_141f96ff0

// @f4 0x141f97070
// hknpVehicleInstance::hknpVehicleInstance   hknpvehicleinstance.cpp:47
namespace f4m_141f97080 {
struct hknpBodyId {
    uint32_t m_value;
};

class hknpWorld;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;

    hkReferencedObject() : m_memSizeAndFlags(1), m_referenceCount(0xffff) {}
};

class hknpAction : public hkReferencedObject {
public:
    uint64_t m_userData;

    explicit hknpAction(uint64_t userData = 0) : m_userData(userData) {}
};

class hknpUnaryAction : public hknpAction {
public:
    hknpBodyId m_bodyId;

    explicit hknpUnaryAction(hknpBodyId bodyId, uint64_t userData = 0)
        : hknpAction(userData), m_bodyId(bodyId) {}
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u)) {}
};

struct hkpVehicleFrictionStatus {
    uint64_t m_data[9];

    hkpVehicleFrictionStatus() {
        m_data[0] = 0;
        m_data[1] = 0;
        m_data[2] = 0;
        m_data[3] = 0;
        m_data[4] = 0;
        m_data[5] = 0;
        m_data[6] = 0;
        m_data[7] = 0;
        m_data[8] = 0;
    }
};

class hknpVehicleInstance : public hknpUnaryAction {
public:
    hknpVehicleInstance(hknpBodyId chassis, hknpWorld* world);

    hknpWorld* m_world;
    void* m_data;
    void* m_driverInput;
    void* m_steering;
    void* m_engine;
    void* m_transmission;
    void* m_brake;
    void* m_suspension;
    void* m_aerodynamics;
    void* m_wheelCollide;
    void* m_tyreMarks;
    void* m_velocityDamper;
    hkArray<uint8_t> m_wheelsInfo;
    hkpVehicleFrictionStatus m_frictionStatus;
    void* m_deviceStatus;
    hkArray<uint8_t> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;
    uint8_t m_tryingToReverse;
    float m_torque;
    float m_rpm;
    float m_mainSteeringAngle;
    float m_mainSteeringAngleAssumingNoReduction;
    hkArray<float> m_wheelsSteeringAngle;
    uint8_t m_isReversing;
    char m_currentGear;
    uint8_t m_delayed;
    float m_clutchDelayCountdown;
};

// src: PC_PDB_2019 0x141f97080
hknpVehicleInstance::hknpVehicleInstance(hknpBodyId chassis, hknpWorld* world)
    : hknpUnaryAction(chassis), m_world(world)
{
    m_data = nullptr;
    m_driverInput = nullptr;
    m_steering = nullptr;
    m_engine = nullptr;
    m_transmission = nullptr;
    m_brake = nullptr;
    m_suspension = nullptr;
    m_aerodynamics = nullptr;
    m_wheelCollide = nullptr;
    m_tyreMarks = nullptr;
    m_velocityDamper = nullptr;
    m_deviceStatus = nullptr;
}
}   // namespace f4m_141f97080

// @f4 0x141f97570
// hknpVehicleInstance::init   hknpvehicleinstance.cpp:113
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f97580 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f

struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
};
struct hknpMotion {
  void getPointVelocity(const hkVector4f &, hkVector4f &) const;
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  unsigned m_solverId;
  hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
  hkUint16 m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
struct hknpMaterialLibrary;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireWriteAccess();
  void releaseWriteAccess();
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
template <> struct hknpThreadSafetyCheck::Accessor<1> {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
  ~Accessor() { m_owner.releaseWriteAccess(); }
};
struct hknpBodyManager {
  void *m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char m_state[168];
  const hknpBody &getBody(hknpBodyId id) const {
    return m_bodies[int(id.value())];
  }
};
struct hknpMotionManager {
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  const hknpMotion &getMotion(hknpMotionId id) const {
    return m_motions[int(id.value())];
  }
};
struct hknpWorld {
  char m_referenceObject[16];
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char m_simulationState[1240];
  hknpMaterialLibrary *m_materialLibrary;
  char m_worldSettings[192];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.getBody(id);
    return body;
  }
  hknpMotion &accessMotion(hknpMotionId id) {
    hknpThreadSafetyCheck::Accessor<1> write(m_threadSafetyCheck);
    hknpMotion &motion = m_motionManager.m_motions[int(id.value())];
    return motion;
  }

};

struct hknpVehicleSuspension;
struct hknpVehicleData : hkReferencedObject {
  struct WheelComponentParams {
    float m_radius, m_mass, m_width, m_friction, m_viscosityFriction,
        m_maxFriction;
    float m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
    char m_axle;
  };
  hkVector4f m_gravity;
  char m_numWheels;
  hkRotationf m_chassisOrientation;
  float m_torqueRollFactor, m_torquePitchFactor, m_torqueYawFactor,
      m_extraTorqueFactor;
  float m_maxVelocityForPositionalFriction, m_chassisUnitInertiaYaw,
      m_chassisUnitInertiaRoll;
  float m_chassisUnitInertiaPitch, m_frictionEqualizer,
      m_normalClippingAngleCos, m_maxFrictionSolverMassRatio;
  hkArray<WheelComponentParams> m_wheelParams;
  hkArray<signed char> m_numWheelsPerAxle;
  char m_frictionDescription[0xf0];
  bool m_alreadyInitialised;
  virtual void init(const void *suspensionWheelParams, const hknpBody &, hknpMotion &);
};
struct hkContactPoint {
  hkVector4f m_position, m_separatingNormal;
};

struct hknpVehicleSuspension : hkReferencedObject {
  struct SuspensionWheelParameters {
    hkVector4f m_hardpointChassisSpace, m_directionChassisSpace;
    float m_length;
  };
  hkArray<SuspensionWheelParameters> m_wheelParams;
};
class hknpAction : public hkReferencedObject {
  hkUlong m_userData;
};
class hknpUnaryAction : public hknpAction {
public:
  hknpBodyId m_bodyId;
};
class hknpVehicleInstance;
class hknpVehicleWheelCollide : public hkReferencedObject {
public:
  bool m_alreadyUsed;
  virtual void init(const hknpVehicleInstance *);
};
class hknpVehicleInstance : public hknpUnaryAction {
public:
  struct WheelInfo {
    void init();
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    unsigned m_contactBodyId, m_contactShapeKey;
    hkVector4f m_hardPointWs, m_rayEndPointWs;
    float m_currentSuspensionLength;
    hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
    hkQuaternionf m_steeringOrientationChassisSpace;
    float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle,
        m_skidEnergyDensity;
    float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
  };

  hknpWorld *m_world;
  hknpVehicleData *m_data;
  void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
  hknpVehicleSuspension *m_suspension;
  void *m_aerodynamics;
  hknpVehicleWheelCollide *m_wheelCollide;
  void *m_tyreMarks, *m_velocityDamper;
  hkArray<WheelInfo> m_wheelsInfo;
  float m_frictionStatus[18];
  void *m_deviceStatus;
  hkArray<hkBool> m_isFixed;
  float m_wheelsTimeSinceMaxPedalInput;
  hkBool m_tryingToReverse;
  float m_torque, m_rpm, m_mainSteeringAngle, m_mainSteeringAngleAssumingNoReduction;
  hkArray<float> m_wheelsSteeringAngle;
  hkBool m_isReversing;
  hkInt8 m_currentGear;
  hkBool m_delayed;
  float m_clutchDelayCountdown;
  virtual void init();
};


void hknpVehicleInstance::init() {
    const hknpBody &body = m_world->getBody(m_bodyId);
    hknpMotion &motion = m_world->accessMotion(body.m_motionId);
    if (!m_data->m_alreadyInitialised)
        m_data->init(&m_suspension->m_wheelParams, m_world->getBody(m_bodyId), motion);

    hkVector4f yaw, roll, pitch;
    yaw.setAbs(m_data->m_chassisOrientation.getColumn<0>());
    roll.setAbs(m_data->m_chassisOrientation.getColumn<1>());
    pitch.setAbs(m_data->m_chassisOrientation.getColumn<2>());
    hkSimdFloat32 y, r, p;
    y.setFromFloat(m_data->m_chassisUnitInertiaYaw);
    r.setFromFloat(m_data->m_chassisUnitInertiaRoll);
    p.setFromFloat(m_data->m_chassisUnitInertiaPitch);
    hkVector4f inverse;
    inverse.load<4, HK_IO_BYTE_ALIGNED>(motion.m_inverseInertia);
    hkSimdFloat32 mass;
    mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
    yaw.mul(y); roll.mul(r); pitch.mul(p);
    yaw.add(roll); yaw.add(pitch); yaw.mul(mass);
    motion.m_inverseInertia[0].set<false>(1.0f / yaw(0));
    motion.m_inverseInertia[1].set<false>(1.0f / yaw(1));
    motion.m_inverseInertia[2].set<false>(1.0f / yaw(2));
    inverse.load<4, HK_IO_BYTE_ALIGNED>(motion.m_inverseInertia);
    mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
    motion.m_inverseInertia[3].set<false>(1.0f / mass.getReal());
    m_wheelsInfo.setSize(m_data->m_numWheels);
    for (int i = 0; i < m_wheelsInfo.getSize(); ++i) m_wheelsInfo[i].init();
    m_isFixed.setSize(m_data->m_numWheels);
    for (int i = 0; i < m_isFixed.getSize(); ++i) m_isFixed[i] = false;
    m_wheelsTimeSinceMaxPedalInput = 0.f;
    m_mainSteeringAngle = m_mainSteeringAngleAssumingNoReduction = 0.f;
    m_wheelsSteeringAngle.setSize(m_data->m_numWheels);
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); ++i) m_wheelsSteeringAngle[i] = 0.f;
    m_torque = m_rpm = 0.f;
    m_isReversing = false;
    m_currentGear = 0;
    m_delayed = false;
    m_clutchDelayCountdown = 0.f;
    m_wheelCollide->init(this);
    m_wheelCollide->m_alreadyUsed = true;
}
}   // namespace f4m_141f97580
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f97b60
// hknpVehicleInstance::onActionAdded   hknpvehicleinstance.cpp:1112
namespace f4m_141f97b70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hknpVehicleWheelCollide
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(uint64_t value);
};

struct hknpVehicleInstance
{
    uint8_t unknown000[0x68];
    hknpVehicleWheelCollide* m_wheelCollide;
};

struct hknpActionManager
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void hknpVehicleInstance_onActionAdded(hknpVehicleInstance* object, hknpActionManager* manager)
{
    hknpVehicleWheelCollide* collide = object->m_wheelCollide;
    uint64_t value = manager->unknown010;
    collide->unknown038(value);
}
}   // namespace f4m_141f97b70

// @f4 0x141f97b80
// hknpVehicleInstance::onActionRemoved   hknpvehicleinstance.cpp:1117
namespace f4m_141f97b90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x68];
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
};


void hknpVehicleInstance_onActionRemoved(Object* apArg1)
{
    apArg1->m68->vf8();
}
}   // namespace f4m_141f97b90

// @f4 0x141f97ba0
// hknpVehicleInstance::updateBeforeCollisionDetection   hknpvehicleinstance.cpp:194
namespace f4m_141f97bb0 {
// src: Havok 2014.1.0 SDK, hkMonitorStream.h (timer command and stream accessors)

class hkMonitorStream
{
public:
	struct TimerCommand
	{
		const char* m_commandAndMonitor;
		unsigned int m_time0;
		unsigned int m_time1;
		__forceinline void setTime();
	};

	static hkMonitorStream& getInstance()
	{
		extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
		return *hkMonitorStream__m_instance.getData();
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	char* m_start;
	char* m_end;
	char* m_capacity;
	char* m_capacityMinus16;
	unsigned char m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK (the timer command's setTime)
__forceinline void hkMonitorStream::TimerCommand::setTime()
{
	m_time0 = (unsigned int)__rdtsc();
}

// src: PDB 1.10.155 (the discriminant type name of the body id handle)
struct hknpBodyIdBaseDiscriminant {};

// src: PDB 1.10.155 (the handle base)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (the state, the enabled flag, the two access methods and the size, 0x38)
class hknpThreadSafetyCheck
{
public:
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	// src: Havok 2014.1.0 SDK (the scoped accessor and its reference member; access 0 is the read access)
	template <int ACCESS>
	struct Accessor
	{
		Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
		~Accessor() { m_owner.releaseReadAccess(); }
		hknpThreadSafetyCheck& m_owner;
	};
	State m_state;
	unsigned char unknown004[4];
	unsigned char unknown008[0x28];
	hkBool m_enabled;
	unsigned char unknown031[7];
};

// src: PDB 1.10.155 (the transform member and the size, 0x90)
class hknpBody
{
public:
	hkTransformf m_transform;
	unsigned char unknown040[0x50];
};

// src: PDB 1.10.155 (the body array and the getter, the size, 0xc8)
class hknpBodyManager
{
public:
	unsigned char unknown000[0x10];
	hkArrayBase<hknpBody> m_bodies;
	unsigned char unknown020[0xc8 - 0x20];

	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		return m_bodies[(int)bodyId.valueUnchecked()];
	}
};

// src: PDB 1.10.155 (the body manager at 0x10, the thread-safety check at 0x690, getBody)
class hknpWorld
{
public:
	unsigned char unknown000[0x10];
	hknpBodyManager m_bodyManager;
	unsigned char unknown0d8[0x690 - 0xd8];
	mutable hknpThreadSafetyCheck m_threadSafetyCheck;

	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_bodyManager.getBody(bodyId);
	}
};

// src: PDB 1.10.155 (the wheel count, the wheel parameter array and the wheel parameter struct)
class hknpVehicleData
{
public:
	struct WheelComponentParams
	{
		float m_radius;
		unsigned char unknown004[0x24];
	};
	unsigned char unknown000[0x20];
	signed char m_numWheels;
	unsigned char unknown021[0x90 - 0x21];
	hkArrayBase<WheelComponentParams> m_wheelParams;
	unsigned char unknown0a0[0x1b0 - 0xa0];
};

// src: PDB 1.10.155 (the wheel parameter array and the wheel parameter struct)
class hknpVehicleSuspension
{
public:
	struct SuspensionWheelParameters
	{
		hkVector4f m_hardpointChassisSpace;
		hkVector4f m_directionChassisSpace;
		float m_length;
		unsigned char unknown024[12];
	};
	unsigned char unknown000[0x10];
	hkArrayBase<SuspensionWheelParameters> m_wheelParams;
};

// src: PDB 1.10.155 (the base, the members, the virtual slots up to updateBeforeCollisionDetection)
class hknpVehicleWheelCollide : public hkReferencedObject
{
public:
	struct CollisionDetectionWheelOutput;
	virtual void init(const class hknpVehicleInstance*);
	virtual void collideWheels(float, const class hknpVehicleInstance*, CollisionDetectionWheelOutput*, hknpWorld*);
	virtual void updateBeforeCollisionDetection(const class hknpVehicleInstance*) = 0;
	unsigned char m_alreadyUsed;
	unsigned char m_type;
	unsigned char unknown012[2];
	unsigned int m_wheelCollisionFilterInfo;
};

class hknpVehicleDriverInput;
class hknpVehicleSteering;
class hknpVehicleEngine;
class hknpVehicleTransmission;
class hknpVehicleBrake;
class hknpVehicleAerodynamics;
class hknpTyremarksInfo;
class hknpVehicleVelocityDamper;

// src: PDB 1.10.155 (the body id at 0x18 and the size, 0x20)
class hknpUnaryAction
{
	unsigned char unknown000[0x18];
public:
	hknpBodyId m_bodyId;
	unsigned char unknown01c[4];
};

// src: PDB 1.10.155 (the base, the members up to the wheel info array, the nested wheel info and the size, 0x120)
class hknpVehicleInstance : public hknpUnaryAction
{
public:
	struct WheelInfo
	{
		unsigned char unknown000[0x30];
		hkVector4f m_hardPointWs;
		hkVector4f m_rayEndPointWs;
		unsigned char unknown050[16];
		hkVector4f m_suspensionDirectionWs;
		unsigned char unknown070[0xc0 - 0x70];
	};

	hknpWorld* const m_world;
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
	hkArray<WheelInfo, hkContainerHeapAllocator> m_wheelsInfo;
	unsigned char unknown090[0x120 - 0x90];

	void updateBeforeCollisionDetection();
};

// src: PC_PDB_2019 0x141f97bb0
void hknpVehicleInstance::updateBeforeCollisionDetection()
{
	{
		hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
		if (monitorStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* timerCommand = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
			timerCommand->m_commandAndMonitor = "T" "t" "UpdateBeforeCD";
			timerCommand->setTime();
			monitorStream.setEnd((char*)(timerCommand + 1));
		}
	}

	const hkTransformf& car_transform = m_world->getBody(m_bodyId).m_transform;

	hkArray<WheelInfo, hkContainerHeapAllocator>& wheelInfos = m_wheelsInfo;  // Q14: kept for the bytes (the PDB lists no such local); 486 B with it (exact), 487 B with the member array named in the loop instead

	for (int w_it = 0; w_it < m_data->m_numWheels; ++w_it)
	{
		WheelInfo& wheel_info = wheelInfos[w_it];

		wheel_info.m_suspensionDirectionWs.setRotatedDir(car_transform.getRotation(), m_suspension->m_wheelParams[w_it].m_directionChassisSpace);
		wheel_info.m_hardPointWs.setTransformedPos(car_transform, m_suspension->m_wheelParams[w_it].m_hardpointChassisSpace);

		wheel_info.m_rayEndPointWs.setAddMul(wheel_info.m_hardPointWs, wheel_info.m_suspensionDirectionWs, hkSimdFloat32::fromFloat(m_suspension->m_wheelParams[w_it].m_length + m_data->m_wheelParams[w_it].m_radius));
	}

	m_wheelCollide->updateBeforeCollisionDetection(this);

	{
		hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
		if (monitorStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* timerCommand = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
			timerCommand->m_commandAndMonitor = "E" "t";
			timerCommand->setTime();
			monitorStream.setEnd((char*)(timerCommand + 1));
		}
	}
}
}   // namespace f4m_141f97bb0

// @f4 0x141f97f60
// hknpVehicleInstance::applyForcesFromStep   hknpvehicleinstance.cpp:973
namespace f4m_141f97f70 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142ea9a40[]; // Timer start: ApplyVehicleForces.
extern const char DAT_142c630d0[]; // Timer end.

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void addTimerCommand(const char* command)
    {
        TimerCommand* timer = reinterpret_cast<TimerCommand*>(m_end);
        if (m_end < m_capacityEnd) {
            timer->m_command = command;
            timer->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

private:
    struct TimerCommand {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityEnd;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};

class hknpBody {
public:
    hkTransformf m_transform;
    hkUint8 m_stateBeforeMotionId[0x28];
    hknpMotionId m_motionId;
    hkUint8 m_remainingBodyState[0x24];
};

class hknpMotion {
public:
    void setAngularVelocity(const hkVector4f& angularVelocity);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint8 m_inertiaAndMotionState[0x20];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpBodyManager {
public:
    hkUint8 m_bodyOwnership[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_remainingBodyManagementState[0xa8];
};

class hknpMotionManager {
public:
    hkUint8 m_motionOwnership[8];
    hkArray<hknpMotion> m_motions;
    hkUint8 m_remainingMotionManagementState[0x30];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    class ScopedWriteAccess {
    public:
        explicit ScopedWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
        ~ScopedWriteAccess() { m_check.releaseWriteAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    hkUint8 m_accessState[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    hknpMotion& accessMotion(hknpMotionId motionId)
    {
        const hknpThreadSafetyCheck::ScopedWriteAccess writeAccess(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }

private:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hkUint8 m_simulationState[0x570];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpVehicleInstance : public hkReferencedObject {
public:
    struct StepResults {
        hkVector4f m_chassisLinearVel;
        hkVector4f m_chassisAngularVel;
    };

    void applyForcesFromStep(StepResults& stepResults);

private:
    hkUint8 m_actionState[8];
    hknpBodyId m_chassisBodyId;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141f97f70
void hknpVehicleInstance::applyForcesFromStep(StepResults& stepResults)
{
    hkMonitorStream::getInstance().addTimerCommand(DAT_142ea9a40);
    const hknpBody& chassisBody = m_world->getBody(m_chassisBodyId);
    hknpMotion& chassisMotion = m_world->accessMotion(chassisBody.m_motionId);
    chassisMotion.setAngularVelocity(stepResults.m_chassisAngularVel);
    chassisMotion.m_linearVelocity = stepResults.m_chassisLinearVel;
    hkMonitorStream::getInstance().addTimerCommand(DAT_142c630d0);
}
}   // namespace f4m_141f97f70

// @f4 0x141f98330
// hknpVehicleInstance::calcRPM   hknpvehicleinstance.cpp:1093
namespace f4m_141f98340 {
struct Object;

struct Object
{
    uint8_t pad0[0xfc];
    float mfc; // +0xfc
};


float hknpVehicleInstance_calcRPM(Object* apArg1)
{
    return apArg1->mfc;
}
}   // namespace f4m_141f98340

// @f4 0x141f98340
// hknpVehicleInstance::calcKMPH   hknpvehicleinstance.cpp:1098
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f98350 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf
class hknpThreadSafetyCheck { public: void acquireReadAccess(); void releaseReadAccess(); };
class WorldReadAccess { hknpThreadSafetyCheck* check; public: WorldReadAccess(hknpThreadSafetyCheck& value):check(&value){check->acquireReadAccess();} ~WorldReadAccess(){check->releaseReadAccess();} };
struct hknpBodyId { int value; };
struct hknpMotionId { int value; };
class hknpBody { public: unsigned char unknown00[104]; hknpMotionId m_motionId; unsigned char unknown6c[36]; };
class hknpMotion { public: unsigned char unknown00[64]; hkVector4f m_linearVelocity; unsigned char unknown50[48]; };
struct hknpBodyManager { unsigned char unknown00[16]; hkArray<hknpBody> m_bodies; };
struct hknpMotionManager { unsigned char unknown00[8]; hkArray<hknpMotion> m_motions; };
class hknpWorld {
    unsigned char unknown00[16]; hknpBodyManager m_bodyManager;
    unsigned char unknown30[168]; hknpMotionManager m_motionManager;
    unsigned char unknownf0[1440]; mutable hknpThreadSafetyCheck m_threadSafetyCheck;
public:
    const hknpBody& getBody(hknpBodyId id) const { WorldReadAccess guard(m_threadSafetyCheck); return m_bodyManager.m_bodies[id.value]; }
    const hknpMotion& getMotion(hknpMotionId id) const { WorldReadAccess guard(m_threadSafetyCheck); return m_motionManager.m_motions[id.value]; }
};
class hknpAction : public hkReferencedObject { void* unknown10; };
class hknpUnaryAction : public hknpAction { public: hknpBodyId m_bodyId; };
class hknpVehicleInstance : public hknpUnaryAction { public: hknpWorld* m_world; virtual float calcKMPH() const; };
extern const float DAT_142c4b194,DAT_142d305c0;
// src: PC_PDB_2019 0x141f98350
float hknpVehicleInstance::calcKMPH() const {
    const hknpBody& body=m_world->getBody(m_bodyId);
    const hknpMotion& motion=m_world->getMotion(body.m_motionId);
    return motion.m_linearVelocity.length<3>().getReal()*DAT_142c4b194*DAT_142d305c0;
}
}   // namespace f4m_141f98350
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f98430
// hknpVehicleInstance::calcMPH   hknpvehicleinstance.cpp:1105
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f98440 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf
class hknpThreadSafetyCheck { public: void acquireReadAccess(); void releaseReadAccess(); };
class WorldReadAccess { hknpThreadSafetyCheck* check; public: WorldReadAccess(hknpThreadSafetyCheck& value):check(&value){check->acquireReadAccess();} ~WorldReadAccess(){check->releaseReadAccess();} };
struct hknpBodyId { int value; };
struct hknpMotionId { int value; };
class hknpBody { public: unsigned char unknown00[104]; hknpMotionId m_motionId; unsigned char unknown6c[36]; };
class hknpMotion { public: unsigned char unknown00[64]; hkVector4f m_linearVelocity; unsigned char unknown50[48]; };
struct hknpBodyManager { unsigned char unknown00[16]; hkArray<hknpBody> m_bodies; };
struct hknpMotionManager { unsigned char unknown00[8]; hkArray<hknpMotion> m_motions; };
class hknpWorld {
    unsigned char unknown00[16]; hknpBodyManager m_bodyManager;
    unsigned char unknown30[168]; hknpMotionManager m_motionManager;
    unsigned char unknownf0[1440]; mutable hknpThreadSafetyCheck m_threadSafetyCheck;
public:
    const hknpBody& getBody(hknpBodyId id) const { WorldReadAccess guard(m_threadSafetyCheck); return m_bodyManager.m_bodies[id.value]; }
    const hknpMotion& getMotion(hknpMotionId id) const { WorldReadAccess guard(m_threadSafetyCheck); return m_motionManager.m_motions[id.value]; }
};
class hknpAction : public hkReferencedObject { void* unknown10; };
class hknpUnaryAction : public hknpAction { public: hknpBodyId m_bodyId; };
class hknpVehicleInstance : public hknpUnaryAction { public: hknpWorld* m_world; virtual float calcMPH() const; };
extern const float DAT_142ea9a64,DAT_142d305c0;
// src: PC_PDB_2019 0x141f98440
float hknpVehicleInstance::calcMPH() const {
    const hknpBody& body=m_world->getBody(m_bodyId);
    const hknpMotion& motion=m_world->getMotion(body.m_motionId);
    return motion.m_linearVelocity.length<3>().getReal()*DAT_142ea9a64*DAT_142d305c0;
}
}   // namespace f4m_141f98440
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f98520
// hknpVehicleInstance::handleFixedGroundAccum   hknpvehicleinstance.cpp:188
namespace f4m_141f98530 {
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;

struct hkVector4f
{
    __m128 m_quad;
};

struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

class hkpVelocityAccumulator
{
public:
    void setFixed()
    {
        m_type = 1;
        m_context = 0;
        m_gravityFactor = 0.0f;
        m_invMasses.m_quad = _mm_setzero_ps();
        m_linearVel.m_quad = _mm_setzero_ps();
        m_angularVel.m_quad = _mm_setzero_ps();
        m_scratch3.m_quad = _mm_setzero_ps();
        m_scratch0.m_quad = DAT_143828620;
        m_scratch1.m_quad = DAT_143828630;
        m_scratch2.m_quad = DAT_143828640;
    }

    uint8_t m_type;                 // 0x00
    uint8_t m_context;              // 0x01
    char pad02[2];
    uint32_t m_deactivationClass;   // 0x04
    float m_gravityFactor;          // 0x08
    char pad0c[4];
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70
};

class hknpUnaryAction
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void handleFixedGroundAccum(hknpBodyId ground, hkpVelocityAccumulator& accum);
};

class hknpVehicleInstance : public hknpUnaryAction
{
public:
    virtual void handleFixedGroundAccum(hknpBodyId ground, hkpVelocityAccumulator& accum);
};

// src: PC_PDB_2019 0x141f98530
void hknpVehicleInstance::handleFixedGroundAccum(hknpBodyId ground, hkpVelocityAccumulator& accum)
{
    accum.setFixed();
}
}   // namespace f4m_141f98530

// @f4 0x141f98850
// hknpVehicleInstance::simulateVehicle   hknpvehicleinstance.cpp:924
namespace f4m_141f98860 {

struct hknpVehicleInstance;
struct hknpVehicleAerodynamics
{
    struct AerodynamicsDragOutput;
};
struct hknpMotion;

struct hknpBodyId
{
    uint32_t value;
};

struct __declspec(align(16)) hkpVelocityAccumulator
{
    uint8_t data[0x80];
};

struct __declspec(align(16)) hkpVehicleFrictionAxleParams
{
    hkVector4f vectors[3];
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint8_t field58;
    uint8_t padding[7];
};

struct __declspec(align(16)) hkpVehicleFrictionSolverParams
{
    hkpVehicleFrictionAxleParams axles[2];
    uint64_t fieldC0[2];
    hkpVelocityAccumulator chassisAccum;
    uint64_t field150[16];
};

struct ThreadSafetyWorld
{
    uint8_t padding0[0x20];
    uint8_t* bodies;
    uint8_t padding28[0xe0 - 0x28];
    uint8_t* motions;
};

struct hknpVehicleInstance
{
    struct StepResults;

    uint8_t padding0[0x18];
    int32_t m_bodyId;
    ThreadSafetyWorld* m_world;
    uint8_t padding28[0x78 - 0x28];
    const void* m_velocityDamper;

    void hknpVehicleInstance_simulateVehicle(
        float deltaTime,
        const hknpVehicleAerodynamics::AerodynamicsDragOutput& aerodynamicsDragInfo,
        const hkArray<float, hkContainerHeapAllocator>& suspensionForceAtWheel,
        const hkArray<float, hkContainerHeapAllocator>& totalLinearForceAtWheel,
        StepResults& vehicleResults);
};

struct hknpVehicleInstance::StepResults
{
    uint8_t data[0x380];
};

extern int hkMonitorStream_m_instance;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern "C" void* hknpThreadSafetyCheck_acquireReadAccess(void*);
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void*);
extern "C" void hknpVehicleInstance_prepareAxleParams(
    const hknpVehicleInstance*, float,
    const hkArray<float, hkContainerHeapAllocator>&,
    const hkArray<float, hkContainerHeapAllocator>&,
    hknpBodyId*, hkpVehicleFrictionSolverParams&,
    hkpVelocityAccumulator*, hkpVelocityAccumulator*);
extern "C" void hknpVehicleInstance_prepareChassisParams(const hknpVehicleInstance*, hkpVehicleFrictionSolverParams&);
extern "C" void hknpVehicleInstance_applyAerodynamicDrag(
    const hknpVehicleInstance*, float,
    const hknpVehicleAerodynamics::AerodynamicsDragOutput&,
    hkpVehicleFrictionSolverParams&);
extern "C" void hknpVehicleInstance_applyVelocityDamping(
    const hknpVehicleInstance*, float, hkpVehicleFrictionSolverParams&,
    const void*);
extern "C" void hknpVehicleInstance_applySuspensionForces(
    const hknpVehicleInstance*, float,
    const hkArray<float, hkContainerHeapAllocator>&, hknpBodyId*,
    hkpVehicleFrictionSolverParams&, hkVector4f*);
extern "C" void hknpVehicleInstance_applyDampingToAxleAccumulators(
    const hknpVehicleInstance*, float, hknpBodyId*,
    hkpVehicleFrictionSolverParams&, hkVector4f*, hkVector4f*);
extern "C" void hknpVehicleInstance_applyDampingToChassisAccumulator(
    const hknpVehicleInstance*, float, hkpVelocityAccumulator&,
    const hknpMotion&);
extern "C" void hknpVehicleInstance_getExtraTorqueFactor(const hknpVehicleInstance*, float, hkpVelocityAccumulator&);
extern "C" void hknpVehicleInstance_applyFrictionSolver(const hknpVehicleInstance*, float, hkpVehicleFrictionSolverParams&);
extern "C" void hknpVehicleInstance_calcChassisVelocities(
    const hknpVehicleInstance*, hkpVelocityAccumulator&,
    hknpVehicleInstance::StepResults&);
extern "C" void hknpVehicleInstance_calcGroundBodyVelocities(
    const hknpVehicleInstance*, float,
    const hkpVehicleFrictionAxleParams*, hknpBodyId*,
    hknpVehicleInstance::StepResults&, hkVector4f*, hkVector4f*);
extern "C" void hknpVehicleInstance_applyResultsToWheelInfo(
    const hknpVehicleInstance*, float, hknpBodyId*,
    const hkpVehicleFrictionSolverParams&);

void hknpVehicleInstance::hknpVehicleInstance_simulateVehicle(
    float deltaTime,
    const hknpVehicleAerodynamics::AerodynamicsDragOutput& aerodynamicsDragInfo,
    const hkArray<float, hkContainerHeapAllocator>& suspensionForceAtWheel,
    const hkArray<float, hkContainerHeapAllocator>& totalLinearForceAtWheel,
    StepResults& vehicleResults)
{
    ThreadSafetyWorld* world;
    void* monitor = TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
    uint8_t* position = *(uint8_t**)((uint8_t*)monitor + 8);
    if (position < *(uint8_t**)((uint8_t*)monitor + 0x18))
    {
        *(const char**)position = "TtSimulateVehicle";
        uint64_t timestamp = __rdtsc();
        *(uint32_t*)(position + 8) = (uint32_t)timestamp;
        *(uint8_t**)((uint8_t*)monitor + 8) = position + 0x10;
    }

    hkVector4f groundOriginalLinearVel[2];
    hkVector4f groundOriginalAngularVel[2];
    hkpVehicleFrictionSolverParams frictionParams;
    hkpVelocityAccumulator groundAccum[2];
    hkpVelocityAccumulator groundAccumAtIntegration[2];

    __m128 zeroVector = _mm_setzero_ps();
    uint64_t zeroValue = 0;
    hkpVehicleFrictionAxleParams* axle = frictionParams.axles;
    for (int64_t axleIndex = 0; axleIndex < 2; ++axleIndex, ++axle)
    {
        _mm_store_ps((float*)&axle->vectors[0], zeroVector);
        _mm_store_ps((float*)&axle->vectors[1], zeroVector);
        _mm_store_ps((float*)&axle->vectors[2], zeroVector);
        axle->field40 = zeroValue;
        axle->field48 = zeroValue;
        axle->field50 = zeroValue;
        axle->field58 = 0;
        axle->field30 = zeroValue;
        axle->field38 = zeroValue;
    }

    hknpBodyId groundBody[2];
    groundBody[0].value = 0x7fffffff;
    groundBody[1].value = 0x7fffffff;

    hknpVehicleInstance_prepareAxleParams(
        this, deltaTime, suspensionForceAtWheel, totalLinearForceAtWheel,
        groundBody, frictionParams, groundAccum, groundAccumAtIntegration);
    hknpVehicleInstance_prepareChassisParams(this, frictionParams);
    hknpVehicleInstance_applyAerodynamicDrag(this, deltaTime, aerodynamicsDragInfo, frictionParams);
    hknpVehicleInstance_applyVelocityDamping(this, deltaTime, frictionParams, m_velocityDamper);
    hknpVehicleInstance_applySuspensionForces(
        this, deltaTime, suspensionForceAtWheel, groundBody, frictionParams,
        (hkVector4f*)((uint8_t*)&vehicleResults + 0x70));
    hknpVehicleInstance_applyDampingToAxleAccumulators(
        this, deltaTime, groundBody, frictionParams,
        groundOriginalLinearVel, groundOriginalAngularVel);

    struct PtrHolder
    {
        uint8_t* value;
    };
    PtrHolder groundHolder;
    int64_t bodyIndex;
    world = m_world;
    bodyIndex = (int64_t)m_bodyId;
    hknpThreadSafetyCheck_acquireReadAccess((uint8_t*)m_world + 0x690);
    groundHolder.value = (uint8_t*)world->bodies + bodyIndex * 144;
    hknpThreadSafetyCheck_releaseReadAccess((uint8_t*)world + 0x690);

    world = m_world;
    groundHolder.value = (uint8_t*)(int64_t)*(const int32_t*)(groundHolder.value + 0x68);
    hknpThreadSafetyCheck_acquireReadAccess((uint8_t*)world + 0x690);
    groundHolder.value = (uint8_t*)world->motions + (int64_t)groundHolder.value * 128;
    hknpThreadSafetyCheck_releaseReadAccess((uint8_t*)world + 0x690);

    hknpVehicleInstance_applyDampingToChassisAccumulator(this, deltaTime, frictionParams.chassisAccum, *(const hknpMotion*)groundHolder.value);
    hknpVehicleInstance_getExtraTorqueFactor(this, deltaTime, frictionParams.chassisAccum);
    hknpVehicleInstance_applyFrictionSolver(this, deltaTime, frictionParams);
    hknpVehicleInstance_calcChassisVelocities(this, frictionParams.chassisAccum, vehicleResults);
    hknpVehicleInstance_calcGroundBodyVelocities(
        this, deltaTime, frictionParams.axles, groundBody, vehicleResults,
        groundOriginalLinearVel, groundOriginalAngularVel);
    hknpVehicleInstance_applyResultsToWheelInfo(this, deltaTime, groundBody, frictionParams);

    monitor = TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
    position = *(uint8_t**)((uint8_t*)monitor + 8);
    if (position < *(uint8_t**)((uint8_t*)monitor + 0x18))
    {
        *(const char**)position = "Et";
        uint64_t timestamp = __rdtsc();
        *(uint32_t*)(position + 8) = (uint32_t)timestamp;
        *(uint8_t**)((uint8_t*)monitor + 8) = position + 0x10;
    }
}
}   // namespace f4m_141f98860

// @f4 0x141f98d30
// hknpVehicleInstance::updateDriverInput   hknpvehicleinstance.cpp:269
namespace f4m_141f98d40 {
typedef void (*Callback5V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpVehicleInstance_updateDriverInput(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  *(uint8_t *)(argument3 + 0xd) = *(uint8_t *)(argument1 + 0xf4);
  ((Callback5V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x30) + 0x20)))((uint64_t)(*(int64_t **)(argument1 + 0x30)), (uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0xd8)), (uint64_t)(argument3))
  ;
  *(uint8_t *)(argument1 + 0xf4) = *(uint8_t *)(argument3 + 0xd);
  return;
}
}   // namespace f4m_141f98d40

// @f4 0x141f98f10
// hknpVehicleInstance::updateTransmission   hknpvehicleinstance.cpp:302
namespace f4m_141f98f20 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void hknpVehicleInstance_updateTransmission(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  uint8_t value1;

  value1 = *(uint8_t *)(*(int64_t *)(argument1 + 0x28) + 0x20);
  *(uint8_t *)(argument3 + 0x10) = value1;
  *(uint8_t *)(argument3 + 0x11) = *(uint8_t *)(argument1 + 0x118);
  *(uint8_t *)(argument3 + 0x12) = *(uint8_t *)(argument1 + 0x119);
  *(uint8_t *)(argument3 + 0x13) = *(uint8_t *)(argument1 + 0x11a);
  *(uint32_t *)(argument3 + 0x14) = *(uint32_t *)(argument1 + 0x11c);
  ((Callback4V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x48) + 0x20)))((uint64_t)(*(int64_t **)(argument1 + 0x48)), (uint64_t)(value1), (uint64_t)(argument1), (uint64_t)(argument3));
  *(uint8_t *)(argument1 + 0x118) = *(uint8_t *)(argument3 + 0x11);
  *(uint8_t *)(argument1 + 0x119) = *(uint8_t *)(argument3 + 0x12);
  *(uint8_t *)(argument1 + 0x11a) = *(uint8_t *)(argument3 + 0x13);
  *(uint32_t *)(argument1 + 0x11c) = *(uint32_t *)(argument3 + 0x14);
  return;
}
}   // namespace f4m_141f98f20

// @f4 0x141f98fa0
// hknpVehicleInstance::updateEngine   hknpvehicleinstance.cpp:320
namespace f4m_141f98fb0 {
// src: PC_PDB_2019 0x141f98fb0

class hknpVehicleInstance;

class hknpVehicleDriverInput {
public:
    struct FilteredDriverInputOutput {
        float m_acceleratorPedalInput;
        float m_brakePedalInput;
        float m_steeringWheelInput;
        char m_handbrakeOn;
        char m_tryingToReverse;
    };
};

class hknpVehicleTransmission {
public:
    struct TransmissionOutput {
        float m_transmissionRPM;
        float m_mainTransmittedTorque;
        float* m_wheelsTransmittedTorque;
        char m_numWheelsTramsmittedTorque;
        char m_isReversing;
        char m_currentGear;
        char m_delayed;
        float m_clutchDelayCountdown;
    };
};

class hknpVehicleEngine {
public:
    struct EngineOutput {
        float m_torque;
        float m_rpm;
    };

    virtual ~hknpVehicleEngine();
    virtual void _slot1();
    virtual void _slot2();
    virtual void _slot3();
    virtual void calcEngineInfo(
        float deltaTime,
        const hknpVehicleInstance* vehicle,
        const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
        const hknpVehicleTransmission::TransmissionOutput& transmissionInfo,
        EngineOutput& engineOutput);
};

class hknpVehicleInstance {
public:
    char m_pad00[0x40];
    hknpVehicleEngine* m_engine;
    char m_pad48[0xf8 - 0x48];
    float m_torque;
    float m_rpm;
    char m_pad100[288 - 0x100];

protected:
    void updateEngine(
        float deltaTime,
        const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
        const hknpVehicleTransmission::TransmissionOutput& transmissionInfo);
};

void hknpVehicleInstance::updateEngine(
    float deltaTime,
    const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
    const hknpVehicleTransmission::TransmissionOutput& transmissionInfo)
{
    hknpVehicleEngine::EngineOutput engineInfo;
    engineInfo.m_rpm = m_rpm;
    engineInfo.m_torque = m_torque;

    m_engine->calcEngineInfo(deltaTime, this, filteredDriverInputInfo, transmissionInfo, engineInfo);

    m_rpm = engineInfo.m_rpm;
    m_torque = engineInfo.m_torque;
}
}   // namespace f4m_141f98fb0

// @f4 0x141f99010
// hknpVehicleInstance::updateBrake   hknpvehicleinstance.cpp:334
namespace f4m_141f99020 {
// src: PC_PDB_2019 0x141f99020
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];

struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};

class hkMemoryAllocator {};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

class hkContainerHeapAllocator {};

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap * 2;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(*(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc, this, newCap, sizeof(T));
        }
        m_size = n;
    }
};

class hknpVehicleDriverInput {
public:
    struct FilteredDriverInputOutput {};
};

class hknpVehicleInstance;

class hknpVehicleBrake {
public:
    struct WheelBreakingOutput {
        hkArray<float> m_brakingTorque;
        unsigned char m_f10[0x80];
        hkArray<unsigned char> m_isWheelLocked;
        unsigned char m_fa0[0x20];
        float m_handbrakeTime;
    };

    virtual ~hknpVehicleBrake();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void calcBreakingInfo(float dt, const hknpVehicleInstance* vehicle,
                                  const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredInfo,
                                  WheelBreakingOutput& brakingOutput);
};

class hknpVehicleInstance {
public:
    unsigned char m_f00[0x50];
    hknpVehicleBrake* m_brake;
    unsigned char m_f58[0x88];
    hkArray<unsigned char> m_wheelsTimeSinceMaxPedalInput;
    float m_handbrakeTime;

protected:
    void updateBrake(float dt, const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredInfo,
                     hknpVehicleBrake::WheelBreakingOutput& brakingOutput);
};

void hknpVehicleInstance::updateBrake(float dt, const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredInfo,
                                      hknpVehicleBrake::WheelBreakingOutput& brakingOutput) {
    int n = m_wheelsTimeSinceMaxPedalInput.m_size;
    brakingOutput.m_isWheelLocked.setSize(n);
    brakingOutput.m_brakingTorque.setSize(n);
    for (int i = 0; i < n; ++i) {
        brakingOutput.m_isWheelLocked.m_data[i] = m_wheelsTimeSinceMaxPedalInput.m_data[i];
    }
    brakingOutput.m_handbrakeTime = m_handbrakeTime;
    m_brake->calcBreakingInfo(dt, this, filteredInfo, brakingOutput);
    for (int i = 0; i < n; ++i) {
        m_wheelsTimeSinceMaxPedalInput.m_data[i] = brakingOutput.m_isWheelLocked.m_data[i];
    }
    m_handbrakeTime = brakingOutput.m_handbrakeTime;
}
}   // namespace f4m_141f99020

// @f4 0x141f99160
// hknpVehicleInstance::updateSuspension   hknpvehicleinstance.cpp:361
namespace f4m_141f99170 {
struct Handler_141f99170 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Handle(float time, void* owner, void* context, void* value);
};

// Passes the call on to the handler at +0x58 (its fifth virtual function) with the time, the object, the context and
// the value the holder points to.
void hknpVehicleInstance_updateSuspension(char* object, float time, void* context, void* const* holder)
{
    (*reinterpret_cast<Handler_141f99170**>(object + 0x58))->Handle(time, object, context, *holder);
}
}   // namespace f4m_141f99170

// @f4 0x141f99190
// hknpVehicleInstance::updateAerodynamics   hknpvehicleinstance.cpp:369
namespace f4m_141f991a0 {
struct Handler_141f991a0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Handle(float time, void* owner, void* context);
};

// Passes the call on to the handler at +0x60 (its fifth virtual function) with the time, the object and the context.
void hknpVehicleInstance_updateAerodynamics(char* object, float time, void* context)
{
    (*reinterpret_cast<Handler_141f991a0**>(object + 0x60))->Handle(time, object, context);
}
}   // namespace f4m_141f991a0

// @f4 0x141f99350
// hknpVehicleInstance::prepareAxleParams   hknpvehicleinstance.cpp:518
namespace f4m_141f99360 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const void* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned char m_collisionProperties[24];
    hkUlong m_userData;
};
class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
    hkUint16 m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
        m_previousStepAngularVelocity;

    __forceinline hkSimdFloat32 getInverseMass() const {
        hkVector4f inverse;
        inverse.load<4>(m_inverseInertia);
        return inverse.getComponent<3>();
    }
    void getAngularVelocity(hkVector4f&) const;
};
class hknpThreadSafetyCheck {
public:
    template <int Mode> struct Accessor;
    void acquireReadAccess();
    void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
    hknpThreadSafetyCheck& m_owner;
    __forceinline Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    __forceinline ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    void* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[int(id.value())]; }
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[int(id.value())]; }
};
class hknpWorld : public hkReferencedObject {
public:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    void* m_motionPropertiesLibrary;
    char m_worldSettings[184];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.getBody(id);
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.getMotion(id);
        return motion;
    }
    __forceinline const hknpMotion& getBodyMotion(hknpBodyId id) const {
        return getMotion(getBody(id).m_motionId);
    }
};

class hkpVelocityAccumulator {
public:
    enum Type { DYNAMIC, KEYFRAMED };
    enum Context { BUILD, SOLVE };
    hkEnum<Type, hkUint8> m_type;
    hkEnum<Context, hkUint8> m_context;
    unsigned m_deactivationClass;
    float m_gravityFactor;
    hkVector4f m_linearVel, m_angularVel, m_invMasses;
    hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const {
        return reinterpret_cast<const hkRotationf&>(m_scratch0);
    }

    __forceinline void setFixed() {
        m_context = BUILD;
        m_type = KEYFRAMED;
        m_gravityFactor = 0;
        m_invMasses.setZero();
        m_linearVel.setZero();
        m_angularVel.setZero();
        m_scratch3.setZero();
        m_scratch0.setConstant<HK_QUADREAL_1000>();
        m_scratch1.setConstant<HK_QUADREAL_0100>();
        m_scratch2.setConstant<HK_QUADREAL_0010>();
    }
};
struct hkpVehicleFrictionSolverAxleParams {
    hkVector4f m_contactPointWs, m_constraintNormalWs, m_forwardDirWs;
    hkpVelocityAccumulator* m_groundObject;
    hkpVelocityAccumulator* m_groundObjectAtLastIntegration;
    float m_frictionCoefficient, m_viscosityFrictionCoefficient, m_maxFrictionCoefficient;
    float m_wheelDownForce, m_forwardForce, m_slipVelocityFactor;
    hkBool m_wheelFixed;
};
struct hkpVehicleFrictionSolverParams {
    hkpVehicleFrictionSolverAxleParams m_axleParams[2];
    float m_maxVelocityForPositionalFriction;
};
struct hknpVehicleData : hkReferencedObject {
    struct WheelComponentParams {
        float m_radius, m_mass, m_width, m_friction, m_viscosityFriction, m_maxFriction;
        float m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
        char m_axle;
    };
    hkVector4f m_gravity;
    char m_numWheels;
    hkRotationf m_chassisOrientation;
    float m_torqueRollFactor, m_torquePitchFactor, m_torqueYawFactor, m_extraTorqueFactor;
    float m_maxVelocityForPositionalFriction, m_chassisUnitInertiaYaw, m_chassisUnitInertiaRoll;
    float m_chassisUnitInertiaPitch, m_frictionEqualizer, m_normalClippingAngleCos, m_maxFrictionSolverMassRatio;
    hkArray<WheelComponentParams> m_wheelParams;
    hkArray<signed char> m_numWheelsPerAxle;
};
struct hkContactPoint {
    hkVector4f m_position, m_separatingNormal;
};
class hknpActionManager;
class hknpVehicleSuspension;
class hknpAction : public hkReferencedObject {
    hkUlong m_userData;
public:
    enum Result : int;
    virtual void getBodies(const hknpBodyId*&, int&) const;
    virtual void removeBody(hknpBodyId);
    virtual Result applyAction(hknpWorld*, float);
    virtual void onActionAdded(hknpActionManager*);
    virtual void onActionRemoved(hknpActionManager*);
    virtual void onWorldShifted(const hkVector4f&);
};
class hknpUnaryAction : public hknpAction {
protected:
    hknpBodyId m_bodyId;
};
class hknpVehicleInstance : public hknpUnaryAction {
    struct WheelInfo {
        hkContactPoint m_contactPoint;
        float m_contactFriction;
        hknpBodyId m_contactBodyId;
        unsigned m_contactShapeKey;
        hkVector4f m_hardPointWs, m_rayEndPointWs;
        float m_currentSuspensionLength;
        hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
        hkQuaternionf m_steeringOrientationChassisSpace;
        float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle, m_skidEnergyDensity;
        float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
    };
    hknpWorld *m_world;
    hknpVehicleData *m_data;
    void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
    void *m_suspension, *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
    hkArray<WheelInfo> m_wheelsInfo;
public:
    virtual void init();
    virtual void calcCurrentPositionAndRotation(const hkTransformf&, const hknpVehicleSuspension*,
                                                int, hkVector4f&, hkQuaternionf&);
    virtual float calcRPM() const;
    virtual float calcKMPH() const;
    virtual float calcMPH() const;
    virtual void handleFixedGroundAccum(hknpBodyId, hkpVelocityAccumulator&);

protected:
    __forceinline const hknpMotion& getChassisMotion() const {
        const hknpBody& body = m_world->getBody(m_bodyId);
        return m_world->getMotion(body.m_motionId);
    }
    void buildAccumulator(const hknpMotion&, const hkTransformf&, hkpVelocityAccumulator&);
    void getAxleParamsFromWheel(int, float, float, float, hkpVehicleFrictionSolverAxleParams&);
    void prepareAxleParams(float, const hkArray<float>&, const hkArray<float>&,
                           hknpBodyId* const, hkpVehicleFrictionSolverParams&,
                           hkpVelocityAccumulator* const, hkpVelocityAccumulator* const);
};

// src: PC_PDB_2019 0x141f99360
void hknpVehicleInstance::prepareAxleParams(
    float deltaTime, const hkArray<float>& suspensionForceAtWheel,
    const hkArray<float>& totalLinearForceAtWheel, hknpBodyId* const groundBody,
    hkpVehicleFrictionSolverParams& frictionParams, hkpVelocityAccumulator* const groundAccum,
    hkpVelocityAccumulator* const groundAccumAtIntegration) {
    float estimatedCarSpeed = getChassisMotion().m_linearVelocity.length<3>().getReal();
    for (int w_it = 0; w_it < m_data->m_numWheels; ++w_it) {
        int axle = m_data->m_wheelParams[w_it].m_axle;
        hknpBodyId ground = m_wheelsInfo[w_it].m_contactBodyId;
        if (ground.isValid()) {
            hknpBodyId& current = groundBody[axle];
            if (!current.isValid() ||
                m_world->getBodyMotion(ground).getInverseMass().isLess(
                    m_world->getBodyMotion(current).getInverseMass())) {
                current = ground;
            }
        }
        getAxleParamsFromWheel(w_it, totalLinearForceAtWheel[w_it], suspensionForceAtWheel[w_it],
                               estimatedCarSpeed, frictionParams.m_axleParams[axle]);
    }

    frictionParams.m_maxVelocityForPositionalFriction = m_data->m_maxVelocityForPositionalFriction;
    for (int i = 0; i < m_data->m_numWheelsPerAxle.getSize(); ++i) {
        hkpVehicleFrictionSolverAxleParams& axle = frictionParams.m_axleParams[i];
        axle.m_constraintNormalWs.normalize<3>();
        axle.m_forwardDirWs.normalize<3>();
        hknpBodyId ground = groundBody[i];
        axle.m_groundObject = &groundAccum[i];
        axle.m_groundObjectAtLastIntegration = &groundAccum[i];
        if (!ground.isValid()) {
            groundAccum[i].setFixed();
        } else if (m_world->getBodyMotion(ground).m_solverId == 0) {
            handleFixedGroundAccum(ground, groundAccum[i]);
        } else if (i > 0 && ground == groundBody[0]) {
            axle.m_groundObject = frictionParams.m_axleParams[0].m_groundObject;
            axle.m_groundObjectAtLastIntegration = frictionParams.m_axleParams[0].m_groundObjectAtLastIntegration;
        } else {
            const hknpMotion& motion = m_world->getBodyMotion(ground);
            buildAccumulator(motion, hkTransformf::getIdentity(), groundAccum[i]);
            hkSimdFloat32 chassisInv = getChassisMotion().getInverseMass();
            hkSimdFloat32 groundInv = motion.getInverseMass();
            hkSimdFloat32 ratio = hkSimdFloat32::fromFloat(m_data->m_maxFrictionSolverMassRatio);
            if ((ratio * chassisInv).isLess(groundInv)) {
                groundAccum[i].m_invMasses.mul((chassisInv / groundInv) * ratio);
            }
            hkVector4f linear = motion.m_linearVelocity;
            hkVector4f angular;
            motion.getAngularVelocity(angular);
            groundAccumAtIntegration[i] = groundAccum[i];
            axle.m_groundObjectAtLastIntegration = &groundAccumAtIntegration[i];
            groundAccumAtIntegration[i].m_angularVel._setRotatedDir(groundAccum[i].getCoreFromWorldMatrix(), angular);
            groundAccumAtIntegration[i].m_linearVel = linear;
        }
    }
}
}   // namespace f4m_141f99360

// @f4 0x141f99a90
// hknpVehicleInstance::getAxleParamsFromWheel   hknpvehicleinstance.cpp:474
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f99aa0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f

struct hknpVehicleData : hkReferencedObject {
    struct WheelComponentParams {
        float m_radius, m_mass, m_width, m_friction, m_viscosityFriction, m_maxFriction;
        float m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
        char m_axle;
    };
    hkVector4f m_gravity;
    char m_numWheels;
    hkRotationf m_chassisOrientation;
    float m_torqueRollFactor, m_torquePitchFactor, m_torqueYawFactor, m_extraTorqueFactor;
    float m_maxVelocityForPositionalFriction, m_chassisUnitInertiaYaw, m_chassisUnitInertiaRoll;
    float m_chassisUnitInertiaPitch, m_frictionEqualizer, m_normalClippingAngleCos, m_maxFrictionSolverMassRatio;
    hkArray<WheelComponentParams> m_wheelParams;
    hkArray<signed char> m_numWheelsPerAxle;
};
struct hkContactPoint {
    hkVector4f m_position, m_separatingNormal;
};
struct hkpVehicleFrictionSolverAxleParams {
    hkVector4f m_contactPointWs, m_constraintNormalWs, m_forwardDirWs;
    void *m_groundObject, *m_groundObjectAtLastIntegration;
    float m_frictionCoefficient, m_viscosityFrictionCoefficient, m_maxFrictionCoefficient;
    float m_wheelDownForce, m_forwardForce, m_slipVelocityFactor;
    unsigned char m_wheelFixed;
};
class hknpAction : public hkReferencedObject {
    hkUlong m_userData;
};
class hknpUnaryAction : public hknpAction {
    unsigned m_bodyId;
};
class hknpVehicleInstance : public hknpUnaryAction {
    struct WheelInfo {
        hkContactPoint m_contactPoint;
        float m_contactFriction;
        unsigned m_contactBodyId, m_contactShapeKey;
        hkVector4f m_hardPointWs, m_rayEndPointWs;
        float m_currentSuspensionLength;
        hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
        hkQuaternionf m_steeringOrientationChassisSpace;
        float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle, m_skidEnergyDensity;
        float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
    };
    struct FrictionStatus { float m_axis[2][9]; };
    void *m_world;
    hknpVehicleData *m_data;
    void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
    void *m_suspension, *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
    hkArray<WheelInfo> m_wheelsInfo;
    FrictionStatus m_frictionStatus;
    void *m_deviceStatus;
    hkArray<hkBool> m_isFixed;
protected:
    void getAxleParamsFromWheel(int, float, float, float, hkpVehicleFrictionSolverAxleParams&);
};

// src: PC_PDB_2019 0x141f99aa0
void hknpVehicleInstance::getAxleParamsFromWheel(int w_it, float linearForceAtWheel,
    float suspensionForceAtWheel, float estimatedCarSpeed, hkpVehicleFrictionSolverAxleParams& axleParamsOut)
{
    const int axle = m_data->m_wheelParams[w_it].m_axle;
    const WheelInfo *wheels = m_wheelsInfo.begin();
    const hkVector4f& spinAxis = wheels[w_it].m_spinAxisWs;
    const hkVector4f contactNormal = wheels[w_it].m_contactPoint.m_separatingNormal;
    hkVector4f forward, normal;
    forward.setCross(contactNormal, spinAxis);
    if (forward.lengthSquared<3>().isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        const hkVector4f suspension = wheels[w_it].m_suspensionDirectionWs;
        forward.setCross(spinAxis, suspension);
    }
    forward.normalize<3>();
    normal.setCross(forward, contactNormal);
    const float wheel_importance = 1.0f / m_data->m_numWheelsPerAxle[axle];
    const float friction = wheel_importance * wheels[w_it].m_contactFriction;
    hkSimdFloat32 weight;
    weight.setFromFloat(wheel_importance);
    axleParamsOut.m_contactPointWs.addMul(weight, wheels[w_it].m_contactPoint.m_position);
    axleParamsOut.m_constraintNormalWs.add(normal);
    axleParamsOut.m_forwardDirWs.add(forward);
    axleParamsOut.m_frictionCoefficient += friction * m_data->m_wheelParams[w_it].m_friction;
    axleParamsOut.m_viscosityFrictionCoefficient += friction * m_data->m_wheelParams[w_it].m_viscosityFriction;
    axleParamsOut.m_maxFrictionCoefficient += friction * m_data->m_wheelParams[w_it].m_maxFriction;
    axleParamsOut.m_wheelDownForce += suspensionForceAtWheel;
    axleParamsOut.m_forwardForce += linearForceAtWheel;
    axleParamsOut.m_wheelFixed = axleParamsOut.m_wheelFixed || m_isFixed[w_it];
    axleParamsOut.m_slipVelocityFactor += wheel_importance * m_data->m_wheelParams[w_it].m_slipAngle * estimatedCarSpeed;
}
}   // namespace f4m_141f99aa0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f99ed0
// hknpVehicleInstance::applyVelocityDamping   hknpvehicleinstance.cpp:811
namespace f4m_141f99ee0 {
class hknpVehicleVelocityDamper : public hkReferencedObject
{};

class hknpVehicleDefaultVelocityDamper : public hknpVehicleVelocityDamper
{
public:
    hkReal m_normalSpinDamping;
    hkReal m_collisionSpinDamping;
    hkReal m_collisionThreshold;
};

class hkpVelocityAccumulator
{
public:
    hkUint8 m_accumulatorState[0x10];
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
};

struct hkpVehicleFrictionSolverParams
{
    hkUint8 m_axlesAndState[0xd0];
    hkpVelocityAccumulator m_chassis;
};

class hknpVehicleInstance : public hkReferencedObject
{
protected:
    void applyVelocityDamping(hkReal deltaTime, hkpVehicleFrictionSolverParams& params,
                              const hknpVehicleVelocityDamper* velocityDamper);
};

// src: PC_PDB_2019 0x141f99ee0
void hknpVehicleInstance::applyVelocityDamping(hkReal deltaTime, hkpVehicleFrictionSolverParams& params,
                                               const hknpVehicleVelocityDamper* velocityDamper)
{
    const hknpVehicleDefaultVelocityDamper* damper = static_cast<const hknpVehicleDefaultVelocityDamper*>(velocityDamper);
    hkVector4f& angularVelocity = params.m_chassis.m_angularVel;
    const hkReal spinSquared = angularVelocity.lengthSquared<3>().getReal();
    const hkReal threshold = damper->m_collisionThreshold;
    hkReal damping;
    if (spinSquared > threshold * threshold)
        damping = hkMath::max2(0.0f, 1.0f - deltaTime * damper->m_collisionSpinDamping);
    else
        damping = hkMath::max2(0.0f, 1.0f - deltaTime * damper->m_normalSpinDamping);

    hkSimdFloat32 dampingFactor;
    dampingFactor.setFromFloat(damping);
    angularVelocity.mul(dampingFactor);
}
}   // namespace f4m_141f99ee0

// @f4 0x141f9a510
// hknpVehicleInstance::applyDampingToAxleAccumulators   hknpvehicleinstance.cpp:836
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f9a520 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const void* m_shape;
    hkUint16 m_aabb[8];
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned char m_collisionProperties[24];
    hkUlong m_userData;
};
struct hknpMotion {
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint16 m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
    hkUint16 m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
        m_previousStepAngularVelocity;
};
struct hknpMotionProperties {
    char m_deactivationSettings[24];
    float m_linearDamping, m_angularDamping;
    char m_stabilizationSettings[32];
};
struct hknpMotionPropertiesLibrary {
    char m_signals[40];
    hkArray<hknpMotionProperties> m_entries;
};
class hknpThreadSafetyCheck {
  public:
    template <int Mode> struct Accessor;
    void acquireReadAccess();
    void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
    hknpThreadSafetyCheck& m_owner;
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    void* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[int(id.value())]; }
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[int(id.value())]; }
};
struct hknpWorld {
    char m_referenceObject[16];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    char m_worldSettings[184];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.getBody(id);
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.getMotion(id);
        return motion;
    }
    __forceinline const hknpMotion& getBodyMotion(hknpBodyId id) const {
        return getMotion(getBody(id).m_motionId);
    }
    __forceinline const hknpMotionPropertiesLibrary& getMotionPropertiesLibrary() const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpMotionPropertiesLibrary& props = *m_motionPropertiesLibrary;
        return props;
    }
};

struct hkpVelocityAccumulator {
    char m_contextData[16];
    hkVector4f m_linearVel, m_angularVel, m_invMasses;
    hkRotationf m_coreFromWorld;
    hkVector4f m_scratch3;
};
struct hkpVehicleFrictionSolverAxleParams {
    hkVector4f m_contactPointWs, m_constraintNormalWs, m_forwardDirWs;
    hkpVelocityAccumulator* m_groundObject;
    hkpVelocityAccumulator* m_groundObjectAtLastIntegration;
    float m_frictionCoefficient, m_viscosityFrictionCoefficient, m_maxFrictionCoefficient;
    float m_wheelDownForce, m_forwardForce, m_slipVelocityFactor;
    hkBool m_wheelFixed;
};
struct hkpVehicleFrictionSolverParams {
    hkpVehicleFrictionSolverAxleParams m_axleParams[2];
};
class hknpVehicleInstance {
    char m_action[32];
    hknpWorld* m_world;

  protected:
    void applyDampingToAxleAccumulators(float, hknpBodyId*, hkpVehicleFrictionSolverParams&, hkVector4f*,
                                        hkVector4f*);
};

// src: PC_PDB_2019 0x141f9a520
void hknpVehicleInstance::applyDampingToAxleAccumulators(float dt, hknpBodyId* groundBodyIds,
                                                         hkpVehicleFrictionSolverParams& frictionParams,
                                                         hkVector4f* originalLinearVels,
                                                         hkVector4f* originalAngularVels) {
    hkSimdFloat32 zero;
    zero.setZero();
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hkSimdFloat32 time = hkSimdFloat32::fromFloat(dt);
    if (groundBodyIds[0].isValid() && m_world->getBodyMotion(groundBodyIds[0]).m_solverId) {
        const hknpMotion& motion = m_world->getBodyMotion(groundBodyIds[0]);
        const hknpMotionProperties& props =
            m_world->getMotionPropertiesLibrary().m_entries[motion.m_motionPropertiesId];
        hkSimdFloat32 linear, angular;
        linear.setMax(zero, one - time * hkSimdFloat32::fromFloat(props.m_linearDamping));
        angular.setMax(zero, one - time * hkSimdFloat32::fromFloat(props.m_angularDamping));
        hkpVelocityAccumulator* acc = frictionParams.m_axleParams[0].m_groundObject;
        acc->m_linearVel.mul(linear);
        acc->m_angularVel.mul(angular);
        originalLinearVels[0] = acc->m_linearVel;
        originalAngularVels[0] = acc->m_angularVel;
        acc->m_angularVel._setRotatedDir(acc->m_coreFromWorld, acc->m_angularVel);
    }
    if (groundBodyIds[1].isValid() && !(m_world->getBody(groundBodyIds[1]).m_flags & 1) &&
        groundBodyIds[1] != groundBodyIds[0]) {
        const hknpMotion& motion = m_world->getBodyMotion(groundBodyIds[1]);
        const hknpMotionProperties& props =
            m_world->getMotionPropertiesLibrary().m_entries[motion.m_motionPropertiesId];
        hkSimdFloat32 linear, angular;
        linear.setMax(zero, one - time * hkSimdFloat32::fromFloat(props.m_linearDamping));
        angular.setMax(zero, one - time * hkSimdFloat32::fromFloat(props.m_angularDamping));
        hkpVelocityAccumulator* acc = frictionParams.m_axleParams[1].m_groundObject;
        acc->m_linearVel.mul(linear);
        acc->m_angularVel.mul(angular);
        originalLinearVels[1] = acc->m_linearVel;
        originalAngularVels[1] = acc->m_angularVel;
        acc->m_angularVel._setRotatedDir(acc->m_coreFromWorld, acc->m_angularVel);
    }
}
}   // namespace f4m_141f9a520
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9a860
// hknpVehicleInstance::applyDampingToChassisAccumulator   hknpvehicleinstance.cpp:895
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f9a870 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpMotionPropertiesId : hkHandle<hkUint16, 65535, hknpMotionPropertiesIdBaseDiscriminant> {};

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned char m_attachmentState[0x10];
    hknpMotionPropertiesId m_motionPropertiesId;
};

class __declspec(align(16)) hknpMotionProperties {
public:
    unsigned char m_massAndSpeedLimits[0x18];
    float m_linearDamping;
    float m_angularDamping;
    unsigned char m_remainingProperties[0x20];
};

class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
    const hknpMotionProperties& getEntry(hknpMotionPropertiesId id) const { return m_entries[id.value()]; }

private:
    unsigned char m_entrySignals[0x18];
    hkArray<hknpMotionProperties> m_entries;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld : public hkReferencedObject {
public:
    const hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const
    {
        const ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motionPropertiesLibrary;
    }

private:
    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    unsigned char m_stateBeforeMotionProperties[0x5c0];
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    unsigned char m_stateBeforeThreadSafety[0xb8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkpVelocityAccumulator {
public:
    unsigned char m_header[0x10];
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
    hkMatrix3f m_coreFromWorld;
};

class hknpVehicleInstance : public hkReferencedObject {
protected:
    void applyDampingToChassisAccumulator(float deltaTime, hkpVelocityAccumulator& accumulator,
                                          const hknpMotion& motion);

private:
    unsigned char m_stateBeforeWorld[0x10];
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141f9a870
void hknpVehicleInstance::applyDampingToChassisAccumulator(float deltaTime,
                                                          hkpVelocityAccumulator& accumulator,
                                                          const hknpMotion& motion)
{
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkSimdFloat32 zero;
    zero.setZero();
    const hkSimdFloat32 dt = hkSimdFloat32::fromFloat(deltaTime);
    const hknpMotionProperties& properties = m_world->getMotionPropertiesLibrary()->getEntry(motion.m_motionPropertiesId);
    const hkSimdFloat32 linearDamping = hkSimdFloat32::fromFloat(properties.m_linearDamping);
    const hkSimdFloat32 angularDamping = hkSimdFloat32::fromFloat(properties.m_angularDamping);
    hkSimdFloat32 linearScale, angularScale;
    linearScale.setMax(zero, one - linearDamping * dt);
    angularScale.setMax(zero, one - angularDamping * dt);
    accumulator.m_linearVel.mul(linearScale);
    accumulator.m_angularVel.mul(angularScale);
    accumulator.m_angularVel._setRotatedDir(accumulator.m_coreFromWorld, accumulator.m_angularVel);
}
}   // namespace f4m_141f9a870
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9a9c0
// hknpVehicleInstance::applyFrictionSolver   hknpvehicleinstance.cpp:612
namespace f4m_141f9a9d0 {
extern const float DAT_142c48d60;
struct hkpVehicleStepInfo { float m_deltaTime; float m_invDeltaTime; };
struct hkpVehicleFrictionDescription { char unk[8]; };
struct hkpVehicleFrictionSolverParams { char unk[8]; };
struct hkpVehicleFrictionStatus { char unk[8]; };
struct hknpVehicleData { char unk00[0xb0]; hkpVehicleFrictionDescription m_frictionDescription; };
void hkVehicleFrictionApplyVehicleFriction(const hkpVehicleStepInfo&, const hkpVehicleFrictionDescription&, hkpVehicleFrictionSolverParams&, hkpVehicleFrictionStatus&);
class hknpVehicleInstance
{
public:
    virtual void v0();
    char unk08[0x18];
    void* m_world;
    hknpVehicleData* m_data;
    char unk30[0x60];
    hkpVehicleFrictionStatus m_frictionStatus;
    void hknpVehicleInstance_applyFrictionSolver(float deltaTime, hkpVehicleFrictionSolverParams& frictionParams);
};
// src: PC_PDB_2019 0x141f9a9d0
void hknpVehicleInstance::hknpVehicleInstance_applyFrictionSolver(float deltaTime, hkpVehicleFrictionSolverParams& frictionParams)
{
    hkpVehicleStepInfo vehStepInfo;
    vehStepInfo.m_deltaTime = deltaTime;
    vehStepInfo.m_invDeltaTime = DAT_142c48d60 / deltaTime;
    hkVehicleFrictionApplyVehicleFriction(vehStepInfo, m_data->m_frictionDescription, frictionParams, m_frictionStatus);
}
}   // namespace f4m_141f9a9d0

// @f4 0x141f9aa10
// hknpVehicleInstance::calcChassisVelocities   hknpvehicleinstance.cpp:635
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f9aa20 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};

class hknpBody {
public:
    hkTransformf m_transform;
    hkUint8 m_stateBeforeMotionId[0x28];
    hknpMotionId m_motionId;
    hkUint8 m_remainingBodyState[0x24];
};

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint8 m_remainingMotionState[0x60];
};

class hknpBodyManager {
public:
    hkUint8 m_bodyOwnership[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_remainingBodyManagementState[0xa8];
};

class hknpMotionManager {
public:
    hkUint8 m_motionOwnership[8];
    hkArray<hknpMotion> m_motions;
    hkUint8 m_remainingMotionManagementState[0x30];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    hkUint8 m_accessState[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }

private:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hkUint8 m_simulationState[0x570];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkpVelocityAccumulator {
public:
    hkUint8 m_accumulatorState[0x10];
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
};

class hknpVehicleInstance : public hkReferencedObject {
public:
    struct StepResults {
        hkVector4f m_chassisLinearVel;
        hkVector4f m_chassisAngularVel;
    };

protected:
    void calcChassisVelocities(hkpVelocityAccumulator& chassisAccum, StepResults& stepResults);

private:
    hkUint8 m_actionState[8];
    hknpBodyId m_chassisBodyId;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141f9aa20
void hknpVehicleInstance::calcChassisVelocities(hkpVelocityAccumulator& chassisAccum, StepResults& stepResults)
{
    const hknpBody& chassisBody = m_world->getBody(m_chassisBodyId);
    const hknpMotion& chassisMotion = m_world->getMotion(chassisBody.m_motionId);
    const hkQuaternionf chassisOrientation = chassisMotion.m_orientation;
    stepResults.m_chassisLinearVel = chassisAccum.m_linearVel;
    stepResults.m_chassisAngularVel._setRotatedDir(chassisOrientation, chassisAccum.m_angularVel);
}
}   // namespace f4m_141f9aa20
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9ab30
// hknpVehicleInstance::calcGroundBodyVelocities   hknpvehicleinstance.cpp:648
namespace f4m_141f9ab40 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
  hknpBodyId() { m_value = InvalidValue; }
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpThreadSafetyCheck {
  void acquireReadAccess();
  void releaseReadAccess();
  struct ReadAccess {
    hknpThreadSafetyCheck &owner;
    explicit ReadAccess(hknpThreadSafetyCheck &check) : owner(check) { owner.acquireReadAccess(); }
    ~ReadAccess() { owner.releaseReadAccess(); }
  };
};
struct hknpBody {
  char m_physicalState[0x68];
  hknpMotionId m_motionId;
  char m_properties[0x24];
};
struct hknpMotion {
  char m_massAndInertia[0x2c];
  int m_solverId;
  char m_velocities[0x50];
};
struct hknpWorld {
  char m_state[0x20];
  hkArray<hknpBody> m_bodies;
  char m_bodyManager[0xb0];
  hkArray<hknpMotion> m_motions;
  char m_managers[0x5a0];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::ReadAccess read(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[int(id.value())];
    return body;
  }
  const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::ReadAccess read(m_threadSafetyCheck);
    const hknpMotion &motion = m_motions[int(id.value())];
    return motion;
  }
};
struct hknpVehicleData {
  char m_chassisData[0xa0];
  hkArray<int> m_numWheelsPerAxle;
};
struct hkpVelocityAccumulator {
  char m_header[16];
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkMatrix3f m_coreFromWorld;
};
struct hkpVehicleFrictionSolverAxleParams {
  hkVector4f m_contactPointWs, m_constraintNormalWs, m_forwardDirWs;
  const hkpVelocityAccumulator *m_groundObject;
  const hkpVelocityAccumulator *m_groundObjectAtLastIntegration;
  float m_frictionParameters[8];
};
class hknpVehicleInstance {
  char m_action[32];
  hknpWorld *m_world;
  hknpVehicleData *m_data;

protected:
  struct StepResults {
    hkVector4f m_chassisLinearVel, m_chassisAngularVel;
    hkVector4f m_groundBodyLinearVel[2], m_groundBodyAngularVel[2];
    hknpBodyId m_groundBodyPtr[2];
  };
  void calcGroundBodyVelocities(float deltaTime, const hkpVehicleFrictionSolverAxleParams axleParams[],
                                hknpBodyId groundBody[], StepResults &vehicleResults,
                                hkVector4f *originalLinearVels, hkVector4f *originalAngularVels);
};

// src: PC_PDB_2019 0x141f9ab40
void hknpVehicleInstance::calcGroundBodyVelocities(float deltaTime,
                                                   const hkpVehicleFrictionSolverAxleParams axleParams[],
                                                   hknpBodyId groundBody[], StepResults &vehicleResults,
                                                   hkVector4f *originalLinearVels,
                                                   hkVector4f *originalAngularVels) {
  for (int i = 0; i < m_data->m_numWheelsPerAxle.getSize(); ++i) {
    const hkVector4f *oldAngular = originalAngularVels;
    const hkVector4f *oldLinear = originalLinearVels;
    vehicleResults.m_groundBodyPtr[i] = hknpBodyId();
    if (groundBody[i].value() == hknpBodyId::InvalidValue)
      continue;
    hknpWorld *world = m_world;
    const hknpMotion &motion = world->getMotion(world->getBody(groundBody[i]).m_motionId);
    if (!motion.m_solverId || (i && groundBody[0] == groundBody[1]))
      continue;

    const hkpVelocityAccumulator &ground = *axleParams[i].m_groundObject;
    hkVector4f angular, linear;
    linear.load<4>(&ground.m_linearVel(0));
    angular._setRotatedInverseDir(ground.m_coreFromWorld, ground.m_angularVel);

    {
      hkVector4f maxChange, zero, upper, lower;
      maxChange.setAll(10.0f * deltaTime);
      zero.setZero();
      upper.setXYZ_W(maxChange, zero);
      lower.setNeg<4>(upper);
      angular.sub(oldAngular[i]);
      angular.m_quad = _mm_min_ps(angular.m_quad, upper.m_quad);
      angular.m_quad = _mm_max_ps(angular.m_quad, lower.m_quad);
      angular.setAdd(angular, oldAngular[i]);
    }
    {
      hkVector4f maxChange, zero, upper, lower;
      maxChange.setAll(10.0f * deltaTime);
      zero.setZero();
      upper.setXYZ_W(maxChange, zero);
      lower.setNeg<4>(upper);
      linear.sub(oldLinear[i]);
      linear.m_quad = _mm_min_ps(linear.m_quad, upper.m_quad);
      linear.m_quad = _mm_max_ps(linear.m_quad, lower.m_quad);
      linear.setAdd(linear, oldLinear[i]);
    }
    vehicleResults.m_groundBodyLinearVel[i] = linear;
    vehicleResults.m_groundBodyAngularVel[i] = angular;
    vehicleResults.m_groundBodyPtr[i] = groundBody[i];
  }
}
}   // namespace f4m_141f9ab40

// @f4 0x141f9b0f0
// hknpVehicleInstance::buildAccumulator   hknpvehicleinstance.cpp:1123
namespace f4m_141f9b100 {
class hknpMotion
{
public:
    void getAngularVelocity(hkVector4f& angularVelocityOut) const;

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
};

class hkpVelocityAccumulator
{
public:
    enum hkpAccumulatorType
    {
        HK_RIGID_BODY,
        HK_KEYFRAMED_RIGID_BODY,
        HK_NO_GRAVITY_RIGID_BODY
    };

    enum hkpAccumulatorContext
    {
        ACCUMULATOR_CONTEXT_BUILD_JACOBIANS,
        ACCUMULATOR_CONTEXT_SOLVER
    };

    unsigned char m_type;
    unsigned char m_context;
    unsigned short m_pad02;
    unsigned int m_deactivationClass;
    float m_gravityFactor;
    unsigned int m_pad0c;
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;
};

class hknpVehicleInstance
{
protected:
    void buildAccumulator(hknpMotion const& motion, hkTransformf const& transform, hkpVelocityAccumulator& accumulatorOut);
};

// src: PC_PDB_2019 0x141f9b100
void hknpVehicleInstance::buildAccumulator(hknpMotion const& motion, hkTransformf const& transform, hkpVelocityAccumulator& accumulatorOut)
{
    accumulatorOut.m_type = hkpVelocityAccumulator::HK_RIGID_BODY;
    accumulatorOut.m_context = hkpVelocityAccumulator::ACCUMULATOR_CONTEXT_BUILD_JACOBIANS;

    hkMatrix3f invRot;
    invRot._setTranspose(transform.getRotation());
    accumulatorOut.m_scratch0 = invRot.getColumn<0>();
    accumulatorOut.m_scratch1 = invRot.getColumn<1>();
    accumulatorOut.m_scratch2 = invRot.getColumn<2>();

    accumulatorOut.m_invMasses.load<4>(motion.m_inverseInertia);
    accumulatorOut.m_linearVel = motion.m_linearVelocity;
    accumulatorOut.m_scratch3 = motion.m_centerOfMassAndMassFactor;

    motion.getAngularVelocity(accumulatorOut.m_angularVel);

    accumulatorOut.m_gravityFactor = 1.0f;
    accumulatorOut.m_deactivationClass = 0;
}
}   // namespace f4m_141f9b100

// @f4 0x141f9b180
// `anonymous namespace'::_getMotion   hknpvehicleinstance.cpp:39
namespace f4m_141f9b190 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// scoped read access on the world's thread-safety check (stand-in name)
struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpBodyId { int m_serialAndIndex; };
struct hknpMotionId { int m_value; };

struct hknpBody
{
    char pad00[0x68];
    hknpMotionId m_motionId;    // 0x68
    char pad6c[0x90 - 0x6c];
};

struct hknpMotion
{
    char pad[0x80];
};

class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[id.m_serialAndIndex];
    }

    const hknpMotion& getMotion(hknpMotionId id) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_motions[id.m_value];
    }

    char pad0[0x20];
    hknpBody* m_bodies;                         // 0x20 (m_bodyManager.m_bodies)
    char pad28[0xe0 - 0x28];
    hknpMotion* m_motions;                      // 0xe0 (m_motionManager.m_motions)
    char padE8[0x690 - 0xe8];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x141f9b190
const hknpMotion* getMotion_f(const hknpWorld* world, hknpBodyId bodyId)
{
//@@BODY
    const hknpBody& body = world->getBody(bodyId);
    return &world->getMotion(body.m_motionId);
}
}   // namespace f4m_141f9b190

// @f4 0x141f9b220
// hkAllocateStack<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>   hkmemoryrouter.h:372
namespace f4m_141f9b230 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_141f9b230 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_f(int count)
{
    hkLifoAllocator_141f9b230* stack = (hkLifoAllocator_141f9b230*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 64);
}
}   // namespace f4m_141f9b230

// @f4 0x141f9b270
// hkDeallocateStack<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>   hkmemoryrouter.h:385
namespace f4m_141f9b280 {
struct hkLifoAllocator_141f9b280;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f9b280* self, void* p, int numBytes);

struct hkLifoAllocator_141f9b280 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        hkLifoAllocator_slowBlockFree(this, p, rounded);
    }
};

struct hkLifoAllocator_141f9b280;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f9b280* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned

struct hkbGeneratorOutput_141f9b280 { char d[64]; };

// src: PC_PDB_2019 0x141f9b280
void hkDeallocateStack_f(hkbGeneratorOutput_141f9b280* ptr, int n) {
    int bytes = (n * 64 + 127) & ~127;
    hkLifoAllocator_141f9b280* stack = (hkLifoAllocator_141f9b280*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace f4m_141f9b280

// @f4 0x141f9b3e0
// hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>   hklocalarray.h:35
namespace f4m_141f9b3f0 {
namespace hknpVehicleWheelCollide
{
// src: PC_PDB_2019 0x141f9b3f0
struct CollisionDetectionWheelOutput
{
    float m_values[16];
};
}

template <class T> class hkLocalArray;

// src: PC_PDB_2019 0x141f9b3f0
class hkLifoAllocator
{
    template <class T> friend class hkLocalArray;

public:
    char m_reserved[0x10];
    int m_slabSize;     // +0x10
    char* m_cursor;     // +0x18
    char* m_slabEnd;    // +0x20

protected:
    void* allocateFromNewSlab(int size);
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: PC_PDB_2019 0x141f9b3f0
template <class T>
class hkLocalArray
{
public:
    hkLocalArray(int capacity);

    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacity;         // +0x0c
    T* m_localMemory;       // +0x10
    int m_initialCapacity;  // +0x18
};

// src: PC_PDB_2019 0x141f9b3f0
hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::hkLocalArray(int capacity)
{
    m_capacity = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;

    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int size = (capacity * (int)sizeof(T) + 0x7f) & ~0x7f;
        char* cursor = allocator->m_cursor;
        char* next = cursor + size;
        if (size > allocator->m_slabSize || next > allocator->m_slabEnd)
            cursor = (char*)allocator->allocateFromNewSlab(size);
        else
            allocator->m_cursor = next;
        memory = cursor;
    }

    m_data = (T*)memory;
    m_localMemory = (T*)memory;
    m_capacity = capacity | 0x80000000;
}
}   // namespace f4m_141f9b3f0

// @f4 0x141f9b540
// hkArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput,hkContainerHeapAllocator>::~hkArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f9b550 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f9b550)

struct hkMemoryAllocator_141f9b550 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f9b550 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141f9b550 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f9b550*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f9b550<Elem_141f9b550>;
}   // namespace f4m_141f9b550

// @f4 0x141f9b5b0
// hkInplaceArray<float,32,hkContainerHeapAllocator>::~hkInplaceArray<float,32,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141f9b5c0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f9b5c0

// @f4 0x141f9b610
// hkInplaceArray<hkBool,32,hkContainerHeapAllocator>::~hkInplaceArray<hkBool,32,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141f9b620 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 hkContainerHeapAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkInplaceArray_dtor_2(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f9b620

// @f4 0x141f9b670
// hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::~hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>   hklocalarray.h:54
namespace f4m_141f9b680 {
// src: placeholder name for hkLocalArray destructor hkLocalArray_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_141f9b680 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141f9b680();
};
hkLocalArrayStub_141f9b680::~hkLocalArrayStub_141f9b680()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 6) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 6));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f9b680

// @f4 0x141f9b730
// hknpVehicleSteering::SteeringAnglesOutput::~SteeringAnglesOutput
namespace f4m_141f9b740 {
class Allocator_141f9b740 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct ValueBuffer_141f9b740 {
    void* unk00;
    void* data;
    uint32_t unk10;
    int32_t count;
};

void hknpVehicleSteering_SteeringAnglesOutput_dtor(ValueBuffer_141f9b740* buffer)
{
    int32_t count = buffer->count;
    buffer->unk10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator_141f9b740* allocator = reinterpret_cast<Allocator_141f9b740*>(&hkContainerHeapAllocator_s_alloc);
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f9b740

// @f4 0x141f9b7a0
// hknpVehicleBrake::WheelBreakingOutput::~WheelBreakingOutput
namespace f4m_141f9b7b0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
struct hkInplaceArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint8_t pad10[0x90 - sizeof(T*) - 2 * sizeof(int)];

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hknpVehicleBrake
{

struct WheelBreakingOutput
{
    hkInplaceArray<float> m_brakingTorque;
    hkInplaceArray<bool> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;

    ~WheelBreakingOutput();
};

// src: PC_PDB_2019 0x141f9b7b0
WheelBreakingOutput::~WheelBreakingOutput()
{
    m_isFixed.clearAndDeallocate();
    m_brakingTorque.clearAndDeallocate();
}

}
}   // namespace f4m_141f9b7b0

// @f4 0x141f9b8d0
// hkArrayBase<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f9b8e0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f9b8e0)

struct hkMemoryAllocator_141f9b8e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f9b8e0 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_141f9b8e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f9b8e0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f9b8e0<Elem_141f9b8e0>;
}   // namespace f4m_141f9b8e0

// @f4 0x141f9b930
// hkArrayBase<hknpVehicleInstance::WheelInfo>::_reserve   hkarray.inl:76
namespace f4m_141f9b940 {
struct HashSlot_141f94f20;
struct HashTable_141f94f20;

struct HashSlot_141f9b940
{
    uint32_t value;
};

struct HashTable_141f9b940
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f94f20*,void*,HashTable_141f94f20*,int,int);

HashSlot_141f9b940* hkArrayBase_reserve(HashTable_141f9b940* table, HashSlot_141f9b940* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f94f20*)slot, key, (HashTable_141f94f20*)table, capacity, 0xC0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f9b940

// @f4 0x141f9b980
// hkArrayBase<hknpVehicleInstance::WheelInfo>::_setSize   hkarray.inl:310
namespace f4m_141f9b990 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f9b990 {
    uint8_t unk00[192];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f9b990
template <>
void hkArrayBase<Elem_141f9b990>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f9b990)));
    }
    m_size = n;
}
}   // namespace f4m_141f9b990

// @f4 0x141f9b9e0
// hknpVehicleInstance::accessChassisMotion   hknpvehicleinstance.inl:21
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f9b9f0 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};







struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};



class hknpMotion { public:
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

struct hknpMotionId {unsigned value;};
class hknpThreadSafetyCheck {public:void acquireReadAccess();void releaseReadAccess();void acquireWriteAccess();void releaseWriteAccess();};
struct ReadAccess { hknpThreadSafetyCheck& check; ReadAccess(hknpThreadSafetyCheck& c):check(c){check.acquireReadAccess();} ~ReadAccess(){check.releaseReadAccess();} };
struct WriteAccess {hknpThreadSafetyCheck& check; WriteAccess(hknpThreadSafetyCheck& c):check(c){check.acquireWriteAccess();} ~WriteAccess(){check.releaseWriteAccess();}};
struct hknpBody { unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; hknpMotionId motionId; unsigned field6c; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; };
class hknpWorld { public:  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; hknpBody* bodies;  unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; hknpMotion* motions; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; unsigned __int64 field198; unsigned __int64 field1a0; unsigned __int64 field1a8; unsigned __int64 field1b0; unsigned __int64 field1b8; unsigned __int64 field1c0; unsigned __int64 field1c8; unsigned __int64 field1d0; unsigned __int64 field1d8; unsigned __int64 field1e0; unsigned __int64 field1e8; unsigned __int64 field1f0; unsigned __int64 field1f8; unsigned __int64 field200; unsigned __int64 field208; unsigned __int64 field210; unsigned __int64 field218; unsigned __int64 field220; unsigned __int64 field228; unsigned __int64 field230; unsigned __int64 field238; unsigned __int64 field240; unsigned __int64 field248; unsigned __int64 field250; unsigned __int64 field258; unsigned __int64 field260; unsigned __int64 field268; unsigned __int64 field270; unsigned __int64 field278; unsigned __int64 field280; unsigned __int64 field288; unsigned __int64 field290; unsigned __int64 field298; unsigned __int64 field2a0; unsigned __int64 field2a8; unsigned __int64 field2b0; unsigned __int64 field2b8; unsigned __int64 field2c0; unsigned __int64 field2c8; unsigned __int64 field2d0; unsigned __int64 field2d8; unsigned __int64 field2e0; unsigned __int64 field2e8; unsigned __int64 field2f0; unsigned __int64 field2f8; unsigned __int64 field300; unsigned __int64 field308; unsigned __int64 field310; unsigned __int64 field318; unsigned __int64 field320; unsigned __int64 field328; unsigned __int64 field330; unsigned __int64 field338; unsigned __int64 field340; unsigned __int64 field348; unsigned __int64 field350; unsigned __int64 field358; unsigned __int64 field360; unsigned __int64 field368; unsigned __int64 field370; unsigned __int64 field378; unsigned __int64 field380; unsigned __int64 field388; unsigned __int64 field390; unsigned __int64 field398; unsigned __int64 field3a0; unsigned __int64 field3a8; unsigned __int64 field3b0; unsigned __int64 field3b8; unsigned __int64 field3c0; unsigned __int64 field3c8; unsigned __int64 field3d0; unsigned __int64 field3d8; unsigned __int64 field3e0; unsigned __int64 field3e8; unsigned __int64 field3f0; unsigned __int64 field3f8; unsigned __int64 field400; unsigned __int64 field408; unsigned __int64 field410; unsigned __int64 field418; unsigned __int64 field420; unsigned __int64 field428; unsigned __int64 field430; unsigned __int64 field438; unsigned __int64 field440; unsigned __int64 field448; unsigned __int64 field450; unsigned __int64 field458; unsigned __int64 field460; unsigned __int64 field468; unsigned __int64 field470; unsigned __int64 field478; unsigned __int64 field480; unsigned __int64 field488; unsigned __int64 field490; unsigned __int64 field498; unsigned __int64 field4a0; unsigned __int64 field4a8; unsigned __int64 field4b0; unsigned __int64 field4b8; unsigned __int64 field4c0; unsigned __int64 field4c8; unsigned __int64 field4d0; unsigned __int64 field4d8; unsigned __int64 field4e0; unsigned __int64 field4e8; unsigned __int64 field4f0; unsigned __int64 field4f8; unsigned __int64 field500; unsigned __int64 field508; unsigned __int64 field510; unsigned __int64 field518; unsigned __int64 field520; unsigned __int64 field528; unsigned __int64 field530; unsigned __int64 field538; unsigned __int64 field540; unsigned __int64 field548; unsigned __int64 field550; unsigned __int64 field558; unsigned __int64 field560; unsigned __int64 field568; unsigned __int64 field570; unsigned __int64 field578; unsigned __int64 field580; unsigned __int64 field588; unsigned __int64 field590; unsigned __int64 field598; unsigned __int64 field5a0; unsigned __int64 field5a8; unsigned __int64 field5b0; unsigned __int64 field5b8; unsigned __int64 field5c0; unsigned __int64 field5c8; unsigned __int64 field5d0; unsigned __int64 field5d8; unsigned __int64 field5e0; unsigned __int64 field5e8; unsigned __int64 field5f0; unsigned __int64 field5f8; unsigned __int64 field600; unsigned __int64 field608; unsigned __int64 field610; unsigned __int64 field618; unsigned __int64 field620; unsigned __int64 field628; unsigned __int64 field630; unsigned __int64 field638; unsigned __int64 field640; unsigned __int64 field648; unsigned __int64 field650; unsigned __int64 field658; unsigned __int64 field660; unsigned __int64 field668; unsigned __int64 field670; unsigned __int64 field678; unsigned __int64 field680; unsigned __int64 field688; mutable hknpThreadSafetyCheck threadSafety; hknpMotion& accessMotion(hknpMotionId id) { WriteAccess access(threadSafety); return motions[static_cast<int>(id.value)]; } const hknpBody& getBody(hknpBodyId id) const { ReadAccess access(threadSafety); return bodies[static_cast<int>(id.m_value)]; } };

struct hknpVehicleInstance:hkReferencedObject {unsigned __int64 field10;hknpBodyId chassisId;unsigned field1c;hknpWorld* world; hknpMotion& accessChassisMotion();};
// src: PC_PDB_2019 0x141f9b9f0
hknpMotion& hknpVehicleInstance::accessChassisMotion() {return world->accessMotion(world->getBody(chassisId).motionId);}
}   // namespace f4m_141f9b9f0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9ba90
// hkArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f9baa0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f9baa0)

struct hkMemoryAllocator_141f9baa0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f9baa0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141f9baa0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f9baa0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f9baa0<Elem_141f9baa0>;
}   // namespace f4m_141f9baa0

// @f4 0x141f9bc20
// hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141f9bc30 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f9bc30 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141f9bc30 {
    uint8_t unk00[192];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f9bc30
template <>
void hkArray<Elem_141f9bc30, Alloc_141f9bc30>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f9bc30::get(), this, newCap, static_cast<int>(sizeof(Elem_141f9bc30)));
    }
    m_size = n;
}
}   // namespace f4m_141f9bc30
