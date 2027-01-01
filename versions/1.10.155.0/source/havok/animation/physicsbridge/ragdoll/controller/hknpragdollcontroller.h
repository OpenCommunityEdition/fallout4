#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkQsTransformf;
class hknpRagdoll;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

class hknpRagdollController : public hkReferencedObject {
public:
    virtual void driveToPose() = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hknpRagdollController();
    hknpRagdoll * getRagdoll();
    void setDesiredPose(const hkQsTransformf *);
    const hkQsTransformf * getDesiredPose() const;
    void calcDesiredPoseWorldSpace(hkArrayBase<hkQsTransformf> &, const hkQsTransformf &) const;
    void setStrength(float);
    float getStrength() const;
    void setBoneStrength(int, float);
    float getBoneStrength(int) const;
protected:
    hknpRagdollController(hknpRagdoll *, bool);
    hknpRagdoll * m_ragdoll;  // 0x10
    float m_strength;  // 0x18
public:
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_desiredPose;  // 0x20
    hkArray<float, hkContainerHeapAllocator> m_boneStrengths;  // 0x30
};
