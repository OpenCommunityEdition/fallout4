#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclAntiPinchConstraintSet;
class hclBufferUsageTracker;
class hclClothInstance;
class hclSimClothInstance;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkEnum;

class hclAntiPinchConstraintInstanceData : public hkReferencedObject {
public:
    enum State {
        STATE_SIMULATED,
        STATE_ANIMATED,
        STATE_TO_ANIMATION,
        STATE_TO_SIMULATION,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclAntiPinchConstraintInstanceData(const hclSimClothInstance *, const hclAntiPinchConstraintSet *);
    void step(float);
    hkArray<float, hkContainerHeapAllocator> m_maxDistance;  // 0x10
    hkArray<float, hkContainerHeapAllocator> m_particleTimes;  // 0x20
    hkArray<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>, hkContainerHeapAllocator> m_particleStates;  // 0x30
    const hclAntiPinchConstraintSet * m_owner;  // 0x40
};

class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    struct PerParticle {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_particleIndex;  // 0x0
        unsigned short m_referenceVertex;  // 0x2
    };
    typedef hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char> TransitionState;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclAntiPinchConstraintSet(hkFinishLoadedObjectFlag);
    hclAntiPinchConstraintSet();
    virtual ~hclAntiPinchConstraintSet();
    virtual hkReferencedObject * createInstanceData(const hclSimClothInstance *) const;
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator> m_perParticleData;  // 0x20
    float m_toAnimPeriod;  // 0x30
    float m_toSimPeriod;  // 0x34
    float m_toSimMaxDistance;  // 0x38
    unsigned int m_referenceMeshBufferIdx;  // 0x3c
};
