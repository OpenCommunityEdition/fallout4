#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkVector4f;
class hkaNpRagdollRaycastInterface;
class hkaPose;
class hkaSkeleton;
struct hkContainerHeapAllocator;

class hkaNpRagdollRaycastInterface {
public:
    virtual ~hkaNpRagdollRaycastInterface();
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, hkVector4f &, hkVector4f &) = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkaNpRagdollRaycastInterface);
};

class hkaNpRagdollPenetrationDetector : public hkReferencedObject {
public:
    struct Setup {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Setup);
        Setup() : m_ragdollSkeleton(0), m_raycastInterface(0) {}
        const hkaSkeleton * m_ragdollSkeleton;  // 0x0
        hkaNpRagdollRaycastInterface * m_raycastInterface;  // 0x8
    };
    struct BonePenetration {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BonePenetration);
        BonePenetration() : m_boneBeginIndex(0), m_boneEndIndex(1) {}
        ~BonePenetration();
        short m_boneBeginIndex;  // 0x0
        short m_boneEndIndex;  // 0x2
        hkVector4f m_penetrationPoint;  // 0x10
        hkVector4f m_penetrationNormal;  // 0x20
    };
    enum BonePenetrationStatus {
        HK_NOP,
        HK_YESP,
        HK_YESP_DESCENDANT,
    };
    struct Output {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Output);
        hkArray<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator> m_penetrations;  // 0x0
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkaNpRagdollPenetrationDetector);
    hkaNpRagdollPenetrationDetector(const hkaNpRagdollPenetrationDetector::Setup &);
    hkBool detectPenetration(const hkaPose &, hkaNpRagdollPenetrationDetector::Output &);
    void resetBoneStates();
    const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator> & getBoneStatusArray() {
        return m_boneStates;
    }
private:
    hkaNpRagdollPenetrationDetector::Setup m_setup;  // 0x10
    int m_numBones;  // 0x20
    hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator> m_boneStates;  // 0x28
    hkBool m_ragdollIsOut;  // 0x38
};
