#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x1420212d0
// hclSimulateOperator::_collideAndSolveTaskCpu   hclcollideandsolvetaskcpu.cpp:75
namespace f4m_1420212e0 {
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
class hclClothInstance;
class hclSimClothInstance;
class hclConstraintSet {
public:
  void **vtable;
  void solve(hclSimClothInstance *sim, const hclClothInstance *cloth, int index,
             float strength, bool adapt) const {
    typedef void (*Solve)(const hclConstraintSet *, hclSimClothInstance *,
                          const hclClothInstance *, int, float, bool);
    reinterpret_cast<Solve>(vtable[9])(this, sim, cloth, index, strength,
                                       adapt);
  }
};
struct hclSimClothData {
  struct OverridableSimulationInfo {
    char settings[28];
    bool m_pinchDetectionEnabled;
  };
  char particleAndConstraintData[200];
  const hclConstraintSet **m_antiPinchConstraintSets;
  int m_numAntiPinchSets;
};
struct hclRuntimeCollidable {
  char shapeAndTransforms[128];
  bool m_pinchDetectionEnabled;
  char pinchData[15];
};
class hclSimClothInstance {
public:
  char objectHeader[16];
  hclSimClothData *m_simClothData;
  char simulationState[416];
  int m_runtimeCollidablesSize, m_runtimeCollidablesCapacity;
  hclRuntimeCollidable *m_runtimeCollidables;
  __forceinline int countPinchCollidables() const {
    int pinchCount = 0;
    for (int i = 0; i < m_runtimeCollidablesSize; ++i)
      if (m_runtimeCollidables[i].m_pinchDetectionEnabled)
        ++pinchCount;
    return pinchCount;
  }
  __forceinline bool usePinch() const {
    return getSimulationInfo().m_pinchDetectionEnabled &&
           countPinchCollidables() > 1;
  }
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
};
extern "C" void hclCheckKeycode();
extern "C" void hclProcessFlyingColors(char *);
extern char HK_flyingcolors_cloth;
extern void zeroCachedContacts(hclSimClothInstance *);
extern void iterateCollidables(hclSimClothInstance *, bool, bool, bool, float);
extern void solveEnabledCachedContactsCPU(hclSimClothInstance *, float);
class hclSimulateOperator {
public:
  void _collideAndSolveTaskCpu(const hclClothInstance *, hclSimClothInstance *,
                               float) const;
};

// src: PC_PDB_2019 0x1420212e0
void hclSimulateOperator::_collideAndSolveTaskCpu(
    const hclClothInstance *clothInstance,
    hclSimClothInstance *simClothInstance, float timestep) const {
  if (!HK_flyingcolors_cloth) {
    hclCheckKeycode();
    hclProcessFlyingColors(&HK_flyingcolors_cloth);
    if (!HK_flyingcolors_cloth)
      return;
  }
  hkMonitorStream::getInstance().timer("TtCollide And Solve");
  if (simClothInstance->usePinch()) {
    hkMonitorStream::getInstance().timer("TtzeroCachedContacts");
    zeroCachedContacts(simClothInstance);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
    hkMonitorStream::getInstance().timer("TtiterateCollidables pinch-enabled");
    iterateCollidables(simClothInstance, true, false, true, timestep);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
    hkMonitorStream::getInstance().timer("Ttsolve contacts");
    solveEnabledCachedContactsCPU(simClothInstance, timestep);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
    iterateCollidables(simClothInstance, false, true, false, timestep);
    for (int i = 0; i < simClothInstance->m_simClothData->m_numAntiPinchSets;
         ++i)
      simClothInstance->m_simClothData->m_antiPinchConstraintSets[i]->solve(
          simClothInstance, clothInstance, i, 1.0f, false);
  } else {
    iterateCollidables(simClothInstance, true, true, false, timestep);
  }
  hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_1420212e0

// @f4 0x1420215f0
// _zeroCachedContacts   hclcollideandsolvetask.cxx:11
namespace f4m_142021600 {
class hclSimClothData:public hkReferencedObject {
public:unsigned char simulationData[280];unsigned short m_minPinchedParticleIndex,m_maxPinchedParticleIndex;
};
struct hclContactPointSet {
    struct ContactPoint;
    ContactPoint* m_contactPoints;unsigned short* m_particleIndices;
    hkBool* m_contactEnabled;hkBool* m_particlePinched;char* m_contactPinchPriority;int m_numContactPoints;
};
class hclSimClothInstance:public hkReferencedObject {
public:const hclSimClothData* m_simClothData;unsigned char simulationState[368];hclContactPointSet m_contactPointSet;
};
// src: PC_PDB_2019 0x142021600
void _zeroCachedContacts(hclSimClothInstance* simClothInstance) {
    const hclSimClothData* data=simClothInstance->m_simClothData;
    hkVector4f* enabled=reinterpret_cast<hkVector4f*>(simClothInstance->m_contactPointSet.m_contactEnabled);
    unsigned short count=static_cast<unsigned short>(data->m_maxPinchedParticleIndex-data->m_minPinchedParticleIndex+1);
    unsigned int paddedCount=count+15;
    int quads=paddedCount>>4;
    hkVector4f zero=hkVector4f::getZero();
    for(int i=quads-1;i>=0;--i)*enabled++=zero;
    zero=hkVector4f::getZero();
    hkVector4f* pinched=reinterpret_cast<hkVector4f*>(simClothInstance->m_contactPointSet.m_particlePinched);
    for(int i=quads-1;i>=0;--i)*pinched++=zero;
    hkString::memSet4(simClothInstance->m_contactPointSet.m_contactPinchPriority,-1,(paddedCount&~15u)/4);
}
}   // namespace f4m_142021600

// @f4 0x142025fb0
// _solveEnabledCachedContactsCPU   hclcollideandsolvetaskcpu.cpp:47
namespace f4m_142025fc0 {
// src: PDB 1.10.155 (class, members, offsets and size 0x180; gaps named by their offset)
class hclSimClothData : public hkReferencedObject
{
public:
    // src: PDB 1.10.155 (struct, members and size 0x10)
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };

    unsigned char unknown010[0x28];
    hkArray<ParticleData, hkContainerHeapAllocator> m_particleDatas;
    unsigned char unknown048[0xe0];
    unsigned short m_minPinchedParticleIndex;
    unsigned short m_maxPinchedParticleIndex;
    unsigned char unknown12c[0x54];
};

// src: PDB 1.10.155 (class, members, offsets and size 0x30)
class hclContactPointSet
{
public:
    // src: PDB 1.10.155 (struct, members and size 0x30)
    struct ContactPoint
    {
        hkVector4f m_contactPoint;
        hkVector4f m_contactNormal;
        hkVector4f m_contactVelocity;
    };

    ContactPoint* m_contactPoints;
    unsigned short* m_particleIndices;
    hkBool* m_contactEnabled;
    hkBool* m_particlePinched;
    signed char* m_contactPinchPriority;
    int m_numContactPoints;
};

// src: PDB 1.10.155 (class, members, offsets and size 0x1e0; gaps named by their offset)
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
    unsigned char unknown038[0x150];
    hclContactPointSet m_contactPointSet;
    unsigned char unknown1b8[0x28];
};

// src: PDB 1.10.155 0x142025fc0
void _solveEnabledCachedContactsCPU(hclSimClothInstance* simClothInstance, float timestep)
{
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    const unsigned short firstParticleIndex = simClothData->m_minPinchedParticleIndex;
    const unsigned short lastParticleIndex = simClothData->m_maxPinchedParticleIndex;

    for (unsigned short particleIndex = firstParticleIndex; particleIndex <= lastParticleIndex; ++particleIndex)
    {
        unsigned short contactIndex = (unsigned short)(particleIndex - firstParticleIndex);   // the contact index relative to the first particle, used by the enabled test and the contact point (the PDB lists no such local)
        if (!simClothInstance->m_contactPointSet.m_contactEnabled[contactIndex])
            continue;

        const hclContactPointSet::ContactPoint& contactPoint = simClothInstance->m_contactPointSet.m_contactPoints[contactIndex];
        hkVector4f& particlePosition = simClothInstance->m_particlePositions[particleIndex];
        hkVector4f& particlePositionPrevious = simClothInstance->m_particlePositionsPrevious[particleIndex];
        hkVector4f previousPosition = particlePositionPrevious;   // Q14: a copy of the previous position, kept for the bytes (the PDB lists no such local); 314 B with it (exact), 307 B reading the previous position through its reference
        const hclSimClothData::ParticleData& particleData = simClothData->m_particleDatas[particleIndex];

        hkVector4f offsetFromContact;
        offsetFromContact.setSub(particlePosition, contactPoint.m_contactPoint);
        const hkSimdFloat32 offsetAlongNormal = offsetFromContact.dot<3>(contactPoint.m_contactNormal);

        hkSimdFloat32 radius;
        radius.setFromFloat(particleData.m_radius);
        hkVector4f newParticlePosition;
        newParticlePosition.setAddMul(particlePosition, contactPoint.m_contactNormal, radius - offsetAlongNormal);

        hkVector4f motion;
        motion.setSub(newParticlePosition, previousPosition);
        hkVector4f timeScaledVelocity;
        timeScaledVelocity.setMul(contactPoint.m_contactVelocity, hkSimdFloat32(timestep));
        motion.sub(timeScaledVelocity);
        const hkSimdFloat32 motionAlongNormal = motion.dot<3>(contactPoint.m_contactNormal);

        hkVector4f newParticlePositionPrevious;
        newParticlePositionPrevious.setSubMul(motion, contactPoint.m_contactNormal, motionAlongNormal);
        newParticlePositionPrevious.mul(hkSimdFloat32(particleData.m_friction));
        particlePosition = newParticlePosition;
        newParticlePositionPrevious.add(previousPosition);

        particlePositionPrevious = newParticlePositionPrevious;
    }
}
}   // namespace f4m_142025fc0

