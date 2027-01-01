#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e19e40
// hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector   hkanpragdollpenetrationdetector.cpp:22
namespace f4m_141e19e50 {
class hkaBone;
class hkaSkeleton:public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};
class hkaNpRagdollRaycastInterface;
class hkaNpRagdollPenetrationDetector:public hkReferencedObject {
public:
    struct Setup {const hkaSkeleton* m_ragdollSkeleton;hkaNpRagdollRaycastInterface* m_raycastInterface;};
    enum BonePenetrationStatus {};
    Setup m_setup;
    int m_numBones;
    hkArray<BonePenetrationStatus> m_boneStates;
    hkBool m_ragdollIsOut;
    hkaNpRagdollPenetrationDetector(const Setup& setup);
    virtual ~hkaNpRagdollPenetrationDetector();
};
// src: PC_PDB_2019 0x141e19e50
hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector(const Setup& setup):m_setup(setup) {
    m_numBones=m_setup.m_ragdollSkeleton->m_bones.getSize();
    m_boneStates.setSize(m_numBones,static_cast<BonePenetrationStatus>(1));
    m_ragdollIsOut=false;
}
}   // namespace f4m_141e19e50
