#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkBool;
class hkVector4f;
class hkaPose;
class hkaSkeleton;
class hkpAabbPhantom;
struct hkContainerHeapAllocator;

class hkaRagdollRaycastInterface {
public:
    virtual ~hkaRagdollRaycastInterface();
    virtual hkBool castRay(const hkpAabbPhantom *, const hkVector4f &, const hkVector4f &, hkVector4f &, hkVector4f &) = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkaRagdollRaycastInterface);
};

class hkaDetectRagdollPenetration : public hkReferencedObject {
public:
    enum BonePenetrationStatus {
        HK_NOP,
        HK_YESP,
        HK_YESP_DESCENDANT,
    };
    struct Setup {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Setup);
        Setup();
        const hkaSkeleton *m_ragdollSkeleton;
        hkaRagdollRaycastInterface *m_raycastInterface;
        hkpAabbPhantom *m_ragdollPhantom;
    };
    struct BonePenetration {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BonePenetration);
        BonePenetration();
        ~BonePenetration();
        short m_boneBeginIndex;
        short m_boneEndIndex;
        hkVector4f m_penetrationPoint;
        hkVector4f m_penetrationNormal;
    };
    struct Output {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Output);
        hkArray<BonePenetration, hkContainerHeapAllocator> m_penetrations;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkaDetectRagdollPenetration);
    hkaDetectRagdollPenetration(const Setup &);
    hkBool detectPenetration(const hkaPose &, Output &);
    void resetBoneStates();
    const hkArray<BonePenetrationStatus, hkContainerHeapAllocator> &getBoneStatusArray();
private:
    Setup m_setup;
    int m_numBones;
    hkArray<BonePenetrationStatus, hkContainerHeapAllocator> m_boneStates;
    hkBool m_ragdollIsOut;
};
