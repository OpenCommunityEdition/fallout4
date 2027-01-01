#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141987000
// hkaMirroredSkeleton::setAllBoneInvariantsFromReferencePose   hkamirroredskeleton.cpp:370
namespace f4m_141987010 {
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
};
class hkaPose {
    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose, m_modelPose;
    hkArray<unsigned> m_boneFlags;
    hkBool m_modelInSync, m_localInSync;
    hkArray<float> m_floatSlotValues;
public:
    __forceinline hkaPose(const hkaSkeleton* skeleton) : m_skeleton(skeleton), m_modelInSync(false), m_localInSync(false) {
        int bones = skeleton->m_bones.getSize();
        int aligned = (bones + 3) & ~3;
        m_modelPose.reserveExactly(aligned);
        m_localPose.reserveExactly(aligned);
        m_boneFlags.reserveExactly(aligned);
        m_modelPose.setSize(bones);
        m_localPose.setSize(bones);
        m_boneFlags.setSize(bones);
        int floats = m_skeleton->m_floatSlots.getSize();
        m_floatSlotValues.reserveExactly((floats + 3) & ~3);
        m_floatSlotValues.setSize(floats, 0.0f);
    }
    ~hkaPose();
    void setToReferencePose();
};
extern const hkArray<hkQsTransformf>& hkaPose_getSyncedPoseModelSpace(const hkaPose*);
class hkaMirroredSkeleton : public hkReferencedObject {
    short* m_bonePairMap;
    short* m_partitionPairMap;
    const hkaSkeleton* m_skeleton;
public:
    void setAllBoneInvariantsFromSymmetricPose(const hkQuaternionf&, float, const hkQsTransformf*);
    void setAllBoneInvariantsFromReferencePose(const hkQuaternionf&, float);
};
// src: PC_PDB_2019 0x141987010
void hkaMirroredSkeleton::setAllBoneInvariantsFromReferencePose(const hkQuaternionf& worldAxis, float tolerance) {
    hkaPose pose(m_skeleton);
    pose.setToReferencePose();
    setAllBoneInvariantsFromSymmetricPose(worldAxis, tolerance, hkaPose_getSyncedPoseModelSpace(&pose).begin());
}
}   // namespace f4m_141987010
