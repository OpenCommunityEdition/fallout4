#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f78380
// hclAntiPinchConstraintInstanceData::hclAntiPinchConstraintInstanceData   hclantipinchconstraintsetcpu.cpp:27
namespace f4m_141f78390 {
class hclSimClothInstance;

class hclConstraintSet : public hkReferencedObject {
public:
    hkStringPtr m_name;
    unsigned int m_constraintId;
    unsigned int m_type;
};

class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    struct PerParticle {
        int m_particleIndex;
        int m_referenceVertex;
    };
    hkArray<PerParticle> m_perParticleData;
    float m_toAnimPeriod;
    float m_toSimPeriod;
    float m_toSimMaxDistance;
    int m_referenceMeshBufferIdx;
};

class hclAntiPinchConstraintInstanceData : public hkReferencedObject {
public:
    enum State { STATE_SIMULATED = 0, STATE_ANIMATED = 1 };

    hclAntiPinchConstraintInstanceData(const hclSimClothInstance *simClothInstance, const hclAntiPinchConstraintSet *owner);

    hkArray<float> m_maxDistance;
    hkArray<float> m_particleTimes;
    hkArray<hkEnum<State, hkUint8> > m_particleStates;
    const hclAntiPinchConstraintSet *m_owner;
};

// src: PC_PDB_2019 0x141f78390
hclAntiPinchConstraintInstanceData::hclAntiPinchConstraintInstanceData(const hclSimClothInstance *simClothInstance, const hclAntiPinchConstraintSet *owner)
    : m_owner(owner) {
    const int numParticles = owner->m_perParticleData.getSize();
    m_maxDistance.setSize(numParticles, 3.40282e+38f);
    m_particleTimes.setSize(numParticles, 0.0f);
    m_particleStates.setSize(numParticles, STATE_SIMULATED);
}
}   // namespace f4m_141f78390
