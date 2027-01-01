#pragma once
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hkaNpRagdollPenetrationDetector : public hkReferencedObject {
public:
    struct Setup {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Setup();
        const hkaSkeleton * m_ragdollSkeleton;  // 0x0
        hkaNpRagdollRaycastInterface * m_raycastInterface;  // 0x8
    };
    struct BonePenetration {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BonePenetration();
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkArray<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator> m_penetrations;  // 0x0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaNpRagdollPenetrationDetector(const hkaNpRagdollPenetrationDetector::Setup &);
    hkBool detectPenetration(const hkaPose &, hkaNpRagdollPenetrationDetector::Output &);
    void resetBoneStates();
    const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator> & getBoneStatusArray();
private:
    hkaNpRagdollPenetrationDetector::Setup m_setup;  // 0x10
    int m_numBones;  // 0x20
    hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator> m_boneStates;  // 0x28
    hkBool m_ragdollIsOut;  // 0x38
};
