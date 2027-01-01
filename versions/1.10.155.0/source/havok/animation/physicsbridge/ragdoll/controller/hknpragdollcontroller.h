#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkQsTransformf;
class hknpRagdoll;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

class hknpRagdollController : public hkReferencedObject {
public:
    virtual void driveToPose() = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpRagdollController);
    virtual ~hknpRagdollController();
    hknpRagdoll * getRagdoll() { return m_ragdoll; }
    void setDesiredPose(const hkQsTransformf *);
    const hkQsTransformf * getDesiredPose() const;
    void calcDesiredPoseWorldSpace(hkArrayBase<hkQsTransformf> &, const hkQsTransformf &) const;
    void setStrength(float);
    float getStrength() const;
    void setBoneStrength(int, float);
    float getBoneStrength(int aiValue) const { return m_boneStrengths[aiValue]; }
protected:
    hknpRagdollController(hknpRagdoll *, bool);
    hknpRagdoll * m_ragdoll;  // 0x10
    float m_strength;  // 0x18
public:
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_desiredPose;  // 0x20
    hkArray<float, hkContainerHeapAllocator> m_boneStrengths;  // 0x30
};
