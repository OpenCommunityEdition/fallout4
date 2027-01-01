#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBufferUsageTracker;
class hclClothInstance;
class hclSimClothInstance;
class hclTransitionConstraintSet;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclTransitionConstraintInstanceData : public hkReferencedObject {
public:
    enum State {
        STATE_SIMULATED,
        STATE_ANIMATED,
        STATE_TO_ANIMATION,
        STATE_TO_SIMULATION,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclTransitionConstraintInstanceData);
    hclTransitionConstraintInstanceData(const hclSimClothInstance *, const hclTransitionConstraintSet *);
    void transitionToAnimation();
    void transitionToSimulation();
    void forceSimulate();
    void forceAnimate();
    void step(float);
    hkArray<float, hkContainerHeapAllocator> m_maxDistance;  // 0x10
    hclTransitionConstraintInstanceData::State m_state;  // 0x20
    float m_time;  // 0x24
    const hclTransitionConstraintSet * m_owner;  // 0x28
};

class hclTransitionConstraintSet : public hclConstraintSet {
public:
    struct PerParticle {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PerParticle);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_particleIndex;  // 0x0
        unsigned short m_referenceVertex;  // 0x2
        float m_toAnimDelay;  // 0x4
        float m_toSimDelay;  // 0x8
        float m_toSimMaxDistance;  // 0xc
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclTransitionConstraintSet);
    static const hkClass & staticClass();
    hclTransitionConstraintSet(hkFinishLoadedObjectFlag flag) : hclConstraintSet(flag), m_perParticleData(flag) {}
    hclTransitionConstraintSet() : hclConstraintSet(HCL_CONSTRAINTSET_TRANSITION) {}
    virtual ~hclTransitionConstraintSet();
    virtual hkReferencedObject * createInstanceData(const hclSimClothInstance *) const;
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator> m_perParticleData;  // 0x20
    float m_toAnimPeriod;  // 0x30
    float m_toAnimPlusDelayPeriod;  // 0x34
    float m_toSimPeriod;  // 0x38
    float m_toSimPlusDelayPeriod;  // 0x3c
    unsigned int m_referenceMeshBufferIdx;  // 0x40
};