// @f4 0x142032290
// iterateParticles<hclCapsuleShape,hclPinchedContactHandlerCPU>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_1420322a0 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles_1420322a0(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420322a0
template <>
void iterateParticles_1420322a0<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_1420322a0

// @f4 0x1420324f0
// iterateParticles<hclCapsuleShape,hclRegularContactHandler>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_142032500 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_2(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles_142032500(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142032500
template <>
void iterateParticles_142032500<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_2(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142032500

// @f4 0x142032750
// iterateParticles<hclConvexGeometryShape,hclPinchedContactHandlerCPU>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_142032760 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_3(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles_142032760(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142032760
template <>
void iterateParticles_142032760<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_3(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142032760

// @f4 0x1420329b0
// iterateParticles<hclConvexGeometryShape,hclRegularContactHandler>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_1420329c0 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_4(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles_1420329c0(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420329c0
template <>
void iterateParticles_1420329c0<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_4(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_1420329c0

// @f4 0x142032c10
// iterateParticles<hclConvexHeightFieldShape,hclPinchedContactHandlerCPU>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_142032c20 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_5(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles_142032c20(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142032c20
template <>
void iterateParticles_142032c20<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_5(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142032c20

// @f4 0x142032e70
// iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_142032e80 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_6(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142032e80
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_6(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142032e80

// @f4 0x1420330d0
// iterateParticles<hclConvexPlanesShape,hclPinchedContactHandlerCPU>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_1420330e0 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexPlanesShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_7(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420330e0
template <>
void iterateParticles<hclConvexPlanesShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_7(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_1420330e0

// @f4 0x142033330
// iterateParticles<hclConvexPlanesShape,hclRegularContactHandler>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_142033340 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexPlanesShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_8(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033340
template <>
void iterateParticles<hclConvexPlanesShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_8(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142033340

// @f4 0x142033590
// iterateParticles<hclPlaneShape,hclPinchedContactHandlerCPU>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_1420335a0 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPlaneShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_9(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420335a0
template <>
void iterateParticles<hclPlaneShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_9(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_1420335a0

// @f4 0x1420337f0
// iterateParticles<hclPlaneShape,hclRegularContactHandler>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_142033800 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPlaneShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_10(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033800
template <>
void iterateParticles<hclPlaneShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_10(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142033800

// @f4 0x142033a50
// iterateParticles<hclPointContactPlanesShape,hclPinchedContactHandlerCPU>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_142033a60 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPointContactPlanesShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_11(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033a60
template <>
void iterateParticles<hclPointContactPlanesShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_11(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142033a60

// @f4 0x142033cb0
// iterateParticles<hclPointContactPlanesShape,hclRegularContactHandler>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_142033cc0 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPointContactPlanesShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_12(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033cc0
template <>
void iterateParticles<hclPointContactPlanesShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_12(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142033cc0

// @f4 0x142033f10
// iterateParticles<hclSphereShape,hclPinchedContactHandlerCPU>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_142033f20 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclSphereShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_13(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033f20
template <>
void iterateParticles<hclSphereShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_13(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142033f20

// @f4 0x142034170
// iterateParticles<hclSphereShape,hclRegularContactHandler>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_142034180 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclSphereShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_14(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142034180
template <>
void iterateParticles<hclSphereShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_14(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142034180

// @f4 0x1420343d0
// iterateParticles<hclTaperedCapsuleShape,hclPinchedContactHandlerCPU>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_1420343e0 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclTaperedCapsuleShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_15(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420343e0
template <>
void iterateParticles<hclTaperedCapsuleShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_15(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_1420343e0

// @f4 0x142034630
// iterateParticles<hclTaperedCapsuleShape,hclRegularContactHandler>   hclcollideandsolvetaskcollect.cxx:425
namespace f4m_142034640 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclTaperedCapsuleShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_16(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142034640
template <>
void iterateParticles<hclTaperedCapsuleShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_16(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142034640

// @f4 0x142034a70
// hclPinchedContactHandlerCPU::handle1Contact   hclcontacthandler.h:523
namespace f4m_142034a80 {
class hclShape;

class hclCollidable : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkTransformf m_transform;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkBool m_pinchDetectionEnabled;
	hkInt8 m_pinchDetectionPriority;
	float m_pinchDetectionRadius;
	const hclShape* m_shape;
};

class hclContactPointSet
{
public:
	class ContactPoint
	{
	public:
		hkVector4f m_contactPoint;
		hkVector4f m_contactNormal;
		hkVector4f m_contactVelocity;
	};
};

class hclPinchedContactHandlerCPU
{
public:
	void handle1Contact(unsigned short particleIndex, float signedDistance, hclCollidable const* pCollidable,
	                    hkVector4f const& contactPoint, hkVector4f const& contactNormal,
	                    hkSimdFloat32 const& particleRadius, hkSimdFloat32 const& particleFriction,
	                    hkVector4f* __restrict currentPositionPtr, hkVector4f* __restrict previousPositionPtr,
	                    hkSimdFloat32 const& timestep);

	inline void pinchedContactLogic(unsigned short particleIndex, hkSimdFloat32 const& signedDistance,
	                                hkVector4f const& contactPoint, hkVector4f const& contactNormal,
	                                hkVector4f const& contactVelocity, hkSimdFloat32 const& pinchDetectionRadius,
	                                hkInt8 pinchDetectionPriority)
	{
		const unsigned short index = particleIndex - m_minPinchedParticleIndex;
		hkInt8* pinchPriority = m_contactPinchPriorityInOut;
		hkBool& contactEnabled = m_contactEnabledInOut[index];
		m_particlePinchedInOut[index] = (pinchPriority[index] >= 0);

		if (pinchDetectionPriority > pinchPriority[index])
		{
			pinchPriority[index] = pinchDetectionPriority;
			hkSimdFloat32 dist;
			dist.setAdd(signedDistance, pinchDetectionRadius);
			hkVector4fComparison inside = dist.signBitSet();
			hclContactPointSet::ContactPoint& cp = m_contactPointsOut[index];
			cp.m_contactPoint.setSelect(inside, contactPoint, cp.m_contactPoint);
			cp.m_contactNormal.setSelect(inside, contactNormal, cp.m_contactNormal);
			cp.m_contactVelocity.setSelect(inside, contactVelocity, cp.m_contactVelocity);
			contactEnabled = inside.anyIsSet() != 0;
		}
		else if (pinchDetectionPriority == pinchPriority[index])
		{
			contactEnabled = false;
		}
	}

	hkBool* m_contactEnabledInOut;
	hkBool* m_particlePinchedInOut;
	hkInt8* m_contactPinchPriorityInOut;
	hclContactPointSet::ContactPoint* m_contactPointsOut;
	unsigned short m_minPinchedParticleIndex;
};

// src: PC_PDB_2019 0x142034a80
void hclPinchedContactHandlerCPU::handle1Contact(unsigned short particleIndex, float signedDistance,
                                                 hclCollidable const* pCollidable, hkVector4f const& contactPoint,
                                                 hkVector4f const& contactNormal, hkSimdFloat32 const& particleRadius,
                                                 hkSimdFloat32 const& particleFriction,
                                                 hkVector4f* __restrict currentPositionPtr,
                                                 hkVector4f* __restrict previousPositionPtr,
                                                 hkSimdFloat32 const& timestep)
{
	hkVector4f relPos;
	relPos.setSub(contactPoint, pCollidable->m_transform.getTranslation());
	hkVector4f contactVelocity;
	contactVelocity.setCross(pCollidable->m_angularVelocity, relPos);
	contactVelocity.add(pCollidable->m_linearVelocity);

	hkSimdFloat32 sd(signedDistance);
	hkSimdFloat32 pinchRadius(pCollidable->m_pinchDetectionRadius);

	pinchedContactLogic(particleIndex, sd, contactPoint, contactNormal, contactVelocity, pinchRadius,
	                    pCollidable->m_pinchDetectionPriority);
}
}   // namespace f4m_142034a80

// @f4 0x142034c80
// hclPinchedContactHandlerCPU::pinchedContactLogic   hclcontacthandler.h:483
namespace f4m_142034c90 {
class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkBool
{
public:
    bool m_value;
};

class hclContactPointSet
{
public:
    class ContactPoint
    {
    public:
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_velocity;
    };
};

class hclPinchedContactHandlerCPU
{
public:
    hkBool* m_contactEnabledInOut;
    hkBool* m_particlePinchedInOut;
    char* m_contactPinchPriorityInOut;
    hclContactPointSet::ContactPoint* m_contactPointsOut;
    unsigned short m_minPinchedParticleIndex;

    void pinchedContactLogic(unsigned short particleIndex, hkSimdFloat32 const& signedDistance, hkVector4f const& contactPoint, hkVector4f const& contactNormal, hkVector4f const& contactVelocity, hkSimdFloat32 const& pinchDetectionRadius, signed char currentCollidablePriority);
};

// src: PC_PDB_2019 0x142034c90
void hclPinchedContactHandlerCPU::pinchedContactLogic(unsigned short particleIndex, hkSimdFloat32 const& signedDistance, hkVector4f const& contactPoint, hkVector4f const& contactNormal, hkVector4f const& contactVelocity, hkSimdFloat32 const& pinchDetectionRadius, signed char currentCollidablePriority)
{
    unsigned short index = static_cast<unsigned short>(particleIndex - m_minPinchedParticleIndex);
    hkBool* enabled = &m_contactEnabledInOut[index];
    char* priority = &m_contactPinchPriorityInOut[index];
    m_particlePinchedInOut[index].m_value = (*priority >= 0);
    if (currentCollidablePriority > *priority)
    {
        *priority = currentCollidablePriority;
        __m128 sum = _mm_add_ps(signedDistance.m_real, pinchDetectionRadius.m_real);
        __m128 mask = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(sum), 31));
        hclContactPointSet::ContactPoint* out = &m_contactPointsOut[index];
        out->m_position.m_quad = _mm_or_ps(_mm_and_ps(contactPoint.m_quad, mask), _mm_andnot_ps(mask, out->m_position.m_quad));
        out->m_normal.m_quad = _mm_or_ps(_mm_and_ps(contactNormal.m_quad, mask), _mm_andnot_ps(mask, out->m_normal.m_quad));
        out->m_velocity.m_quad = _mm_or_ps(_mm_and_ps(contactVelocity.m_quad, mask), _mm_andnot_ps(mask, out->m_velocity.m_quad));
        enabled->m_value = (_mm_movemask_ps(mask) != 0);
    }
    else if (currentCollidablePriority == *priority)
    {
        enabled->m_value = false;
    }
}
}   // namespace f4m_142034c90
