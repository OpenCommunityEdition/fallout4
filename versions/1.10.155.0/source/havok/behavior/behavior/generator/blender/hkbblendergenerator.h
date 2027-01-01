#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbBlenderGenerator;
class hkbBlenderGeneratorChild;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
namespace hkTrait { template <bool B> struct TraitBool; }

class hkbBlenderGenerator : public hkbGenerator {
public:
    enum BlenderFlags {
        FLAG_SYNC = 1,
        FLAG_SMOOTH_GENERATOR_WEIGHTS = 4,
        FLAG_DONT_DEACTIVATE_CHILDREN_WITH_ZERO_WEIGHTS = 8,
        FLAG_PARAMETRIC_BLEND = 16,
        FLAG_IS_PARAMETRIC_BLEND_CYCLIC = 32,
        FLAG_FORCE_DENSE_POSE = 64,
        FLAG_BLEND_MOTION_OF_ADDITIVE_ANIMATIONS = 128,
        FLAG_USE_VELOCITY_SYNCHRONIZATION = 256,
    };
    struct ChildInternalState {
        static const hkClass & staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ChildInternalState);
        char operator==(const hkTrait::TraitBool<1> &) const;
        ChildInternalState(hkFinishLoadedObjectFlag flag) {}
        ChildInternalState();
        static const hkInternalClassMember Members[0];
        hkBool m_isActive;  // 0x0
        hkBool m_syncNextFrame;  // 0x1
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbBlenderGenerator);
    static const hkClass & staticClass();

    hkbBlenderGenerator(hkFinishLoadedObjectFlag flag)
        : hkbGenerator(flag), m_children(flag), m_childrenInternalStates(flag), m_sortedChildren(flag) {}

protected:
    hkbBlenderGenerator(const hkbBlenderGenerator &);
public:

    hkbBlenderGenerator()
        : hkbGenerator(HKB_NODE_TYPE_BLENDER_GENERATOR), m_referencePoseWeightThreshold(0.0f), m_blendParameter(0.0f),
          m_minCyclicBlendParameter(0.0f), m_maxCyclicBlendParameter(1.0f), m_indexOfSyncMasterChild(-1), m_flags(0),
          m_subtractLastChild(false), m_endIntervalWeight(0.0f), m_numActiveChildren(0), m_beginIntervalIndex(0), m_endIntervalIndex(0),
          m_initSync(false), m_doSubtractiveBlend(false) {}

    virtual ~hkbBlenderGenerator();
    virtual void collectBindables(hkbBindableCollector &);
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    virtual void setLocalTime(const hkbContext &, float);
    virtual void startEcho(float);
    int getNumGenerators() const;
    hkbGenerator * getGenerator(int generatorIndex) const;
    void setGenerator(int, hkbGenerator *);
    void setGeneratorWeight(int, float);
    float getWorldFromModelWeight(int generatorIndex) const;
    void setWorldFromModelWeight(int, float);
    void setBoneWeight(int, int, float);
    float getBoneWeight(int, int) const;
    void resetSyncInit();
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    hkbBlenderGeneratorChild * getChild(int) const;
    void publicComputeEndInterval() { computeEndInterval(); }
private:
    bool updateChildrenActiveFlags();
    void computeEndInterval();
public:
    static const hkInternalClassMember Members[0];
    float m_referencePoseWeightThreshold;  // 0x88
    float m_blendParameter;  // 0x8c
    float m_minCyclicBlendParameter;  // 0x90
    float m_maxCyclicBlendParameter;  // 0x94
    short m_indexOfSyncMasterChild;  // 0x98
    short m_flags;  // 0x9a
    hkBool m_subtractLastChild;  // 0x9c
    hkArray<hkbBlenderGeneratorChild *, hkContainerHeapAllocator> m_children;  // 0xa0
protected:
    hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator> m_childrenInternalStates;  // 0xb0
    hkArray<short, hkContainerHeapAllocator> m_sortedChildren;  // 0xc0
    float m_endIntervalWeight;  // 0xd0
    int m_numActiveChildren;  // 0xd4
    short m_beginIntervalIndex;  // 0xd8
    short m_endIntervalIndex;  // 0xda
    hkBool m_initSync;  // 0xdc
    hkBool m_doSubtractiveBlend;  // 0xdd
};
